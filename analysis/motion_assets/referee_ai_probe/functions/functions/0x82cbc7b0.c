// rea decompile_all
// name: FUN_82cbc7b0
// address: 0x82cbc7b0
// body: available
// range: 0x82cbc7b0-0x82cbc957 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82cbc7b0(undefined8 param_1,undefined8 *param_2,undefined8 *param_3,ulonglong param_4)

{
  undefined8 uVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  int *piVar8;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 extraout_f1;
  undefined8 uVar11;
  
  uVar1 = FUN_82efc908();
  if ((param_4 & 0xffffffff) == 0) {
LAB_82cbc948:
    uVar1 = 0;
  }
  else {
    piVar8 = (int *)param_4;
    uVar11 = extraout_f1;
    iVar2 = (**(code **)(*piVar8 + 8))(param_4,piVar8[0x165]);
    uVar4 = *(undefined8 *)(iVar2 + 0x30);
    uVar10 = *(undefined8 *)(iVar2 + 0x38);
    iVar2 = (**(code **)(*piVar8 + 8))(param_4,piVar8[0x16a]);
    uVar6 = *(undefined8 *)(iVar2 + 0x30);
    uVar5 = *(undefined8 *)(iVar2 + 0x38);
    iVar2 = (**(code **)(*piVar8 + 8))(param_4,piVar8[0x16e]);
    uVar9 = *(undefined8 *)(iVar2 + 0x30);
    uVar7 = *(undefined8 *)(iVar2 + 0x38);
    iVar2 = (**(code **)(*piVar8 + 8))(param_4,piVar8[0x16f]);
    iVar3 = FUN_82cbc3b8(uVar11,uVar1,*param_2,param_2[1],*param_3,param_3[1],uVar4,uVar10);
    if ((iVar3 == 0) &&
       (iVar3 = FUN_82cbc3b8(uVar11,uVar1,*param_2,param_2[1],*param_3,param_3[1],uVar6,uVar5),
       iVar3 == 0)) {
      iVar3 = FUN_82cbc3b8(uVar11,uVar1,*param_2,param_2[1],*param_3,param_3[1],uVar9,uVar7);
      if ((iVar3 == 0) &&
         (iVar2 = FUN_82cbc3b8(uVar11,uVar1,*param_2,param_2[1],*param_3,param_3[1],
                               *(undefined8 *)(iVar2 + 0x30),*(undefined8 *)(iVar2 + 0x38)),
         iVar2 == 0)) goto LAB_82cbc948;
    }
    uVar1 = 1;
  }
  return uVar1;
}

