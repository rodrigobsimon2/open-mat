// rea decompile_all
// name: FUN_82d85540
// address: 0x82d85540
// body: available
// range: 0x82d85540-0x82d855c3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dddc5ce4ca8f964318d624b406208110f4f8e3b7c290a2809aa2005dad07db68
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_motion_probe/seeds.tsv (sha256 3873f7bbb40af25ae26284a44b1671d7a517c79e8a52821fcfb1038f5c8348cc: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d85540(undefined8 param_1,undefined8 param_2)

{
  int iVar2;
  undefined8 uVar1;
  
  iVar2 = func_0x82d72898(param_2,0xd80000);
  if ((iVar2 == 0) || (iVar2 = func_0x82d71d70(param_2,0xd80000), iVar2 != 0)) {
    uVar1 = 0xffffffffffffffff;
  }
  else {
    uVar1 = func_0x82d70fb0(param_2);
    uVar1 = func_0x82d84950(param_1,10,uVar1,0xffffffffffffffff,0xffffffffffffffff);
  }
  return uVar1;
}

