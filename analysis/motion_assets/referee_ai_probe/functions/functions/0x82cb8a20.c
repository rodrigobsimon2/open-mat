// rea decompile_all
// name: FUN_82cb8a20
// address: 0x82cb8a20
// body: available
// range: 0x82cb8a20-0x82cb91ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82cb8a20(void)

{
  int *piVar1;
  float fVar2;
  float *pfVar3;
  undefined4 *puVar4;
  ulonglong uVar5;
  int in_r0;
  int *piVar7;
  int iVar8;
  undefined8 *puVar9;
  int iVar10;
  int iVar11;
  undefined8 uVar6;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  ulonglong uVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs57 [16];
  undefined1 auVar22 [16];
  undefined1 in_vs58 [16];
  undefined1 auVar23 [16];
  undefined1 in_vs59 [16];
  undefined1 auVar24 [16];
  undefined4 in_register_000102b0;
  undefined4 in_register_000102b4;
  undefined4 in_register_000102b8;
  undefined4 in_vr43;
  undefined4 in_register_000102c0;
  undefined4 in_register_000102c4;
  undefined4 in_register_000102c8;
  undefined4 in_vr44;
  undefined4 in_register_000102d0;
  undefined4 in_register_000102d4;
  undefined4 in_register_000102d8;
  undefined4 in_vr45;
  undefined4 in_register_000102e0;
  undefined4 in_register_000102e4;
  undefined4 in_register_000102e8;
  undefined4 in_vr46;
  undefined4 in_register_000102f0;
  undefined4 in_register_000102f4;
  undefined4 in_register_000102f8;
  undefined4 in_vr47;
  undefined4 in_register_00010300;
  undefined4 in_register_00010304;
  undefined4 in_register_00010308;
  undefined4 in_vr48;
  undefined4 in_register_00010310;
  undefined4 in_register_00010314;
  undefined4 in_register_00010318;
  undefined4 in_vr49;
  undefined4 in_register_00010320;
  undefined4 in_register_00010324;
  undefined4 in_register_00010328;
  undefined4 in_vr50;
  undefined4 in_register_00010330;
  undefined4 in_register_00010334;
  undefined4 in_register_00010338;
  undefined4 in_vr51;
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float fVar25;
  float in_register_000103f4;
  float fVar26;
  float in_register_000103f8;
  float fVar27;
  float in_vr63;
  float fVar28;
  float fVar29;
  float fVar30;
  float fVar31;
  float fVar32;
  undefined1 auVar33 [16];
  float local_210 [2];
  undefined8 local_208;
  undefined8 local_200;
  longlong local_1f8;
  undefined8 local_1f0;
  undefined8 local_1e8;
  float local_1e0;
  float local_1dc;
  float local_1d8;
  float local_1d4;
  float local_1d0;
  float fStack_1cc;
  undefined8 local_1c8;
  float local_1c0;
  float local_1bc;
  float local_1b8;
  float local_1b4;
  float local_1b0;
  float local_1ac;
  float local_1a8;
  float local_1a4;
  float local_1a0;
  float local_19c;
  float local_198;
  float local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined1 auStack_180 [16];
  undefined1 auStack_170 [16];
  undefined1 auStack_160 [16];
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  float local_140;
  float local_13c;
  float local_138;
  float local_134;
  undefined4 local_130;
  undefined4 uStack_12c;
  undefined8 local_128;
  undefined1 local_120 [8];
  undefined8 local_118;
  float local_110;
  float local_10c;
  float local_108;
  float local_104;
  undefined8 local_f8;
  undefined1 auStack_f0 [240];
  
  uVar5 = local_1f0;
  FUN_82efc8f0();
  piVar7 = (int *)FUN_82efd1b8();
  iVar8 = piVar7[0x1d4d];
  if ((((iVar8 == 0) || (iVar8 == 2)) &&
      (piVar1 = (int *)piVar7[0x1d47 - (uint)(iVar8 == 0)], piVar1 != (int *)0x0)) &&
     (piVar1 != piVar7)) {
    iVar8 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[0x16b]);
    *(undefined8 *)(piVar7 + 0x1a30) = *(undefined8 *)(iVar8 + 0x30);
    *(undefined8 *)(piVar7 + 0x1a32) = *(undefined8 *)(iVar8 + 0x38);
  }
  else {
    puVar9 = (undefined8 *)FUN_82cb6c88(&local_130);
    local_208 = puVar9[1];
    *(undefined8 *)(piVar7 + 0x1a30) = *puVar9;
    *(undefined8 *)(piVar7 + 0x1a32) = local_208;
  }
  piVar1 = (int *)piVar7[0x2fd];
  iVar8 = piVar1[0x5b];
  if ((iVar8 != -1) && (piVar1[0x5a] != -1)) {
    iVar10 = (**(code **)(*piVar1 + 4))(piVar1,iVar8);
    iVar11 = (**(code **)(*(int *)piVar7[0x2fd] + 8))((int *)piVar7[0x2fd],iVar8);
    uVar6 = (**(code **)(*(int *)piVar7[0x2fd] + 8))((int *)piVar7[0x2fd],iVar8);
    local_128 = *(undefined8 *)(iVar10 + 0x38);
    uVar14 = *(undefined8 *)(iVar10 + 0x30);
    uVar13 = *(undefined8 *)(piVar7 + 0x1a30);
    local_1c8 = *(undefined8 *)(piVar7 + 0x1a32);
    dVar20 = 0.0;
    dVar18 = 1.0;
    local_190 = 0;
    local_18c = 0;
    local_188 = 0;
    local_184 = 0x3f800000;
    uVar15 = *(ulonglong *)(iVar11 + 0x30);
    uVar12 = *(undefined8 *)(iVar11 + 0x38);
    local_110 = 0.45378563;
    local_10c = -0.45378563;
    local_108 = 0.62831855;
    local_104 = -0.62831855;
    local_f8 = 0;
    altv207_13(in_vs32,in_vs57);
    local_200 = 0;
    local_1f8 = 0x3f80000000000000;
    altv207_13(in_vs32,in_vs42);
    local_118._4_4_ = (undefined4)local_1c8;
    pfVar3 = (float *)((int)local_210 + in_r0 & 0xfffffff0);
    *pfVar3 = in_register_000103f0 - in_register_000103e0;
    pfVar3[1] = in_register_000103f4 - in_register_000103e4;
    pfVar3[2] = in_register_000103f8 - in_register_000103e8;
    pfVar3[3] = in_vr63 - in_vr62;
    local_208._0_4_ = (undefined4)((ulonglong)uVar12 >> 0x20);
    local_208 = CONCAT44(local_208._0_4_,local_118._4_4_);
    auVar24 = altv207_13(in_vs32,in_vs37);
    fVar25 = in_register_000103e0 * in_register_000103e0 +
             in_register_000103e4 * in_register_000103e4 +
             in_register_000103e8 * in_register_000103e8;
    pfVar3 = (float *)((uint)(local_120 + in_r0) & 0xfffffff0);
    *pfVar3 = in_register_000103e0;
    pfVar3[1] = in_register_000103e4;
    pfVar3[2] = in_register_000103e8;
    pfVar3[3] = in_vr62;
    pfVar3 = (float *)((int)local_210 + in_r0 & 0xfffffff0);
    *pfVar3 = fVar25;
    pfVar3[1] = fVar25;
    pfVar3[2] = fVar25;
    pfVar3[3] = fVar25;
    local_210[0] = (float)(uVar15 >> 0x20);
    local_118 = local_1c8;
    if (local_210[0] <= 1.0) {
      altv207_13(in_vs32,auVar24);
      altv207_13(in_vs32,in_vs59);
      altv207_13(auVar24,in_vs56);
      altv207_13(auVar24,in_vs57);
      puVar4 = (undefined4 *)((uint)(auStack_180 + in_r0) & 0xfffffff0);
      *puVar4 = in_register_00010320;
      puVar4[1] = in_register_00010324;
      puVar4[2] = in_register_00010328;
      puVar4[3] = in_vr50;
      puVar4 = (undefined4 *)((int)&local_150 + in_r0 & 0xfffffff0);
      *puVar4 = in_register_00010310;
      puVar4[1] = in_register_00010314;
      puVar4[2] = in_register_00010318;
      puVar4[3] = in_vr49;
      puVar4 = (undefined4 *)((uint)(auStack_170 + in_r0) & 0xfffffff0);
      *puVar4 = in_register_00010300;
      puVar4[1] = in_register_00010304;
      puVar4[2] = in_register_00010308;
      puVar4[3] = in_vr48;
      puVar4 = (undefined4 *)((uint)(auStack_160 + in_r0) & 0xfffffff0);
      *puVar4 = in_register_000102f0;
      puVar4[1] = in_register_000102f4;
      puVar4[2] = in_register_000102f8;
      puVar4[3] = in_vr47;
    }
    else {
      auVar24 = vectorSplatImmediateSignedWord128(1);
      vectorSplatImmediateSignedWord128(0);
      auVar33 = vectorConvertFromSignedFixedPoint128(auVar24,1);
      auVar24 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
      vectorConditionalSelect(auVar24,in_vs43,in_vs41);
      pfVar3 = (float *)((int)local_210 + in_r0 & 0xfffffff0);
      *pfVar3 = fVar25 * auVar33._0_4_;
      pfVar3[1] = fVar25 * auVar33._4_4_;
      pfVar3[2] = fVar25 * auVar33._8_4_;
      pfVar3[3] = fVar25 * auVar33._12_4_;
      local_208._4_4_ = 0;
      pfVar3 = (float *)((int)local_210 + in_r0 & 0xfffffff0);
      fVar29 = *pfVar3;
      fVar30 = pfVar3[1];
      fVar31 = pfVar3[2];
      fVar32 = pfVar3[3];
      pfVar3 = (float *)((int)&local_1d0 + in_r0 & 0xfffffff0);
      *pfVar3 = fVar29;
      pfVar3[1] = fVar30;
      pfVar3[2] = fVar31;
      pfVar3[3] = fVar32;
      altv207_13(auVar24,in_vs43);
      auVar23 = altv207_13(auVar24,in_vs58);
      auVar22 = altv207_13(auVar23,in_vs56);
      altv207_13(auVar23,auVar22);
      puVar4 = (undefined4 *)((uint)(auStack_180 + in_r0) & 0xfffffff0);
      *puVar4 = in_register_000103a0;
      puVar4[1] = in_register_000103a4;
      puVar4[2] = in_register_000103a8;
      puVar4[3] = in_vr58;
      puVar4 = (undefined4 *)((uint)(auStack_170 + in_r0) & 0xfffffff0);
      *puVar4 = in_register_00010390;
      puVar4[1] = in_register_00010394;
      puVar4[2] = in_register_00010398;
      puVar4[3] = in_vr57;
      puVar4 = (undefined4 *)((uint)(auStack_160 + in_r0) & 0xfffffff0);
      *puVar4 = in_register_00010380;
      puVar4[1] = in_register_00010384;
      puVar4[2] = in_register_00010388;
      puVar4[3] = in_vr56;
      puVar4 = (undefined4 *)((int)&local_150 + in_r0 & 0xfffffff0);
      *puVar4 = in_register_000103b0;
      puVar4[1] = in_register_000103b4;
      puVar4[2] = in_register_000103b8;
      puVar4[3] = in_vr59;
      fVar26 = fVar25;
      fVar27 = fVar25;
      fVar28 = fVar25;
      func_0x82254bb0(auStack_180,local_210,&local_200);
      altv207_13(auVar24,in_vs37);
      fVar2 = fVar25 * fVar25 + fVar26 * fVar26 + fVar27 * fVar27;
      in_vs32 = vectorMultiplyAddFloatingPoint(auVar24,in_vs41,auVar24);
      auVar24 = vectorConditionalSelect(in_vs32,in_vs43,in_vs40);
      pfVar3 = (float *)((int)local_210 + in_r0 & 0xfffffff0);
      *pfVar3 = fVar2 * auVar33._0_4_;
      pfVar3[1] = fVar2 * auVar33._4_4_;
      pfVar3[2] = fVar2 * auVar33._8_4_;
      pfVar3[3] = fVar2 * auVar33._12_4_;
      altv207_13(in_vs32,in_vs35);
      fVar25 = fVar25 * fVar29 + fVar26 * fVar30 + fVar27 * fVar31;
      vectorNegativeMultiplySubtractFloatingPoint(in_vs32,in_vs42,auVar24);
      pfVar3 = (float *)((int)local_210 + in_r0 & 0xfffffff0);
      *pfVar3 = fVar25;
      pfVar3[1] = fVar25;
      pfVar3[2] = fVar25;
      pfVar3[3] = fVar25;
      pfVar3 = (float *)((int)local_210 + in_r0 & 0xfffffff0);
      *pfVar3 = fVar28 * fVar31;
      pfVar3[1] = fVar28 * fVar32;
      pfVar3[2] = fVar28 * fVar30;
      pfVar3[3] = fVar26 * fVar31;
      local_208 = CONCAT44(local_208._0_4_,(float)dVar18);
      altv207_13(in_vs32,in_vs42);
      puVar4 = (undefined4 *)((int)local_210 + in_r0 & 0xfffffff0);
      *puVar4 = in_register_00010330;
      puVar4[1] = in_register_00010334;
      puVar4[2] = in_register_00010338;
      puVar4[3] = in_vr51;
      local_1e8 = local_208;
      dVar16 = (double)func_0x824bf0d0((double)local_210[0],local_210);
      if ((double)DAT_8333a134 < dVar16) {
        func_0x827a3e88(&local_190,&local_1f0);
        func_0x827a3bb8(&local_190,auStack_f0);
        func_0x82221ea8(auStack_180,auStack_f0,auStack_180);
      }
      func_0x8279e918(auStack_f0,uVar6);
      func_0x82221ea8(auStack_180,auStack_f0,auStack_180);
      local_1f0 = uVar15;
    }
    func_0x8279f228(iVar10,&local_1d0);
    func_0x8279f228(auStack_180,&local_1f0);
    local_1c8 = CONCAT44((float)dVar20,local_1c8._4_4_);
    fVar25 = local_110;
    if ((local_110 < local_1f0._4_4_) || (fVar25 = local_10c, local_1f0._4_4_ < local_10c)) {
      local_1f0 = CONCAT44(local_1f0._0_4_,fVar25);
    }
    fVar25 = local_108;
    if ((local_108 < local_1f0._0_4_) ||
       (fVar2 = local_1f0._0_4_, fVar25 = local_104, local_1f0._0_4_ < local_104)) {
      fVar2 = fVar25;
      local_1f0 = local_1f0 & 0xffffffff;
    }
    local_1d0 = (float)((ulonglong)uVar13 >> 0x20);
    dVar16 = (double)func_0x827a47f8((double)(fVar2 - local_1d0));
    fStack_1cc = (float)uVar13;
    dVar17 = (double)func_0x827a47f8((double)(local_1f0._4_4_ - fStack_1cc));
    func_0x827a47f8((double)(float)((double)local_1d0 + dVar16));
    func_0x827a47f8((double)(float)((double)fStack_1cc + dVar17));
    local_1e8 = CONCAT44(local_1c8._0_4_,local_1e8._4_4_);
    piVar7[0x1a34] = (int)(float)dVar18;
    local_1c0 = (float)dVar20;
    local_1bc = (float)dVar20;
    local_1b8 = (float)dVar20;
    local_1b4 = (float)dVar18;
    local_1e0 = (float)dVar20;
    local_1dc = (float)dVar20;
    local_1d8 = (float)dVar20;
    local_1d4 = (float)dVar18;
    local_140 = (float)dVar20;
    local_13c = (float)dVar20;
    local_138 = (float)dVar20;
    local_134 = (float)dVar18;
    local_1a0 = (float)dVar20;
    local_19c = (float)dVar20;
    local_198 = (float)dVar20;
    local_194 = (float)dVar18;
    local_1b0 = (float)dVar20;
    local_1ac = (float)dVar20;
    local_1a8 = (float)dVar20;
    local_1a4 = (float)dVar18;
    *(ulonglong *)(piVar7 + 0x1a24) = uVar5;
    *(undefined8 *)(piVar7 + 0x1a26) = local_1e8;
    func_0x827a3f78(&local_1c0,iVar10);
    local_200 = CONCAT44((float)dVar18,(float)dVar20);
    local_1f8 = (ulonglong)(uint)(float)dVar20 << 0x20;
    func_0x827a3e88((double)(float)piVar7[0x1a24],&local_140,&local_200);
    local_200 = CONCAT44((float)dVar20,(float)dVar18);
    local_1f8 = (ulonglong)(uint)(float)dVar20 << 0x20;
    func_0x827a3e88((double)(float)piVar7[0x1a25],&local_1a0,&local_200);
    local_200 = CONCAT44((float)dVar20,(float)dVar20);
    local_1f8 = (ulonglong)(uint)(float)dVar18 << 0x20;
    func_0x827a3e88((double)(float)piVar7[0x1a26],&local_1b0,&local_200);
    func_0x827a43c0(&local_1e0,&local_140,&local_1a0);
    func_0x827a43c0(&local_1e0,&local_1e0,&local_1b0);
    func_0x827a3b08(&local_1e0);
    func_0x827a4488(dVar18,&local_1c0,&local_1c0,&local_1e0);
    func_0x827a3bb8(&local_1c0,auStack_180);
    func_0x8279f228(auStack_180,piVar7 + 0x1a24);
    if (dVar20 < (double)(float)piVar7[0x1a34]) {
      uVar12 = *(undefined8 *)(piVar7 + 0x1a24);
      local_1f8 = *(longlong *)(piVar7 + 0x1a26);
      local_200._0_4_ = (float)((ulonglong)uVar12 >> 0x20);
      fVar25 = local_200._0_4_ - (float)piVar7[0x1a28];
      local_200 = uVar12;
      dVar18 = (double)func_0x827a47f8((double)fVar25);
      dVar20 = 0.05000000074505806;
      dVar19 = (double)(float)(dVar18 * 0.05000000074505806);
      dVar18 = (double)func_0x827a47f8((double)(local_200._4_4_ - (float)piVar7[0x1a29]));
      dVar17 = (double)(float)(dVar18 * dVar20);
      dVar18 = (double)func_0x827a47f8((double)(local_1f8._0_4_ - (float)piVar7[0x1a2a]));
      dVar21 = (double)(float)(dVar18 * dVar20);
      dVar20 = -0.0872664600610733;
      dVar16 = 0.0872664600610733;
      dVar18 = dVar20;
      if ((-0.0872664600610733 <= dVar19) && (dVar18 = dVar19, 0.0872664600610733 < dVar19)) {
        dVar18 = dVar16;
      }
      dVar19 = dVar20;
      if ((-0.0872664600610733 <= dVar17) && (dVar19 = dVar17, 0.0872664600610733 < dVar17)) {
        dVar19 = dVar16;
      }
      if ((-0.0872664600610733 <= dVar21) && (dVar20 = dVar21, 0.0872664600610733 < dVar21)) {
        dVar20 = dVar16;
      }
      dVar18 = (double)func_0x827a47f8((double)(float)((double)(float)piVar7[0x1a28] + dVar18));
      piVar7[0x1a28] = (int)(float)dVar18;
      dVar18 = (double)func_0x827a47f8((double)(float)((double)(float)piVar7[0x1a29] + dVar19));
      piVar7[0x1a29] = (int)(float)dVar18;
      dVar18 = (double)func_0x827a47f8((double)(float)(dVar20 + (double)(float)piVar7[0x1a2a]));
      piVar7[0x1a2a] = (int)(float)dVar18;
    }
    func_0x8279ec00(auStack_180,piVar7 + 0x1a28);
    local_130 = (undefined4)((ulonglong)uVar14 >> 0x20);
    local_150 = local_130;
    local_148 = local_128._0_4_;
    uStack_12c = (undefined4)uVar14;
    local_14c = uStack_12c;
    altv207_13(in_vs32,in_vs42);
    altv207_13(in_vs32,in_vs40);
    auVar24 = altv207_13(in_vs32,in_vs41);
    altv207_13(in_vs32,auVar24);
    puVar4 = (undefined4 *)(in_r0 + iVar10 & 0xfffffff0);
    *puVar4 = in_register_000102e0;
    puVar4[1] = in_register_000102e4;
    puVar4[2] = in_register_000102e8;
    puVar4[3] = in_vr46;
    puVar4 = (undefined4 *)(iVar10 + 0x10U & 0xfffffff0);
    *puVar4 = in_register_000102d0;
    puVar4[1] = in_register_000102d4;
    puVar4[2] = in_register_000102d8;
    puVar4[3] = in_vr45;
    puVar4 = (undefined4 *)(iVar10 + 0x20U & 0xfffffff0);
    *puVar4 = in_register_000102b0;
    puVar4[1] = in_register_000102b4;
    puVar4[2] = in_register_000102b8;
    puVar4[3] = in_vr43;
    puVar4 = (undefined4 *)(in_r0 + iVar10 + 0x30 & 0xfffffff0);
    *puVar4 = in_register_000102c0;
    puVar4[1] = in_register_000102c4;
    puVar4[2] = in_register_000102c8;
    puVar4[3] = in_vr44;
    func_0x82221ea8(iVar11,uVar6,iVar10);
  }
  FUN_82efd204();
  return;
}

