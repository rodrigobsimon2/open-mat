// rea decompile_all
// name: FUN_82cf79f8
// address: 0x82cf79f8
// body: available
// range: 0x82cf79f8-0x82cf7bd7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 175a53b2fc4bfe54f477f67159b847f3707254aa823333f5507da532d5dc1e84
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter2_probe/seeds.tsv (sha256 321791dcb4a2dcab2007bad8a87a577d41f50b11468be88d9289d17b5262aa66: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf79f8(undefined8 param_1,undefined8 param_2)

{
  float fVar1;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined2 uVar7;
  undefined8 uVar2;
  longlong lVar3;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  
  FUN_82efc904();
  iVar4 = FUN_82efd1b0();
  iVar5 = (**(code **)(*(int *)param_2 + 0xbc))(param_2);
  if ((iVar5 < 0) || (9 < iVar5)) {
    uVar6 = 0;
  }
  else {
    uVar6 = *(undefined4 *)((iVar5 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar5 = func_0x82c8be68(uVar6);
  dVar8 = (double)func_0x82cf5d50(iVar5 + 0xa8);
  uVar6 = DAT_83576fd8;
  if (0.0 < dVar8) {
    *(undefined4 *)(iVar4 + 0x90) = 0;
  }
  else {
    dVar13 = (double)DAT_8333b7bc;
    dVar12 = (double)((*(float *)(iVar5 + 0xf0) - *(float *)(iVar5 + 0xec)) *
                      (float)((double)*(float *)(iVar4 + 0x90) / dVar13) + *(float *)(iVar5 + 0xec))
    ;
    uVar7 = func_0x82c5d490(param_2);
    uVar2 = func_0x82b9a478(param_2,0);
    dVar8 = (double)func_0x82eddc80(uVar6,4,0x1f,uVar7,uVar2,param_2,0);
    lVar3 = func_0x82b9a478(param_2,0);
    dVar9 = (double)func_0x82eddc80(uVar6,4,0x1f,uVar7,lVar3 + 2,param_2,0);
    dVar10 = (double)func_0x82edbfd8(DAT_83576fd0,0x294);
    dVar11 = (double)func_0x82edbfd8(DAT_83576fd0,0x296);
    iVar5 = FUN_82ee6308(param_2,*(undefined4 *)(iVar5 + 0x220));
    *(float *)(iVar4 + 0x6c) = (float)((double)*(float *)(iVar4 + 0x6c) + dVar12);
    *(float *)(iVar4 + 0x54) =
         (float)((double)(float)(dVar10 + dVar8) * dVar12 + (double)*(float *)(iVar4 + 0x54));
    *(float *)(iVar4 + 0x58) =
         (float)((double)((*(float *)(iVar4 + 100) + (float)(longlong)iVar5) *
                         (float)(dVar11 + dVar9)) * dVar12 + (double)*(float *)(iVar4 + 0x58));
    fVar1 = DAT_833c80f0 * DAT_8333a044 + *(float *)(iVar4 + 0x90);
    *(float *)(iVar4 + 0x90) = fVar1;
    if (dVar13 < (double)fVar1) {
      *(float *)(iVar4 + 0x90) = (float)dVar13;
      FUN_82efd1fc();
      return;
    }
  }
  FUN_82efd1fc();
  return;
}

