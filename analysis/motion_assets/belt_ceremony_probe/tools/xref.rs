// xref <memory.bin> <hex addr>... : callers (bl/b), lis+D-form users and data pointers of each address.
use std::{env, fs};
const BASE: u32 = 0x8200_0000;
fn main() {
    let a: Vec<String> = env::args().collect();
    let b = fs::read(&a[1]).unwrap();
    let w: Vec<u32> = b.chunks_exact(4).map(|c| u32::from_be_bytes([c[0], c[1], c[2], c[3]])).collect();
    for t in &a[2..] {
        let t = u32::from_str_radix(t.trim_start_matches("0x"), 16).unwrap();
        let (mut calls, mut refs, mut ptrs) = (vec![], vec![], vec![]);
        for (i, &x) in w.iter().enumerate() {
            let at = BASE + 4 * i as u32;
            if x == t { ptrs.push(at); }
            if x >> 26 == 18 && x & 2 == 0 {
                let mut off = (x & 0x03ff_fffc) as i32;
                if off & 0x0200_0000 != 0 { off -= 0x0400_0000; }
                if at.wrapping_add(off as u32) == t { calls.push((at, x & 1)); }
            }
            if x >> 26 == 15 && (x >> 16) & 31 == 0 {
                let (reg, high) = ((x >> 21) & 31, (x & 0xffff) << 16);
                for j in i + 1..(i + 16).min(w.len()) {
                    let y = w[j];
                    let op = y >> 26;
                    if ![14, 32, 36, 34, 40, 48, 52, 38, 44].contains(&op) || (y >> 16) & 31 != reg { continue; }
                    let low = (y & 0xffff) as i16 as i32;
                    if high.wrapping_add(low as u32) == t { refs.push((at, op)); break; }
                }
            }
        }
        println!("{t:#x}");
        for (c, l) in calls { println!("  {} {c:#x}", if l == 1 { "bl" } else { "b" }); }
        for (r, op) in refs { println!("  ref {r:#x} op{op}"); }
        for p in ptrs { println!("  ptr {p:#x}"); }
    }
}
