//! Opens a Unity asset bundle and hands out its objects as JSON values.

use anyhow::{Context, Result};
use rabex::files::bundlefile::{BundleFileReader, ExtractionConfig};
use rabex::files::SerializedFile;
use rabex::tpk::TpkTypeTreeBlob;
use rabex::typetree::typetree_cache::sync::TypeTreeCache;
use serde_json::Value;
use std::io::Cursor;
use std::path::Path;

/// (class name, id inside the file, fields)
pub type Object = (String, i64, Value);

/// The objects of the given classes, e.g. `objects(path, &["AnimationClip"])`.
pub fn objects(path: &Path, classes: &[&str]) -> Result<Vec<Object>> {
    let known = TypeTreeCache::new(TpkTypeTreeBlob::embedded());
    let file = std::fs::read(path).with_context(|| path.display().to_string())?;
    let mut cursor = Cursor::new(file);
    let mut bundle = BundleFileReader::from_reader(&mut cursor, &ExtractionConfig::default().assume_recent_unity())?;
    let mut found = Vec::new();
    while let Some(mut inner) = bundle.next_serialized() {
        let reader = &mut Cursor::new(inner.read()?);
        let serialized = SerializedFile::from_reader(reader)?;
        for object in serialized.objects() {
            let class = format!("{:?}", object.m_ClassID);
            if classes.contains(&class.as_str()) {
                found.push((class, object.m_PathID, serialized.read::<Value>(object, &known, reader)?));
            }
        }
    }
    Ok(found)
}

pub fn number(value: &Value) -> f32 {
    value.as_f64().unwrap_or(0.0) as f32
}

pub fn list(value: &Value) -> &[Value] {
    value.as_array().map_or(&[], |items| items)
}
