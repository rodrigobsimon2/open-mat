// rea decompile_all
// name: FUN_82d71a10
// address: 0x82d71a10
// body: available
// range: 0x82d71a10-0x82d71c77 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fbfae1d891b8da7dd8fc7d544db958ba7c177f762a5cc8ba907cf3cf77288d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_lookup_probe/seeds.tsv (sha256 531dbe140b5c71a1b9d8847e1807a6b354462d484f03f8c31371101a6e115625: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d71a10(int param_1,uint param_2)

{
  if (-1 < param_1) {
    if (param_2 != 0) {
      if ((~param_2 & 0xc00000) == 0) {
        if ((0x31 < param_1) && (param_1 < 0x3c)) {
          return 1;
        }
        if ((0x6d < param_1) && (param_1 < 0x78)) {
          return 1;
        }
        if ((0xa9 < param_1) && (param_1 < 0xb4)) {
          return 1;
        }
        if ((0xe5 < param_1) && (param_1 < 0xf0)) {
          return 1;
        }
        if ((0x121 < param_1) && (param_1 < 300)) {
          return 1;
        }
      }
      if ((param_2 & 0x800000) != 0) {
        if ((9 < param_1) && (param_1 < 0x14)) {
          return 1;
        }
        if ((0x45 < param_1) && (param_1 < 0x50)) {
          return 1;
        }
        if ((0x81 < param_1) && (param_1 < 0x8c)) {
          return 1;
        }
        if ((0xbd < param_1) && (param_1 < 200)) {
          return 1;
        }
        if ((0xf9 < param_1) && (param_1 < 0x104)) {
          return 1;
        }
      }
      if ((param_2 & 0x400000) != 0) {
        if ((0x13 < param_1) && (param_1 < 0x1e)) {
          return 1;
        }
        if ((0x4f < param_1) && (param_1 < 0x5a)) {
          return 1;
        }
        if ((0x8b < param_1) && (param_1 < 0x96)) {
          return 1;
        }
        if ((199 < param_1) && (param_1 < 0xd2)) {
          return 1;
        }
        if ((0x103 < param_1) && (param_1 < 0x10e)) {
          return 1;
        }
      }
      if ((param_2 & 0x100000) != 0) {
        if ((0x1d < param_1) && (param_1 < 0x28)) {
          return 1;
        }
        if ((0x59 < param_1) && (param_1 < 100)) {
          return 1;
        }
        if ((0x95 < param_1) && (param_1 < 0xa0)) {
          return 1;
        }
        if ((0xd1 < param_1) && (param_1 < 0xdc)) {
          return 1;
        }
        if ((0x10d < param_1) && (param_1 < 0x118)) {
          return 1;
        }
      }
      if ((param_2 & 0x80000) != 0) {
        if ((0x27 < param_1) && (param_1 < 0x32)) {
          return 1;
        }
        if ((99 < param_1) && (param_1 < 0x6e)) {
          return 1;
        }
        if ((0x9f < param_1) && (param_1 < 0xaa)) {
          return 1;
        }
        if ((0xdb < param_1) && (param_1 < 0xe6)) {
          return 1;
        }
        if ((0x117 < param_1) && (param_1 < 0x122)) {
          return 1;
        }
      }
      if (param_2 != 0xd80000) {
        return 0;
      }
    }
    if ((((((-1 < param_1) && (param_1 < 10)) || ((0x3b < param_1 && (param_1 < 0x46)))) ||
         ((0x77 < param_1 && (param_1 < 0x82)))) || ((0xb3 < param_1 && (param_1 < 0xbe)))) ||
       ((0xef < param_1 && (param_1 < 0xfa)))) {
      return 1;
    }
  }
  return 0;
}

