// rea decompile_all
// name: FUN_82d71c78
// address: 0x82d71c78
// body: available
// range: 0x82d71c78-0x82d71d6f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fbfae1d891b8da7dd8fc7d544db958ba7c177f762a5cc8ba907cf3cf77288d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_lookup_probe/seeds.tsv (sha256 531dbe140b5c71a1b9d8847e1807a6b354462d484f03f8c31371101a6e115625: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d71c78(int param_1,uint param_2)

{
  undefined8 uVar1;
  
  if (param_1 < 0) {
    return 0;
  }
  if (param_2 != 0) {
    if ((((((((~param_2 & 0xc00000) == 0) && (0x455 < param_1)) && (param_1 < 0x460)) ||
          ((((param_2 & 0x800000) != 0 && (0x42d < param_1)) && (param_1 < 0x438)))) ||
         ((((param_2 & 0x400000) != 0 && (0x437 < param_1)) && (param_1 < 0x442)))) ||
        ((((param_2 & 0x100000) != 0 && (0x441 < param_1)) && (param_1 < 0x44c)))) ||
       ((((param_2 & 0x80000) != 0 && (1099 < param_1)) && (param_1 < 0x456)))) {
      return 1;
    }
    if (param_2 != 0xd80000) {
      return 0;
    }
  }
  if ((param_1 < 0x424) || (uVar1 = 1, 0x42d < param_1)) {
    uVar1 = 0;
  }
  return uVar1;
}

