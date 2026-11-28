// rea decompile_all
// name: FUN_82cbe080
// address: 0x82cbe080
// body: available
// range: 0x82cbe080-0x82cbe4d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1ae2e2a436242ab18b6ded52df4233eaa20c095efc9b6a5f85c32fe8576f7042
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_path_probe/seeds.tsv (sha256 ec1ee93677d0c369ac4362cc26ac693d54a960618626f65cdbf8750286a84b3a: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82cbe080(undefined8 param_1,ulonglong param_2)

{
  undefined4 uVar1;
  float *pfVar2;
  undefined4 *puVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  int in_r0;
  int iVar8;
  undefined8 *puVar9;
  int iVar10;
  longlong lVar7;
  undefined4 uVar11;
  undefined8 uVar12;
  int iVar13;
  undefined8 uVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs40 [16];
  undefined1 auVar19 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar20 [16];
  float in_register_000100d0;
  float in_register_000100d4;
  float in_register_000100d8;
  float in_vr13;
  undefined4 in_register_00010350;
  undefined4 in_register_00010354;
  undefined4 in_register_00010358;
  undefined4 in_vr53;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  undefined1 auVar21 [16];
  undefined1 auStack_f0 [8];
  undefined8 local_e8;
  float local_e0 [2];
  undefined8 local_d8;
  undefined1 local_d0 [8];
  undefined8 local_c8;
  float local_c0;
  undefined4 uStack_bc;
  float local_b8;
  undefined4 uStack_b4;
  float local_b0;
  float fStack_ac;
  float local_a8;
  float fStack_a4;
  undefined8 local_a0;
  undefined8 local_98;
  undefined8 local_90;
  undefined8 local_88;
  
  FUN_82efc8f0();
  iVar8 = FUN_82efd1b8();
  uVar11 = DAT_83574a08;
  iVar10 = DAT_8344ac50;
  iVar13 = (int)param_2;
  if (DAT_8344ac50 == 0) {
    FUN_82efd204(0);
  }
  else {
    uVar14 = 0;
    if ((param_2 & 0xffffffff) == 0) {
      iVar13 = iVar8 + 0x50;
    }
    local_c8 = *(undefined8 *)(iVar13 + 8);
    if (*(int *)(iVar8 + 0x74d4) == 1) {
      auVar21 = vectorSplatImmediateSignedWord128(0);
      uVar12 = *(undefined8 *)(iVar8 + 0x7610);
      local_d8 = *(undefined8 *)(iVar8 + 0x7618);
      vectorUnpackD3D128(auVar21,4);
      uVar1 = *(undefined4 *)(iVar8 + 0x2efc);
      auVar21 = vectorReciprocalEstimateFloatingPoint(in_vs43);
      altv207_13(in_vs43,in_vs42);
      altv207_13(auVar21,in_vs37);
      auVar19 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar21,in_vs41);
      pfVar2 = (float *)((int)local_e0 + in_r0 & 0xfffffff0);
      *pfVar2 = in_register_000103c0 + in_register_000103d0;
      pfVar2[1] = in_register_000103c4 + in_register_000103d4;
      pfVar2[2] = in_register_000103c8 + in_register_000103d8;
      pfVar2[3] = in_vr60 + in_vr61;
      altv207_13(auVar21,in_vs41);
      auVar19 = vectorMultiplyAddFloatingPoint(auVar21,auVar19,auVar21);
      auVar20 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar19,in_vs41);
      in_vs40 = vectorCompareEqualToFloatingPoint(auVar19,auVar19);
      in_vs32 = vectorMultiplyAddFloatingPoint(auVar19,auVar20,auVar19);
      vectorConditionalSelect(auVar21,in_vs32,in_vs40);
      pfVar2 = (float *)((int)local_e0 + in_r0 & 0xfffffff0);
      *pfVar2 = in_register_000103a0 * in_register_000100d0;
      pfVar2[1] = in_register_000103a4 * in_register_000100d4;
      pfVar2[2] = in_register_000103a8 * in_register_000100d8;
      pfVar2[3] = in_vr58 * in_vr13;
      local_98 = local_d8;
      iVar13 = func_0x82b7b3a8(uVar11,uVar1);
      local_90 = *(undefined8 *)(iVar13 + 0x1e0);
      local_88 = *(undefined8 *)(iVar13 + 0x1e8);
      in_vs42 = auVar21;
      local_e0[0] = (float)((ulonglong)uVar12 >> 0x20);
    }
    else {
      local_a0 = *(undefined8 *)(iVar8 + 0x7610);
      local_98 = *(undefined8 *)(iVar8 + 0x7618);
      local_90 = *(undefined8 *)(iVar8 + 0x7620);
      local_88 = *(undefined8 *)(iVar8 + 0x7628);
    }
    altv207_13(in_vs32,in_vs43);
    altv207_13(in_vs32,in_vs42);
    pfVar2 = (float *)((int)local_e0 + in_r0 & 0xfffffff0);
    *pfVar2 = in_register_00010380 - in_register_00010370;
    pfVar2[1] = in_register_00010384 - in_register_00010374;
    pfVar2[2] = in_register_00010388 - in_register_00010378;
    pfVar2[3] = in_vr56 - in_vr55;
    local_d8 = CONCAT44(local_d8._0_4_,local_88._4_4_);
    altv207_13(in_vs32,in_vs40);
    puVar3 = (undefined4 *)((int)local_e0 + in_r0 & 0xfffffff0);
    *puVar3 = in_register_00010350;
    puVar3[1] = in_register_00010354;
    puVar3[2] = in_register_00010358;
    puVar3[3] = in_vr53;
    dVar15 = (double)FUN_82efda48((double)local_e0[0],(double)local_d8._0_4_);
    dVar15 = (double)((float)dVar15 + 1.5707964);
    if (dVar15 <= 3.1415927410125732) {
      if (dVar15 < -3.1415927410125732) {
        dVar15 = (double)(float)(dVar15 + 6.2831854820251465);
      }
    }
    else {
      dVar15 = (double)(float)(dVar15 - 6.2831854820251465);
    }
    dVar16 = (double)FUN_82efdc58(dVar15);
    dVar16 = (double)(float)dVar16;
    dVar17 = (double)FUN_82efdb78(dVar15);
    local_b8 = (float)(dVar16 * -500.0);
    dVar16 = 0.0;
    dVar18 = 1.0;
    uStack_bc = 0;
    local_c0 = (float)dVar17 * -500.0;
    uStack_b4 = 0x3f800000;
    dVar17 = (double)FUN_82efdc58(dVar15);
    dVar17 = (double)(float)dVar17;
    dVar15 = (double)FUN_82efdb78(dVar15);
    uVar6 = local_88;
    uVar5 = local_98;
    fStack_ac = (float)dVar16;
    uVar12 = CONCAT44(local_c0,uStack_bc);
    fStack_a4 = (float)dVar18;
    uVar4 = CONCAT44(local_b8,uStack_b4);
    local_a8 = (float)(dVar17 * 500.0);
    local_e8 = CONCAT44(local_a8,fStack_a4);
    local_b0 = (float)dVar15 * 500.0;
    iVar13 = func_0x82cbc1e0(iVar8,local_a0,local_98,local_90,local_88,uVar12,uVar4,
                             CONCAT44(local_b0,fStack_ac));
    dVar15 = 50.0;
    if (iVar13 != 0) {
      FUN_82efcac0(auStack_f0,&local_b0,0x10);
      puVar9 = (undefined8 *)
               func_0x82cbbff8(&local_c0,iVar8,local_a0,uVar5,local_90,uVar6,uVar12,uVar4);
      uVar12 = *puVar9;
      uVar14 = puVar9[1];
      local_d8._0_4_ = (float)((ulonglong)uVar14 >> 0x20);
      local_e0[0] = (float)((ulonglong)uVar12 >> 0x20);
      *(undefined8 *)(iVar8 + 0x7788) = uVar14;
      *(undefined8 *)(iVar8 + 0x7780) = uVar12;
      dVar17 = (double)((float)((double)(SQRT(local_d8._0_4_ * local_d8._0_4_ +
                                              local_e0[0] * local_e0[0]) /
                                        (*(float *)(iVar10 + 0x10) * 2.0)) + dVar18) * 0.5);
      if ((dVar16 <= dVar17) && (dVar16 = dVar17, dVar18 < dVar17)) {
        dVar16 = dVar18;
      }
      local_d8 = uVar14;
      iVar10 = func_0x82cbbcd8(iVar8,local_d0);
      if (iVar10 == 0) {
        *(float *)(iVar8 + 0x766c) = (float)(dVar18 - dVar16);
      }
      else {
        *(float *)(iVar8 + 0x766c) = (float)dVar16;
      }
      *(float *)(iVar8 + 0x766c) = *(float *)(iVar8 + 0x766c) * 100.0;
      lVar7 = func_0x82b7b3a8(DAT_83574a08,*(undefined4 *)(iVar8 + 0x2efc));
      iVar13 = func_0x82cbbcd8(iVar8,lVar7 + 0x280);
      *(int *)(iVar8 + 0x7790) = iVar10;
      *(uint *)(iVar8 + 0x7794) = (uint)LZCOUNT(iVar10 - iVar13) >> 5;
      dVar16 = dVar15;
      if (*(int *)(iVar8 + 0x74e4) != 0) {
        dVar16 = 37.0;
      }
      uVar14 = 0;
      if (dVar16 <= (double)*(float *)(iVar8 + 0x766c)) {
        uVar14 = 1;
      }
    }
    uVar11 = func_0x82cbc3b8(dVar15,iVar8,*(undefined8 *)(*(int *)(iVar8 + 0x7518) + 0x50),
                             *(undefined8 *)(*(int *)(iVar8 + 0x7518) + 0x58),
                             *(undefined8 *)(*(int *)(iVar8 + 0x751c) + 0x50),
                             *(undefined8 *)(*(int *)(iVar8 + 0x751c) + 0x58),
                             *(undefined8 *)(iVar8 + 0x50),*(undefined8 *)(iVar8 + 0x58));
    *(undefined4 *)(iVar8 + 0x7690) = uVar11;
    FUN_82efd204(uVar14);
  }
  return;
}

