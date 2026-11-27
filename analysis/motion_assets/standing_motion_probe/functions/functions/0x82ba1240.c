// rea decompile_all
// name: FUN_82ba1240
// address: 0x82ba1240
// body: available
// range: 0x82ba1240-0x82ba12d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dddc5ce4ca8f964318d624b406208110f4f8e3b7c290a2809aa2005dad07db68
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_motion_probe/seeds.tsv (sha256 3873f7bbb40af25ae26284a44b1671d7a517c79e8a52821fcfb1038f5c8348cc: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82ba1240(undefined8 param_1,undefined8 param_2,ulonglong param_3)

{
  int *piVar1;
  int iVar3;
  char cVar4;
  ulonglong uVar2;
  uint local_30;
  undefined4 local_2c [11];
  
  iVar3 = FUN_82efc90c();
  cVar4 = func_0x82b6f5d8(param_2);
  if (cVar4 == '\0') {
    local_30 = 0;
    func_0x82b9cb50(local_2c,iVar3,param_2,&local_30,0);
    if ((int)param_3 == -1) {
      param_3 = (ulonglong)local_30;
    }
    piVar1 = *(int **)(*(int *)(iVar3 + 0x6ee4) + 0x278);
    uVar2 = (**(code **)(*piVar1 + 0x18))(piVar1,local_2c[0],param_3);
    uVar2 = (-uVar2 & ~uVar2 & 0xffffffff) >> 0x1f;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

