// rea decompile_all
// name: FUN_82cf3ff8
// address: 0x82cf3ff8
// body: available
// range: 0x82cf3ff8-0x82cf45bf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 175a53b2fc4bfe54f477f67159b847f3707254aa823333f5507da532d5dc1e84
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cf45a4 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cf45bc to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter2_probe/seeds.tsv (sha256 321791dcb4a2dcab2007bad8a87a577d41f50b11468be88d9289d17b5262aa66: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf3ff8(undefined8 param_1,ulonglong param_2,ulonglong param_3,int param_4,int param_5)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar6;
  undefined2 uVar10;
  undefined8 uVar4;
  longlong lVar5;
  int iVar7;
  int iVar8;
  uint uVar9;
  ulonglong uVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  
  iVar6 = FUN_82efc8f0();
  uVar3 = DAT_83576fd8;
  if (((param_2 & 0xffffffff) == 0) || ((param_3 & 0xffffffff) == 0)) goto LAB_82cf45ac;
  uVar10 = func_0x82c5d490(param_2);
  func_0x82c8be68(param_2);
  func_0x82cf33c0();
  uVar4 = func_0x82b9a478(param_2,0);
  dVar12 = (double)func_0x82eddc80(uVar3,4,0x1c,uVar10,uVar4,param_2,0);
  uVar4 = func_0x82b9a478(param_3,0);
  dVar13 = (double)func_0x82eddc80(uVar3,4,0x1c,uVar10,uVar4,param_3,0);
  iVar8 = (int)param_2;
  dVar15 = (double)(*(float *)(iVar8 + 0xf20) / *(float *)(iVar8 + 0xf1c));
  dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,0x277);
  dVar16 = 0.0;
  dVar12 = (double)(float)((double)(float)(dVar14 + dVar12) * dVar15);
  if (dVar12 < 0.0) {
    dVar12 = dVar16;
  }
  *(float *)(iVar6 + 0xc) = (float)((double)*(float *)(iVar6 + 0xc) + dVar12);
  iVar2 = (int)param_3;
  dVar14 = (double)(*(float *)(iVar2 + 0xf20) / *(float *)(iVar2 + 0xf1c));
  dVar12 = (double)func_0x82edbfd8(DAT_83576fd0,0x278);
  dVar12 = (double)(float)((double)(float)(dVar12 + dVar13) * dVar14);
  if (dVar12 < dVar16) {
    dVar12 = dVar16;
  }
  *(float *)(iVar6 + 0x10) = (float)((double)*(float *)(iVar6 + 0x10) + dVar12);
  lVar5 = func_0x82b9a478(param_2,0);
  dVar12 = (double)func_0x82eddc80(uVar3,4,0x1c,uVar10,lVar5 + 2,param_2,0);
  lVar5 = func_0x82b9a478(param_3,0);
  dVar13 = (double)func_0x82eddc80(uVar3,4,0x1c,uVar10,lVar5 + 2,param_3,0);
  bVar1 = *(byte *)(iVar8 + 0xdc4);
  dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,0x279);
  *(float *)(iVar6 + 0x14) = (float)(dVar14 + dVar12) * (float)bVar1 + *(float *)(iVar6 + 0x14);
  iVar7 = func_0x82c8be68(param_2);
  iVar7 = FUN_82ee6308(param_3,*(undefined4 *)(iVar7 + 0x220));
  dVar12 = (double)func_0x82edbfd8(DAT_83576fd0,0x27a);
  *(float *)(iVar6 + 0x18) =
       (float)(dVar12 + dVar13) * (float)(longlong)iVar7 + *(float *)(iVar6 + 0x18);
  if (param_4 == 2) {
    iVar7 = func_0x82edbf90(DAT_83576fd0,0x27c);
    lVar5 = (longlong)iVar7;
LAB_82cf42a8:
    dVar12 = (double)lVar5;
  }
  else {
    if (param_4 == 3) {
      iVar7 = func_0x82edbf90(DAT_83576fd0,0x27d);
      lVar5 = (longlong)iVar7;
      goto LAB_82cf42a8;
    }
    if (param_4 == 4) {
      iVar7 = func_0x82edbf90(DAT_83576fd0,0x27e);
      lVar5 = (longlong)iVar7;
      goto LAB_82cf42a8;
    }
    dVar12 = dVar16;
    if (param_4 == 5) {
      iVar7 = func_0x82edbf90(DAT_83576fd0,0x27f);
      lVar5 = (longlong)iVar7;
      goto LAB_82cf42a8;
    }
  }
  if ((*(int *)(iVar8 + 0x2c8c) != 0) && (*(int *)(iVar8 + 0xfc8) == 0)) {
    iVar8 = func_0x82edbf90(DAT_83576fd0,0x280);
    dVar12 = (double)(float)((double)(longlong)iVar8 + dVar12);
  }
  if (*(int *)(iVar6 + 0x98) != 0) {
    iVar8 = func_0x82edbf90(DAT_83576fd0,0x281);
    dVar12 = (double)(float)((double)(longlong)iVar8 + dVar12);
  }
  if ((*(int *)(iVar2 + 0x2c8c) != 0) && (*(int *)(iVar2 + 0xfc8) == 0)) {
    iVar8 = func_0x82edbf90(DAT_83576fd0,0x282);
    dVar12 = (double)(float)((double)(longlong)iVar8 + dVar12);
  }
  if (*(int *)(iVar6 + 0x9c) != 0) {
    iVar8 = func_0x82edbf90(DAT_83576fd0,0x283);
    dVar12 = (double)(float)((double)(longlong)iVar8 + dVar12);
  }
  if (param_4 == 6) {
    iVar8 = func_0x82edbf90(DAT_83576fd0,0x284);
LAB_82cf43cc:
    dVar12 = (double)(float)((double)(longlong)iVar8 + dVar12);
  }
  else if (param_4 == 7) {
    iVar8 = func_0x82edbf90(DAT_83576fd0,0x285);
    goto LAB_82cf43cc;
  }
  if (param_5 == 0) {
    iVar8 = func_0x82edbf90(DAT_83576fd0,0x286);
LAB_82cf441c:
    dVar12 = (double)(float)((double)(longlong)iVar8 + dVar12);
  }
  else if (param_5 == 2) {
    iVar8 = func_0x82edbf90(DAT_83576fd0,0x287);
    goto LAB_82cf441c;
  }
  *(float *)(iVar6 + 0x1c) = (float)((double)*(float *)(iVar6 + 0x1c) + dVar12);
  if (param_4 == 5) {
    if (DAT_83574906 == '\x01') {
      dVar12 = (double)FUN_82ee6fc0();
    }
    else {
      dVar12 = (double)func_0x82edbfd8(DAT_83576fd0,0x2a0);
      dVar13 = (double)func_0x82edbfd8(DAT_83576fd0,0x2a1);
      uVar11 = (ulonglong)(uint)(int)dVar13 - (ulonglong)(uint)(int)dVar12;
      iVar8 = 0;
      if (0 < (longlong)uVar11) {
        uVar9 = func_0x82ecf7e8(0xf,0);
        trapWord(6,uVar11,0);
        iVar8 = uVar9 - (int)((ulonglong)uVar9 / (uVar11 & 0xffffffff)) * (int)uVar11;
      }
      dVar12 = (double)(longlong)(iVar8 + (int)dVar12);
    }
    *(float *)(iVar6 + 0x20) = (float)(dVar12 + (double)*(float *)(iVar6 + 0x20));
  }
  iVar8 = func_0x82eddc18(uVar3,4,0x20,uVar10,0,param_2,0);
  iVar7 = func_0x82edbf90(DAT_83576fd0,0x2a3);
  *(float *)(iVar6 + 0x24) = (float)(longlong)(iVar7 + iVar8) + *(float *)(iVar6 + 0x24);
  iVar8 = func_0x82edbf90(DAT_83576fd0,0x2af);
  dVar12 = (double)func_0x82edbfd8(DAT_83576fd0,0x2b0);
  *(float *)(iVar6 + 0x60) = (float)dVar16;
  if ((float)(longlong)iVar8 * 0.01 <=
      (float)((double)*(float *)(iVar2 + 0xf20) / (double)*(float *)(iVar2 + 0xf1c))) {
    *(float *)(iVar6 + 100) = (float)((double)*(float *)(iVar2 + 0xf20) * dVar12);
    FUN_82efc940();
    return;
  }
  *(float *)(iVar6 + 100) = (float)dVar16;
LAB_82cf45ac:
  FUN_82efc940();
  return;
}

