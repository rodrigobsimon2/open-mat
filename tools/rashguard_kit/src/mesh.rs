//! The CAF rash guard fabric mesh read from a character .glb (positions,
//! normals, UVs and triangles of one glTF mesh, bind pose, glTF axes: Y up,
//! the fighter faces +Z).

use std::path::Path;

/// One glTF mesh flattened into triangle lists.
#[derive(Debug, Default)]
pub struct RashMesh {
    pub positions: Vec<[f32; 3]>,
    pub normals: Vec<[f32; 3]>,
    pub uvs: Vec<[f32; 2]>,
    pub triangles: Vec<[usize; 3]>,
}

/// Axis-aligned bounds of the mesh positions.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Bounds {
    pub min: [f32; 3],
    pub max: [f32; 3],
}

/// Loads mesh `mesh_index` of a .glb whose buffers live in its BIN chunk.
/// Example: `load(Path::new("face_04.glb"), 4)` -> the rg fabric (face_04.json, mesh 4).
pub fn load(path: &Path, mesh_index: usize) -> Result<RashMesh, String> {
    let gltf = gltf::Gltf::open(path).map_err(|e| format!("cannot read {}: {e}", path.display()))?;
    let blob = gltf.blob.clone().ok_or_else(|| format!("{} has no BIN chunk; expected a .glb", path.display()))?;
    let mesh = gltf.document.meshes().nth(mesh_index).ok_or_else(|| {
        format!("mesh {mesh_index} missing in {} ({} meshes)", path.display(), gltf.document.meshes().count())
    })?;
    let mut out = RashMesh::default();
    for primitive in mesh.primitives() {
        append_primitive(&mut out, &primitive, &blob)?;
    }
    Ok(out)
}

fn append_primitive(out: &mut RashMesh, primitive: &gltf::Primitive, blob: &[u8]) -> Result<(), String> {
    let reader = primitive.reader(|_| Some(blob));
    let base = out.positions.len();
    let positions: Vec<[f32; 3]> = reader.read_positions().ok_or("primitive without POSITION")?.collect();
    let normals: Vec<[f32; 3]> = reader.read_normals().ok_or("primitive without NORMAL")?.collect();
    let uvs: Vec<[f32; 2]> = reader.read_tex_coords(0).ok_or("primitive without TEXCOORD_0")?.into_f32().collect();
    if normals.len() != positions.len() || uvs.len() != positions.len() {
        return Err(format!("attribute counts differ: {} positions, {} normals, {} uvs", positions.len(), normals.len(), uvs.len()));
    }
    let indices: Vec<usize> = match reader.read_indices() {
        Some(read) => read.into_u32().map(|i| i as usize + base).collect(),
        None => (base..base + positions.len()).collect(),
    };
    out.positions.extend(positions);
    out.normals.extend(normals);
    out.uvs.extend(uvs);
    out.triangles.extend(indices.chunks_exact(3).map(|t| [t[0], t[1], t[2]]));
    Ok(())
}

impl RashMesh {
    pub fn bounds(&self) -> Bounds {
        let mut bounds = Bounds { min: [f32::MAX; 3], max: [f32::MIN; 3] };
        for p in &self.positions {
            for axis in 0..3 {
                bounds.min[axis] = bounds.min[axis].min(p[axis]);
                bounds.max[axis] = bounds.max[axis].max(p[axis]);
            }
        }
        bounds
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    pub fn model() -> std::path::PathBuf {
        Path::new(env!("CARGO_MANIFEST_DIR")).join("../../godot/assets/caf/characters/face_04.glb")
    }

    #[test]
    fn loads_the_rash_guard_fabric() {
        let mesh = load(&model(), 4).expect("face_04 rash guard");
        let bounds = mesh.bounds();
        // Blender measured the same mesh at x ±0.62 m, height 1.04-1.60 m.
        assert!((bounds.max[0] - 0.62).abs() < 0.01 && (bounds.min[0] + 0.62).abs() < 0.01);
        assert!((bounds.min[1] - 1.04).abs() < 0.01 && (bounds.max[1] - 1.605).abs() < 0.01);
        assert!(mesh.triangles.len() > 2000);
    }

    #[test]
    fn reports_a_missing_mesh() {
        let error = load(&model(), 999).unwrap_err();
        assert!(error.contains("mesh 999 missing"));
    }
}
