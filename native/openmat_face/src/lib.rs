//! openmat_face.bake_uv: the processor's texture pass in Rust (plan v4, section 6).

mod bake;
mod geometry;

use bake::{Scene, View};
use geometry::{Pose, Vec3};
use numpy::{PyArray1, PyArrayMethods, PyReadonlyArray2, PyReadonlyArray3};
use pyo3::exceptions::PyValueError;
use pyo3::prelude::*;
use pyo3::types::PyDict;

struct Photo<'py> {
    rgb: PyReadonlyArray3<'py, u8>,
    mask: PyReadonlyArray2<'py, u8>,
    camera: [f64; 4],
    pose: [f64; 6],
    quality: f64,
}

fn invalid(what: &str) -> PyErr {
    PyValueError::new_err(format!("bake_uv: {what}"))
}

fn item<'py>(view: &Bound<'py, PyDict>, key: &str) -> PyResult<Bound<'py, PyAny>> {
    view.get_item(key)?.ok_or_else(|| invalid(&format!("a view lacks '{key}'")))
}

fn photo<'py>(view: &Bound<'py, PyDict>) -> PyResult<Photo<'py>> {
    let out = Photo {
        rgb: item(view, "rgb")?.extract()?,
        // Read as bytes: NumPy booleans may hold any non-zero byte (PIL writes
        // 255), which is undefined behaviour in a Rust bool.
        mask: item(view, "mask")?.call_method1("astype", ("uint8",))?.extract()?,
        camera: item(view, "camera")?.extract()?,
        pose: item(view, "pose")?.extract()?,
        quality: item(view, "quality")?.extract()?,
    };
    let shape = out.rgb.as_array().dim();
    if shape.2 != 3 || out.mask.as_array().dim() != (shape.0, shape.1) || shape.0 < 2 || shape.1 < 2 {
        return Err(invalid("rgb must be [H,W,3] and mask [H,W] of the same size"));
    }
    if !out.camera.iter().chain(&out.pose).all(|v| v.is_finite()) {
        return Err(invalid("camera and pose must be finite"));
    }
    Ok(out)
}

fn points(array: &PyReadonlyArray2<f32>) -> PyResult<Vec<Vec3>> {
    let view = array.as_array();
    if view.ncols() != 3 || view.iter().any(|v| !v.is_finite()) {
        return Err(invalid("positions and normals must be finite [V,3]"));
    }
    Ok(view.rows().into_iter().map(|r| [r[0] as f64, r[1] as f64, r[2] as f64]).collect())
}

#[pyfunction]
#[pyo3(signature = (positions, normals, triangles, corner_uv, face_mask, views, base_rgb, tile_size=256))]
#[allow(clippy::too_many_arguments)]
fn bake_uv<'py>(
    py: Python<'py>,
    positions: PyReadonlyArray2<f32>,
    normals: PyReadonlyArray2<f32>,
    triangles: PyReadonlyArray2<u32>,
    corner_uv: PyReadonlyArray3<f32>,
    face_mask: PyReadonlyArray2<f32>,
    views: Vec<Bound<'py, PyDict>>,
    base_rgb: PyReadonlyArray3<u8>,
    tile_size: usize,
) -> PyResult<Bound<'py, PyDict>> {
    let (positions, normals) = (points(&positions)?, points(&normals)?);
    let size = face_mask.as_array().nrows();
    if base_rgb.as_array().dim() != (size, size, 3) || face_mask.as_array().ncols() != size || tile_size == 0 {
        return Err(invalid("base_rgb must be [S,S,3], face_mask [S,S] and tile_size above 0"));
    }
    let triangles: Vec<[usize; 3]> = triangles.as_array().rows().into_iter()
        .map(|r| [r[0] as usize, r[1] as usize, r[2] as usize]).collect();
    let uv = corner_uv.as_array();
    if uv.dim() != (triangles.len(), 3, 2) || uv.iter().any(|v| !v.is_finite()) {
        return Err(invalid("corner_uv must be finite [F,3,2]"));
    }
    if normals.len() != positions.len() || triangles.iter().flatten().any(|&i| i >= positions.len()) {
        return Err(invalid("a triangle points past the vertices"));
    }
    let corner_uv = (0..triangles.len())
        .map(|f| std::array::from_fn(|k| [uv[[f, k, 0]] as f64, uv[[f, k, 1]] as f64])).collect();
    let scene = Scene {
        positions, normals, triangles, corner_uv, size,
        face_mask: face_mask.as_slice()?,
        base_rgb: base_rgb.as_slice()?,
    };
    let photos = views.iter().map(photo).collect::<PyResult<Vec<_>>>()?;
    let mut prepared = Vec::with_capacity(photos.len());
    for p in &photos {
        let shape = p.rgb.as_array().dim();
        prepared.push(View {
            rgb: p.rgb.as_slice()?, mask: p.mask.as_slice()?, height: shape.0, width: shape.1,
            camera: p.camera, pose: Pose::new(&p.pose), quality: p.quality,
        });
    }
    let started = std::time::Instant::now();
    // The buffers are borrowed read-only for the whole call.
    let (albedo, coverage) = py.detach(|| bake::bake(&scene, &prepared, tile_size));
    let out = PyDict::new(py);
    out.set_item("albedo", PyArray1::from_vec(py, albedo).reshape([size, size, 3])?)?;
    out.set_item("coverage", PyArray1::from_vec(py, coverage).reshape([size, size])?)?;
    out.set_item("seconds", started.elapsed().as_secs_f64())?;
    Ok(out)
}

#[pymodule]
fn openmat_face(module: &Bound<'_, PyModule>) -> PyResult<()> {
    module.add_function(wrap_pyfunction!(bake_uv, module)?)
}
