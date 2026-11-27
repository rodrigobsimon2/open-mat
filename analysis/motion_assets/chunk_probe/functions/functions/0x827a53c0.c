// rea decompile_all
// name: FUN_827a53c0
// address: 0x827a53c0
// body: available
// range: 0x827a53c0-0x827a545b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7bb623cc2a825b2d05612cc9008058a2653ce900825780e17d109e4106715a94
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/chunk_probe/seeds.tsv (sha256 e2822244b32ac1f746e023128cf0eadbf962ef5db0f29cbc347cf45efab895e2: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827a53c0(undefined4 *param_1)

{
  param_1[4] = 1;
  *param_1 = &PTR_FUN_820ec06c;
  if (param_1[8] != 0) {
    func_0x823c2f98();
  }
  func_0x827a6328(param_1);
  func_0x827a6340(param_1,0);
  if (param_1[9] != 0) {
    func_0x823c2bd0();
    param_1[9] = 0;
  }
  if (param_1[8] != 0) {
    func_0x823c2bd0();
    param_1[8] = 0;
  }
  func_0x827a69c0(param_1);
  return;
}

