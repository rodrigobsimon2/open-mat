// rea decompile_all
// name: FUN_82d8b0e0
// address: 0x82d8b0e0
// body: available
// range: 0x82d8b0e0-0x82d8b31f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 51c90e607454e6e1c2aa41673657ca07efe5c92eeb320b030becc2fc75ceb184
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_weights_probe/seeds.tsv (sha256 0d29c2fc7e4289891e26c675512f04299e241d195f247e1a57e9ab2560a363fa: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82d8b0e0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,longlong param_6,undefined8 param_7,ulonglong param_8)

{
  short sVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int *in_stack_00000054;
  int *in_stack_0000005c;
  
  piVar2 = (int *)FUN_82efc8e0();
  iVar6 = 0;
  uVar8 = 7;
  iVar4 = -1;
  iVar7 = 0;
  if ((((DAT_83574a08 != 0) && (iVar3 = (**(code **)(*piVar2 + 0xbc))(), -1 < iVar3)) &&
      (iVar3 < 10)) && (*(int *)((iVar3 + 0x5f) * 4 + DAT_83574a08) != 0)) {
    iVar3 = (**(code **)(*piVar2 + 0xbc))(piVar2);
    if ((iVar3 < 0) || (9 < iVar3)) {
      iVar3 = 0;
    }
    else {
      iVar3 = *(int *)((iVar3 + 0x5f) * 4 + DAT_83574a08);
    }
    if (*(int *)(iVar3 + 0x667c) != 0) {
      iVar6 = 0;
      goto LAB_82d8b2d4;
    }
  }
  if ((DAT_8344fb90 != 0) &&
     (iVar4 = func_0x82d88858(piVar2,param_2,param_3,param_4,param_5,param_6,param_7), iVar4 != -1))
  {
    for (iVar3 = func_0x82bfeb78(DAT_8344fb90,param_2,0); iVar3 != 0;
        iVar3 = func_0x82bfeb78(DAT_8344fb90,param_2,iVar3)) {
      iVar5 = func_0x82d88b50(piVar2,*(undefined2 *)(iVar3 + 2));
      if (iVar5 != 0) {
        uVar8 = 7;
        sVar1 = *(short *)((iVar4 + 2) * 2 + iVar3);
        iVar6 = (int)sVar1;
        iVar7 = iVar6 / 100 + (iVar6 >> 0x1f);
        iVar6 = iVar6 / 100;
        iVar7 = (int)sVar1 + (iVar7 - (iVar7 >> 0x1f)) * -100;
        if (iVar6 == 4) {
          if ((param_8 & 0xffffffff) != 0) {
            uVar8 = 2;
          }
        }
        else if (iVar6 == 5) {
          if ((int)param_6 == 2) {
            uVar8 = 1;
          }
          else {
            uVar8 = -(uint)(param_6 != 3) & 2;
          }
        }
        else if (iVar6 < 4) goto LAB_82d8b2b8;
        iVar6 = 3;
      }
LAB_82d8b2b8:
    }
  }
LAB_82d8b2d4:
  if ((DAT_8333a360 == 0) && ((param_8 & 0xffffffff) != 0)) {
    *(uint *)param_8 = uVar8;
  }
  if (in_stack_00000054 != (int *)0x0) {
    *in_stack_00000054 = iVar4;
  }
  if (in_stack_0000005c != (int *)0x0) {
    *in_stack_0000005c = iVar7;
  }
  return iVar6;
}

