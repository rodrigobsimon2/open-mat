// rea decompile_all
// name: FUN_82cf7bd8
// address: 0x82cf7bd8
// body: available
// range: 0x82cf7bd8-0x82cf7eef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82cf7bd8(undefined8 param_1,undefined8 param_2)

{
  float fVar1;
  float fVar2;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar3;
  longlong lVar4;
  uint *puVar8;
  int *piVar9;
  float *pfVar10;
  float *pfVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  float local_e0 [2];
  ulonglong local_d8;
  undefined1 auStack_d0 [208];
  
  fVar2 = local_d8._0_4_;
  FUN_82efc908();
  iVar5 = FUN_82efd19c();
  piVar9 = (int *)param_2;
  iVar6 = (**(code **)(*piVar9 + 0xbc))(param_2);
  if ((iVar6 < 0) || (9 < iVar6)) {
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar7 = func_0x82c8be68(iVar6);
  dVar20 = (double)((float)piVar9[0x3c8] / (float)piVar9[0x3c7]);
  iVar7 = func_0x82ee6308(param_2,*(undefined4 *)(iVar7 + 0x220));
  local_d8 = (ulonglong)iVar7;
  dVar17 = (double)DAT_8333b808;
  dVar18 = (double)(longlong)local_d8;
  uVar3 = func_0x82b9a478(param_2,0);
  dVar12 = (double)FUN_82cf35d8(iVar5,piVar9[0x158e],uVar3);
  dVar15 = (double)(float)((double)DAT_8333b80c * dVar20);
  dVar16 = (double)*(float *)(iVar5 + 0x58);
  dVar14 = (double)(float)((double)DAT_8333b810 * dVar18);
  dVar21 = 0.0;
  dVar18 = dVar21;
  dVar20 = dVar21;
  iVar7 = func_0x82c8be68(iVar6);
  if (*(int *)(iVar7 + 0x9c) != 0) {
    dVar18 = (double)DAT_8333b814;
    iVar7 = func_0x82c8be68(iVar6);
    dVar21 = (double)(*(float *)(iVar7 + 0xa4) * DAT_8333b818);
  }
  dVar22 = dVar20;
  dVar13 = (double)FUN_82cf5d50(iVar5);
  if (dVar13 <= (double)(DAT_8333b9b8 * 0.01)) {
    *(float *)(iVar5 + 0x78) = (float)dVar22;
  }
  else {
    local_d8 = (ulonglong)*(byte *)(iVar6 + 0xdc4);
    dVar13 = (double)DAT_8333b9a4;
    dVar19 = 1.0;
    dVar20 = (double)(((float)local_d8 - (float)*(byte *)((int)piVar9 + 0xdc5)) * DAT_8333b9a8);
    lVar4 = func_0x82c8be68(iVar6);
    FUN_82efcac0(auStack_d0,lVar4 + 0x158,0x50);
    puVar8 = (uint *)func_0x82b9c8a8(iVar6,auStack_d0);
    if ((puVar8 != (uint *)0x0) && ((puVar8[8] & 1) != 0)) {
      local_d8 = ((ulonglong)*puVar8 / 0x2400000) % 10;
      dVar19 = (double)(float)((double)local_d8 + dVar19);
    }
    pfVar10 = &DAT_8333b9b0;
    if ((float)((double)(float)((double)DAT_8333b9ac * dVar19 + dVar20) + dVar13) <= DAT_8333b9b0) {
      pfVar10 = local_e0;
    }
    local_e0[0] = *pfVar10;
    pfVar10 = &DAT_8333b9b4;
    if (DAT_8333b9b4 <= local_e0[0]) {
      pfVar10 = local_e0;
    }
    fVar1 = *(float *)(iVar5 + 0x78);
    dVar20 = (double)*pfVar10;
    if (DAT_8333b9bc < fVar1) {
      pfVar10 = local_e0;
      if (dVar22 <= (double)(fVar1 - DAT_8333b9bc)) {
        pfVar10 = (float *)&local_d8;
      }
      pfVar11 = (float *)&local_d8;
      local_e0[0] = (float)((double)DAT_8333b9c0 * (double)*pfVar10 + dVar20);
      local_d8 = local_d8 & 0xffffffff;
      if ((double)local_e0[0] <= dVar22) {
        pfVar11 = local_e0;
      }
      dVar20 = (double)*pfVar11;
    }
    *(float *)(iVar5 + 0x78) = DAT_833c80f0 * DAT_8333a044 + fVar1;
  }
  local_d8 = CONCAT44((float)dVar22,local_d8._4_4_);
  fVar1 = (float)((double)(float)((double)(float)((double)(float)((double)(float)((double)(float)((
                                                  double)(float)(dVar20 + dVar21) + dVar18) + dVar14
                                                  ) + dVar15) + dVar16) + dVar12) + dVar17);
  *(float *)(iVar5 + 0x54) = fVar1;
  if (dVar22 <= (double)fVar1) {
    *(undefined4 *)(iVar5 + 0x54) = *(undefined4 *)(iVar5 + 0x54);
    FUN_82efd1e8();
  }
  else {
    *(float *)(iVar5 + 0x54) = fVar2;
    FUN_82efd1e8();
  }
  return;
}

