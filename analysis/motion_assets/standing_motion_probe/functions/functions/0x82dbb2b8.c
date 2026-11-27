// rea decompile_all
// name: FUN_82dbb2b8
// address: 0x82dbb2b8
// body: available
// range: 0x82dbb2b8-0x82dbb477 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dddc5ce4ca8f964318d624b406208110f4f8e3b7c290a2809aa2005dad07db68
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_motion_probe/seeds.tsv (sha256 3873f7bbb40af25ae26284a44b1671d7a517c79e8a52821fcfb1038f5c8348cc: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82dbb2b8(undefined8 param_1,undefined8 param_2)

{
  int *piVar1;
  undefined4 *puVar5;
  int iVar6;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  char cVar7;
  undefined1 auStack_80 [128];
  
  puVar5 = (undefined4 *)FUN_82efc908();
  puVar5[2] = 0;
  *puVar5 = 0xffffffff;
  puVar5[4] = 0;
  puVar5[1] = 2;
  puVar5[7] = 0;
  puVar5[3] = 0xffffffff;
  puVar5[5] = 0;
  puVar5[6] = 0;
  puVar5[8] = 8;
  puVar5[9] = 1;
  puVar5[10] = 0;
  puVar5[0xb] = 0xffffffff;
  puVar5[0xc] = 0;
  puVar5[0xd] = 0;
  puVar5[0xe] = 0;
  puVar5[0xf] = 0xffffffff;
  puVar5[0x10] = 0xffffffff;
  puVar5[0x11] = 0xffffffff;
  puVar5[0x12] = 0;
  puVar5[0x13] = 0;
  piVar1 = (int *)param_2;
  iVar6 = func_0x82db1668(piVar1[1]);
  if ((iVar6 == 0) && (iVar6 = func_0x82db0240(piVar1[1]), iVar6 == 0)) {
    func_0x82ec55c0(param_2);
    iVar6 = func_0x82db0240();
    if (iVar6 != 0) goto LAB_82dbb430;
    iVar6 = func_0x82db4608(piVar1[1]);
    if ((iVar6 == 0) && (iVar6 = func_0x82db15a8(piVar1[1]), iVar6 == 0)) {
      iVar6 = func_0x82db5b50(param_2);
      if (iVar6 == 0) goto LAB_82dbb44c;
      uVar2 = func_0x82db9b98(param_2);
      uVar3 = func_0x82db3518(param_2,piVar1[1],uVar2);
      uVar4 = (**(code **)(*piVar1 + 0x118))(auStack_80,param_2,uVar3,uVar2,0);
      FUN_82efcac0(puVar5,uVar4,0x50);
      cVar7 = func_0x82b6f5d8(puVar5);
      if (cVar7 == '\0') goto LAB_82dbb44c;
      uVar2 = func_0x82dba2b8(auStack_80,param_2,uVar3,uVar2,0);
    }
    else {
      uVar2 = func_0x82dba870(auStack_80,param_2);
    }
  }
  else {
LAB_82dbb430:
    uVar2 = func_0x82dba7a8(auStack_80,param_2);
  }
  FUN_82efcac0(puVar5,uVar2,0x50);
LAB_82dbb44c:
  uVar2 = func_0x82db5cf8(auStack_80,param_2,puVar5);
  FUN_82efcac0(puVar5,uVar2,0x50);
  return puVar5;
}

