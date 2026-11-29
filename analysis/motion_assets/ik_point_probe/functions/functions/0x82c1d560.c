// rea decompile_all
// name: entry
// address: 0x82c1d560
// body: available
// range: 0x82c1d560-0x82c1d5b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a7974c6e9d2d667f8a47b8b0462f53b85baa402a518c4780eac2b615622f132
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ik_point_probe/seeds.tsv (sha256 54cca4d1847358f5d9e2b0e53c7b7d71db3b98f96db2ea614ed480a5352e0a35: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,int param_5)

{
  longlong lVar1;
  
  lVar1 = FUN_82efc908();
  if (param_5 != 0) {
    param_2 = func_0x82d62950(param_2);
    param_4 = func_0x82d62950(param_4);
  }
  func_0x82bf3a58(lVar1 + 0x114,param_2,param_3,param_4);
  return;
}

