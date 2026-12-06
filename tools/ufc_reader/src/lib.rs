//! Read-only capture of the original game's ragdolls while the operator plays.
//! `layout` finds the objects, `frames` writes the records, `process` reads the
//! running game (Windows only).

pub mod frames;
pub mod layout;
#[cfg(windows)]
pub mod process;
