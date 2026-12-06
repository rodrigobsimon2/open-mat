//! Ragdoll body rotations -> clip-convention local quaternions.
//!
//! Same conversion as the 06/12/2026 forensics (`analysis/motion_assets/
//! xenia_runtime/forensics/rag.py`, `match8.py`): local = R_parent^T R_bone,
//! then F^T local F with F = [[1,0,0],[0,0,1],[0,-1,0]] (Havok -> clip axes).

/// Column-vector rotation matrix, `m[row][col]`.
pub type Mat3 = [[f64; 3]; 3];
/// Quaternion in x, y, z, w order (the YANM key order).
pub type Quat = [f32; 4];

/// Order of the 27 bodies in the hkaRagdollInstance array (dump 0xaccec090).
pub const BODY_ORDER: [&str; 27] = [
    "Bip", "Bip Pelvis", "Bip L Thigh", "Bip R Thigh", "Bip Spine", "Bip R Calf", "Bip L Calf", "Bip Spine1",
    "Bip L Ankle", "Bip R Ankle", "Bip Spine2", "Bip R Foot", "Bip L Foot", "Bip L Clavicle", "Bip Neck",
    "Bip R Clavicle", "Bip L UpperArm", "Bip L Toe0", "Bip Head", "Bip R Toe0", "Bip R UpperArm",
    "Bip L Forearm", "Bip R Forearm", "Bip L Wrist", "Bip R Wrist", "Bip L Hand", "Bip R Hand",
];

/// Parent of each scored clip bone among the 23 core bones of the clip skeleton.
pub fn core_parent(bone: &str) -> Option<&'static str> {
    Some(match bone {
        "Bip Pelvis" | "Bip Spine" => "Bip",
        "Bip L Thigh" | "Bip R Thigh" => "Bip Pelvis",
        "Bip L Calf" => "Bip L Thigh",
        "Bip L Foot" => "Bip L Calf",
        "Bip L Toe0" => "Bip L Foot",
        "Bip R Calf" => "Bip R Thigh",
        "Bip R Foot" => "Bip R Calf",
        "Bip R Toe0" => "Bip R Foot",
        "Bip Spine1" => "Bip Spine",
        "Bip Spine2" => "Bip Spine1",
        "Bip Neck" | "Bip L Clavicle" | "Bip R Clavicle" => "Bip Spine2",
        "Bip Head" => "Bip Neck",
        "Bip L UpperArm" => "Bip L Clavicle",
        "Bip L Forearm" => "Bip L UpperArm",
        "Bip L Hand" => "Bip L Forearm",
        "Bip R UpperArm" => "Bip R Clavicle",
        "Bip R Forearm" => "Bip R UpperArm",
        "Bip R Hand" => "Bip R Forearm",
        _ => return None,
    })
}

/// Index of a body name in `BODY_ORDER`, or an error naming it.
pub fn body_index(name: &str) -> Result<usize, String> {
    BODY_ORDER.iter().position(|b| *b == name).ok_or_else(|| format!("bone {name:?} is not a ragdoll body"))
}

/// Rotation of a body transform at `+0xf0`: 16 big-endian floats, column j in words 4j..4j+2.
pub fn body_rotation(raw: &[u8]) -> Mat3 {
    let word = |k: usize| f32::from_be_bytes(raw[4 * k..4 * k + 4].try_into().unwrap()) as f64;
    let mut m = [[0.0; 3]; 3];
    for (row, line) in m.iter_mut().enumerate() {
        for (col, value) in line.iter_mut().enumerate() {
            *value = word(4 * col + row);
        }
    }
    m
}

/// Height (y) of a body transform's position, metres.
pub fn body_height(raw: &[u8]) -> f32 {
    f32::from_be_bytes(raw[52..56].try_into().unwrap())
}

fn mul(a: &Mat3, b: &Mat3) -> Mat3 {
    let mut out = [[0.0; 3]; 3];
    for r in 0..3 {
        for c in 0..3 {
            out[r][c] = (0..3).map(|k| a[r][k] * b[k][c]).sum();
        }
    }
    out
}

fn transpose(a: &Mat3) -> Mat3 {
    let mut out = [[0.0; 3]; 3];
    for r in 0..3 {
        for c in 0..3 {
            out[r][c] = a[c][r];
        }
    }
    out
}

/// Clip-convention local rotation of `child` under `parent` (both world, column vectors).
pub fn local_quat(parent: &Mat3, child: &Mat3) -> Quat {
    const F: Mat3 = [[1.0, 0.0, 0.0], [0.0, 0.0, 1.0], [0.0, -1.0, 0.0]];
    let local = mul(&transpose(parent), child);
    quat_of(&mul(&mul(&transpose(&F), &local), &F))
}

/// Rotation matrix -> unit quaternion (x, y, z, w).
pub fn quat_of(m: &Mat3) -> Quat {
    let t = m[0][0] + m[1][1] + m[2][2];
    let q = if t > 0.0 {
        let s = (t + 1.0).sqrt() * 2.0;
        [(m[2][1] - m[1][2]) / s, (m[0][2] - m[2][0]) / s, (m[1][0] - m[0][1]) / s, s / 4.0]
    } else {
        let i = (0..3).max_by(|&a, &b| m[a][a].total_cmp(&m[b][b])).unwrap();
        let (j, k) = ((i + 1) % 3, (i + 2) % 3);
        let s = (1.0 + m[i][i] - m[j][j] - m[k][k]).sqrt() * 2.0;
        let mut q = [0.0; 4];
        q[i] = s / 4.0;
        q[j] = (m[j][i] + m[i][j]) / s;
        q[k] = (m[k][i] + m[i][k]) / s;
        q[3] = (m[k][j] - m[j][k]) / s;
        q
    };
    [q[0] as f32, q[1] as f32, q[2] as f32, q[3] as f32]
}

/// Left/right counterpart of a bone name ("Bip L Hand" <-> "Bip R Hand").
pub fn mirror_name(bone: &str) -> String {
    bone.replace(" L ", " \u{0} ").replace(" R ", " L ").replace(" \u{0} ", " R ")
}

/// Mirror a pose across the clip's sagittal plane: swap sides, then (-x, y, -z, w).
pub fn mirror_pose(pose: &[Quat], partner: &[usize]) -> Vec<Quat> {
    partner.iter().map(|&p| [-pose[p][0], pose[p][1], -pose[p][2], pose[p][3]]).collect()
}

#[cfg(test)]
mod tests {
    use super::*;

    fn rot_z(deg: f64) -> Mat3 {
        let (s, c) = deg.to_radians().sin_cos();
        [[c, -s, 0.0], [s, c, 0.0], [0.0, 0.0, 1.0]]
    }

    #[test]
    fn quat_of_matches_axis_angle() {
        let q = quat_of(&rot_z(90.0));
        let h = (0.5f32).sqrt();
        assert!((q[2] - h).abs() < 1e-6 && (q[3] - h).abs() < 1e-6, "{q:?}");
        let q = quat_of(&rot_z(180.0));
        assert!((q[2].abs() - 1.0).abs() < 1e-6, "{q:?}");
    }

    #[test]
    fn local_of_same_rotation_is_identity() {
        let q = local_quat(&rot_z(37.0), &rot_z(37.0));
        assert!((q[3].abs() - 1.0).abs() < 1e-6, "{q:?}");
    }

    #[test]
    fn body_rotation_reads_columns() {
        let mut raw = vec![0u8; 64];
        for (k, v) in [(1usize, 1.0f32), (4, -1.0), (10, 1.0)] {
            raw[4 * k..4 * k + 4].copy_from_slice(&v.to_be_bytes());
        }
        assert_eq!(body_rotation(&raw), [[0.0, -1.0, 0.0], [1.0, 0.0, 0.0], [0.0, 0.0, 1.0]]);
    }

    #[test]
    fn mirror_swaps_sides() {
        assert_eq!(mirror_name("Bip L Hand"), "Bip R Hand");
        assert_eq!(mirror_name("Bip R Thigh"), "Bip L Thigh");
        assert_eq!(mirror_name("Bip Spine"), "Bip Spine");
        let pose = [[0.1, 0.2, 0.3, 0.9], [0.4, 0.5, 0.6, 0.7]];
        assert_eq!(mirror_pose(&pose, &[1, 0]), vec![[-0.4, 0.5, -0.6, 0.7], [-0.1, 0.2, -0.3, 0.9]]);
    }

    #[test]
    fn every_scored_bone_has_a_ragdoll_parent() {
        for bone in BODY_ORDER {
            if let Some(parent) = core_parent(bone) {
                assert!(body_index(parent).is_ok(), "{bone} -> {parent}");
            }
        }
    }
}
