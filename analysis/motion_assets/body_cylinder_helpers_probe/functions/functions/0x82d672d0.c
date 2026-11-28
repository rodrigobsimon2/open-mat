// rea decompile_all
// name: FUN_82d672d0
// address: 0x82d672d0
// body: available
// range: 0x82d672d0-0x82d6734f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 371def5403a640e74cc7d984e22e05cf26d85fb18290b2a9658c33b742ae0e70
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_cylinder_helpers_probe/seeds.tsv (sha256 9d83f48ea9c110742b65dafa817f4f9e53050788059c074c70bea92d4d4ea31f: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d672d0(ulonglong param_1)

{
  bool bVar1;
  undefined8 uVar2;
  
  uVar2 = 7;
  if ((param_1 & 0xffffffff) < 7) {
    bVar1 = (int)param_1 != 0;
    if (param_1 == 1 && bVar1) {
      return 5;
    }
    if (param_1 == 2 && bVar1) {
      return 4;
    }
    if (param_1 == 3 && bVar1) {
      return 3;
    }
    if (param_1 == 4 && bVar1) {
      return 2;
    }
    if (param_1 == 5 && bVar1) {
      return 1;
    }
    if (!bVar1) {
      return 6;
    }
    uVar2 = 0;
  }
  return uVar2;
}

