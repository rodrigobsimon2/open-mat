//! Files of the disc image, by the offsets of analysis/xdvdfs_inventory.json.
use flate2::read::ZlibDecoder;
use serde_json::Value;
use std::{
    collections::HashMap,
    error::Error,
    fs::{self, File},
    io::{Read, Seek, SeekFrom},
};

const INVENTORY: &str = "analysis/xdvdfs_inventory.json";
/// A packed scene opens with 16 bytes of `YZLI` header, then a zlib stream.
const PACK_HEADER: usize = 16;

pub struct Disc {
    image: String,
    files: HashMap<String, (u64, usize)>,
}

impl Disc {
    pub fn open() -> Result<Disc, Box<dyn Error>> {
        let inventory: Value = serde_json::from_str(&fs::read_to_string(INVENTORY)?)?;
        let image = inventory["source"].as_str().ok_or("inventory without source")?.to_string();
        let mut files = HashMap::new();
        for entry in inventory["entries"].as_array().ok_or("inventory without entries")? {
            let place = (entry["iso_offset"].as_u64(), entry["size"].as_u64(), entry["path"].as_str());
            if let (Some(offset), Some(size), Some(path)) = place {
                files.insert(path.to_string(), (offset, size as usize));
            }
        }
        Ok(Disc { image, files })
    }

    pub fn read(&self, path: &str) -> Result<Vec<u8>, String> {
        let (offset, size) = *self.files.get(path).ok_or(format!("{path}: not on the disc"))?;
        let mut file = File::open(&self.image).map_err(|why| format!("{}: {why}", self.image))?;
        let mut bytes = vec![0; size];
        file.seek(SeekFrom::Start(offset)).map_err(|why| why.to_string())?;
        file.read_exact(&mut bytes).map_err(|why| format!("{path}: {why}"))?;
        Ok(bytes)
    }

    /// The inflated payload of a scene. Example: disc.scene(360000) reads 3600_00.ypc.yz.
    pub fn scene(&self, id: u32) -> Result<Vec<u8>, String> {
        let path = format!("DAT/pms/pb/{:04}_{:02}.ypc.yz", id / 100, id % 100);
        let packed = self.read(&path)?;
        let mut out = Vec::new();
        ZlibDecoder::new(&packed[PACK_HEADER..])
            .read_to_end(&mut out)
            .map_err(|why| format!("{path}: {why}"))?;
        Ok(out)
    }
}
