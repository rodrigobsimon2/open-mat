// rea decompile_all
// name: FUN_82d6a148
// address: 0x82d6a148
// body: available
// range: 0x82d6a148-0x82d6a89f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82d6a148(void)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  float fVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  float *pfVar9;
  undefined4 *puVar10;
  int iVar11;
  undefined8 in_r0;
  int iVar12;
  longlong lVar13;
  int iVar15;
  ulonglong uVar14;
  undefined4 uVar16;
  undefined1 *puVar17;
  undefined8 uVar18;
  undefined1 *puVar19;
  undefined8 uVar20;
  longlong lVar21;
  double dVar22;
  double extraout_f1;
  double extraout_f1_00;
  double dVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  undefined1 in_vs32 [16];
  undefined1 auVar28 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs54 [16];
  undefined1 in_vs57 [16];
  undefined4 in_register_00010290;
  undefined4 in_register_00010294;
  undefined4 in_register_00010298;
  undefined4 in_vr41;
  float in_register_000102b0;
  float in_register_000102b4;
  float in_register_000102b8;
  float in_vr43;
  float in_register_000102e0;
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  float in_vr47;
  float in_register_00010320;
  float in_register_00010324;
  float in_register_00010328;
  float in_vr50;
  undefined4 in_register_00010330;
  undefined4 in_register_00010334;
  undefined4 in_register_00010338;
  undefined4 in_vr51;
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
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 auVar29 [16];
  float fVar30;
  float fVar31;
  float fVar32;
  float fVar33;
  undefined1 auVar34 [16];
  undefined1 local_190 [8];
  undefined8 local_188;
  float local_180 [2];
  undefined8 local_178;
  float local_170 [4];
  ulonglong local_160;
  undefined8 local_158;
  undefined1 auStack_150 [12];
  float local_144;
  undefined1 auStack_140 [16];
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [16];
  undefined1 auStack_110 [16];
  undefined1 auStack_100 [256];
  
  FUN_82efc8f0();
  lVar13 = FUN_82efd1b0();
  iVar11 = DAT_8344ac50;
  if (DAT_8344ac50 == 0) goto LAB_82d6a878;
  iVar7 = (int)lVar13;
  local_158 = *(undefined8 *)(iVar7 + 0x58);
  piVar1 = *(int **)(iVar7 + 0xbb0);
  iVar15 = *(int *)(iVar7 + 0x594) * 2;
  dVar27 = 0.0;
  local_160 = *(ulonglong *)(iVar7 + 0x50) & 0xffffffff00000000;
  iVar15 = (**(code **)(*piVar1 + 8))
                     (piVar1,*(undefined2 *)(iVar15 + piVar1[0x50]),iVar15,*(int *)(iVar7 + 0x594),
                      lVar13 + 0x50);
  uVar20 = *(undefined8 *)(iVar15 + 0x30);
  uVar18 = *(undefined8 *)(iVar15 + 0x38);
  local_178._0_4_ = (float)((ulonglong)uVar18 >> 0x20);
  if (*(int *)(iVar7 + 0x6c38) == 0) {
    fVar31 = 21.0;
    fVar30 = DAT_8333b5d0;
  }
  else {
    fVar31 = -114.5;
    fVar30 = DAT_8333b5d4;
  }
  dVar23 = (double)(ABS(fVar31 - local_178._0_4_) + fVar30);
  if (*(int *)(iVar7 + 0x3b54) == 0) {
    fVar30 = *(float *)(iVar11 + 0x2c) * (float)0x3f733333;
  }
  else {
    fVar30 = *(float *)(iVar11 + 0x2c);
  }
  dVar25 = (double)fVar30;
  dVar26 = 20.0;
  dVar24 = 1.0;
  local_178 = uVar18;
  if ((((double)*(float *)(iVar7 + 0x3b74) < dVar27) &&
      (*(float *)(iVar7 + 0x3b74) = (float)dVar27, *(int *)(iVar11 + 4) == 0)) &&
     (((lVar13 + 0x563eU != 0 && (*(short *)(iVar7 + 0x5640) == 7)) ||
      (((lVar13 + 0x563eU & 0xffffffff) != 0 && (*(short *)(iVar7 + 0x5640) == 9)))))) {
    FUN_82d69030(lVar13,3,uVar20,iVar15 + 0x30);
    func_0x827a47f8();
    uVar14 = func_0x82bc3fb0();
    if ((uVar14 & 1) != 0) {
      if (*(short *)(iVar7 + 0x5640) == 9) {
        *(float *)(iVar7 + 0x3b74) = (float)dVar26;
      }
      else {
        *(float *)(iVar7 + 0x3b74) = (float)dVar24;
      }
    }
  }
  if (*(int *)(iVar7 + 0x3b70) == -1) {
    uVar16 = func_0x82c005c0(iVar11,lVar13,0xffffffffffffffff);
    *(undefined4 *)(iVar7 + 0x3b70) = uVar16;
  }
  iVar12 = (int)in_r0;
  iVar15 = *(int *)(iVar7 + 0x3b6c);
  if (iVar15 == -1) {
    iVar15 = 0;
    if (0 < *(int *)(iVar11 + 0x34)) {
      lVar21 = 0;
      do {
        dVar22 = (double)func_0x8279e090(&stack0x00000000 + -0x160,
                                         lVar21 + (ulonglong)*(uint *)(iVar11 + 0x3c) + 0x20);
        iVar12 = (int)in_r0;
        if (dVar22 < (double)(float)((double)*(float *)(iVar7 + 0x3b74) + dVar25)) {
          *(int *)(iVar7 + 0x3b6c) = iVar15;
          if (*(int *)(iVar11 + 4) == 0) {
            if ((lVar13 == -0x563e) || (*(short *)(iVar7 + 0x5640) != 9)) {
              *(float *)(iVar7 + 0x3b74) = (float)dVar24;
            }
            else {
              *(float *)(iVar7 + 0x3b74) = (float)dVar26;
            }
          }
          break;
        }
        iVar15 = iVar15 + 1;
        lVar21 = lVar21 + 0x30;
      } while (iVar15 < *(int *)(iVar11 + 0x34));
    }
    iVar15 = *(int *)(iVar7 + 0x3b6c);
    if (iVar15 != -1) goto LAB_82d6a3a8;
    *(undefined4 *)(iVar7 + 0x3b74) = 0xbf800000;
    uVar3 = *(uint *)(iVar7 + 0x3b70);
    if (*(int *)(iVar7 + 0x3dc8) == 0) {
      dVar27 = (double)func_0x827a47f8((double)*(float *)((int)(((ulonglong)uVar3 +
                                                                 ((ulonglong)uVar3 & 0x7fffffff) * 2
                                                                & 0xffffffff) << 4) +
                                                         *(int *)(iVar11 + 0x38)));
      *(float *)(iVar7 + 0x3b64) = (float)dVar27;
    }
    if (*(int *)(iVar7 + 0x6c3c) != -1) goto LAB_82d6a878;
    auVar28 = vectorSplatImmediateSignedWord128(0);
    dVar27 = (double)(float)((double)*(float *)(iVar11 + 0xc) - dVar23);
    auVar28 = vectorUnpackD3D128(auVar28,4);
    uVar16 = auVar28._12_4_;
    uVar5 = auVar28._4_4_;
    uVar6 = auVar28._8_4_;
    fVar30 = *(float *)((int)(((ulonglong)uVar3 + ((ulonglong)uVar3 & 0x7fffffff) * 2 & 0xffffffff)
                             << 4) + *(int *)(iVar11 + 0x38));
    puVar10 = (undefined4 *)((uint)(auStack_140 + iVar12) & 0xfffffff0);
    *puVar10 = uVar16;
    puVar10[1] = uVar5;
    puVar10[2] = uVar6;
    puVar10[3] = uVar16;
    puVar10 = (undefined4 *)((uint)(auStack_130 + iVar12) & 0xfffffff0);
    *puVar10 = uVar16;
    puVar10[1] = uVar5;
    puVar10[2] = uVar6;
    puVar10[3] = uVar6;
    puVar10 = (undefined4 *)((uint)(auStack_120 + iVar12) & 0xfffffff0);
    *puVar10 = uVar16;
    puVar10[1] = uVar5;
    puVar10[2] = uVar6;
    puVar10[3] = uVar6;
    puVar10 = (undefined4 *)((uint)(auStack_110 + iVar12) & 0xfffffff0);
    *puVar10 = uVar16;
    puVar10[1] = uVar5;
    puVar10[2] = uVar6;
    puVar10[3] = uVar6;
    local_178 = local_158;
    func_0x827a47f8(-(double)fVar30);
    func_0x8279e418(&stack0x00000000 + -0x140);
    func_0x8279e918(&stack0x00000000 + -0x100,&stack0x00000000 + -0x140);
    altv207_13(in_vs32,in_vs38);
    altv207_13(in_vs32,in_vs37);
    altv207_13(in_vs32,in_vs36);
    altv207_13(in_vs32,in_vs39);
    altv207_13(in_vs32,in_vs43);
    altv207_13(in_vs32,in_vs42);
    altv207_13(in_vs32,in_vs41);
    altv207_13(in_vs32,in_vs39);
    altv207_13(in_vs32,in_vs36);
    *(undefined4 *)(iVar7 + 0x3b54) = 0;
    auVar28._4_4_ =
         in_register_000103f0 * in_register_000103f4 + in_register_000103f4 * in_register_000103d4 +
         in_register_000103f8 * in_register_000103e4 + in_vr63 * in_register_000103c4;
    auVar28._0_4_ =
         in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103d0 +
         in_register_000103f8 * in_register_000103e0 + in_vr63 * in_register_000103c0;
    auVar29._0_8_ = auVar28._0_8_;
    auVar29._8_4_ =
         in_register_000103f0 * in_register_000103f8 + in_register_000103f4 * in_register_000103d8 +
         in_register_000103f8 * in_register_000103e8 + in_vr63 * in_register_000103c8;
    auVar29._12_4_ =
         in_register_000103f0 * in_vr63 + in_register_000103f4 * in_vr61 +
         in_register_000103f8 * in_vr62 + in_vr63 * in_vr60;
    *(undefined1 (*) [16])((int)local_180 + iVar12 & 0xfffffff0) = auVar29;
    local_178 = CONCAT44((float)dVar27,local_178._4_4_);
    local_188 = CONCAT44((float)dVar27,(float)dVar24);
    altv207_13(in_vs32,in_vs38);
    pfVar9 = (float *)((int)local_180 + iVar12 & 0xfffffff0);
    *pfVar9 = in_register_000103f0 * in_register_000103b0 +
              in_register_000103f4 * in_register_00010390 +
              in_register_000103f8 * in_register_000103a0 + in_vr63 * in_register_00010380;
    pfVar9[1] = in_register_000103f0 * in_register_000103b4 +
                in_register_000103f4 * in_register_00010394 +
                in_register_000103f8 * in_register_000103a4 + in_vr63 * in_register_00010384;
    pfVar9[2] = in_register_000103f0 * in_register_000103b8 +
                in_register_000103f4 * in_register_00010398 +
                in_register_000103f8 * in_register_000103a8 + in_vr63 * in_register_00010388;
    pfVar9[3] = in_register_000103f0 * in_vr59 + in_register_000103f4 * in_vr57 +
                in_register_000103f8 * in_vr58 + in_vr63 * in_vr56;
    *(ulonglong *)(iVar7 + 0x3b40) = local_160;
    *(undefined8 *)(iVar7 + 0x3b48) = local_178;
  }
  else {
LAB_82d6a3a8:
    dVar25 = (double)(*(float *)(iVar7 + 0x3b74) + *(float *)(iVar11 + 0x2c));
    if (*(int *)(iVar11 + 4) == 0) {
      fVar30 = 0.7853982;
    }
    else {
      fVar30 = 1.1780972;
    }
    dVar22 = (double)fVar30;
    dVar26 = (double)FUN_82efdc58(dVar22);
    auVar29 = vectorSplatImmediateSignedWord128(1);
    vectorSplatImmediateSignedWord128(0);
    auVar34 = vectorConvertFromSignedFixedPoint128(auVar29,1);
    iVar2 = *(int *)(iVar7 + 0x3dc8);
    iVar8 = iVar15 * 0x30 + *(int *)(iVar11 + 0x3c);
    uVar18 = *(undefined8 *)(iVar8 + 0x20);
    local_188 = *(undefined8 *)(iVar8 + 0x28);
    puVar19 = &stack0x00000000 + -0x180;
    local_170[0] = (float)(dVar25 / (double)(float)dVar26);
    puVar17 = &stack0x00000000 + -0x170;
    altv207_13(in_vs32,in_vs40);
    altv207_13(in_vs32,in_vs37);
    local_178._4_4_ = (float)local_188;
    altv300_21(in_vs32,in_vs35);
    fVar30 = auVar29._0_4_ * auVar29._0_4_ + auVar29._4_4_ * auVar29._4_4_ +
             auVar29._8_4_ * auVar29._8_4_;
    auVar28 = vectorReciprocalSquareRootEstimateFloatingPoint(in_vs43);
    auVar28 = vectorMultiplyAddFloatingPoint(auVar28,in_vs42,auVar28);
    vectorConditionalSelect(auVar28,in_vs43,in_vs41);
    pfVar9 = (float *)((uint)(local_190 + iVar12) & 0xfffffff0);
    *pfVar9 = fVar30 * auVar34._0_4_;
    pfVar9[1] = fVar30 * auVar34._4_4_;
    pfVar9[2] = fVar30 * auVar34._8_4_;
    pfVar9[3] = fVar30 * auVar34._12_4_;
    altv207_13(auVar28,in_vs57);
    pfVar9 = (float *)((uint)(local_190 + iVar12) & 0xfffffff0);
    *pfVar9 = in_register_000103b0 * in_register_000103d0;
    pfVar9[1] = in_register_000103b4 * in_register_000103d0;
    pfVar9[2] = in_register_000103b8 * in_register_000103d0;
    pfVar9[3] = in_vr59 * in_register_000103d0;
    altv207_13(auVar28,in_vs54);
    pfVar9 = (float *)((uint)(local_190 + iVar12) & 0xfffffff0);
    *pfVar9 = in_register_000103e0 - in_register_00010390;
    pfVar9[1] = in_register_000103e4 - in_register_00010394;
    pfVar9[2] = in_register_000103e8 - in_register_00010398;
    pfVar9[3] = in_vr62 - in_vr57;
    pfVar9 = (float *)((uint)(local_190 + iVar12) & 0xfffffff0);
    fVar30 = *pfVar9;
    fVar31 = pfVar9[1];
    fVar32 = pfVar9[2];
    fVar33 = pfVar9[3];
    pfVar9 = (float *)((uint)(puVar19 + iVar12) & 0xfffffff0);
    *pfVar9 = fVar30;
    pfVar9[1] = fVar31;
    pfVar9[2] = fVar32;
    pfVar9[3] = fVar33;
    dVar26 = (double)local_178._4_4_;
    local_178 = local_188;
    if (iVar2 == 0) {
      altv207_13(auVar28,in_vs43);
      pfVar9 = (float *)((uint)(local_190 + iVar12) & 0xfffffff0);
      *pfVar9 = fVar30 - in_register_00010370;
      pfVar9[1] = fVar31 - in_register_00010374;
      pfVar9[2] = fVar32 - in_register_00010378;
      pfVar9[3] = fVar33 - in_vr55;
      altv207_13(auVar28,in_vs41);
      puVar10 = (undefined4 *)((uint)(auStack_150 + iVar12) & 0xfffffff0);
      *puVar10 = in_register_00010350;
      puVar10[1] = in_register_00010354;
      puVar10[2] = in_register_00010358;
      puVar10[3] = in_vr53;
      func_0x8279e1c8(0x400921fb60000000,&stack0x00000000 + -0x150,puVar19,&stack0x00000000 + -0x180
                     );
      local_144 = (float)dVar24;
      puVar19 = &stack0x00000000 + -0x180;
      puVar17 = &stack0x00000000 + -0x150;
      altv207_13(auVar28,in_vs38);
      fVar4 = auVar29._0_4_ * auVar29._0_4_ + auVar29._4_4_ * auVar29._4_4_ +
              auVar29._8_4_ * auVar29._8_4_;
      auVar28 = vectorMultiplyAddFloatingPoint(auVar28,in_vs42,auVar28);
      vectorConditionalSelect(auVar28,in_vs43,in_vs41);
      pfVar9 = (float *)((uint)(puVar19 + iVar12) & 0xfffffff0);
      *pfVar9 = fVar4 * auVar34._0_4_;
      pfVar9[1] = fVar4 * auVar34._4_4_;
      pfVar9[2] = fVar4 * auVar34._8_4_;
      pfVar9[3] = fVar4 * auVar34._12_4_;
      local_180[0] = (float)((ulonglong)uVar18 >> 0x20);
      local_178 = CONCAT44(local_178._0_4_,(float)dVar27);
      altv207_13(auVar28,in_vs36);
      puVar10 = (undefined4 *)((uint)(puVar17 + iVar12) & 0xfffffff0);
      *puVar10 = in_register_00010330;
      puVar10[1] = in_register_00010334;
      puVar10[2] = in_register_00010338;
      puVar10[3] = in_vr51;
      puVar17 = (undefined1 *)
                FUN_82efda48((double)local_180[0],(double)local_178._0_4_,puVar17,
                             &stack0x00000000 + -0x180,puVar19,&stack0x00000000 + -0x150);
      *(float *)(iVar7 + 0x3b64) = (float)extraout_f1;
      if (dVar27 < (double)*(float *)(iVar7 + 0x3b74)) {
        puVar17 = (undefined1 *)
                  func_0x827a47f8((double)*(float *)(iVar15 * 0x30 + *(int *)(iVar11 + 0x3c)));
        *(float *)(iVar7 + 0x3b64) = (float)extraout_f1_00;
      }
    }
    if (*(int *)(iVar7 + 0x6c3c) != -1) goto LAB_82d6a878;
    altv207_13(auVar28,in_vs43);
    pfVar9 = (float *)((uint)(local_190 + iVar12) & 0xfffffff0);
    *pfVar9 = in_register_00010320 - fVar30;
    pfVar9[1] = in_register_00010324 - fVar31;
    pfVar9[2] = in_register_00010328 - fVar32;
    pfVar9[3] = in_vr50 - fVar33;
    local_188._0_4_ = (undefined4)((ulonglong)local_188 >> 0x20);
    altv207_13(auVar28,in_vs41);
    fVar4 = auVar29._0_4_ * auVar29._0_4_ + auVar29._4_4_ * auVar29._4_4_ +
            auVar29._8_4_ * auVar29._8_4_;
    auVar28 = vectorMultiplyAddFloatingPoint(auVar28,in_vs42,auVar28);
    vectorConditionalSelect(auVar28,in_vs43,in_vs41);
    pfVar9 = (float *)((uint)(local_190 + iVar12) & 0xfffffff0);
    *pfVar9 = fVar4 * auVar34._0_4_;
    pfVar9[1] = fVar4 * auVar34._4_4_;
    pfVar9[2] = fVar4 * auVar34._8_4_;
    pfVar9[3] = fVar4 * auVar34._12_4_;
    local_188._4_4_ = (float)dVar27;
    dVar27 = (double)func_0x82f02310(dVar22,puVar17);
    altv207_13(auVar28,in_vs38);
    local_170[0] = (float)((double)(float)dVar27 * dVar25 - dVar23);
    altv300_21(auVar28,in_vs39);
    *(undefined4 *)(iVar7 + 0x3b54) = 1;
    pfVar9 = (float *)((uint)(local_190 + iVar12) & 0xfffffff0);
    *pfVar9 = in_register_000102f0 * in_register_000102e0;
    pfVar9[1] = in_register_000102f4 * in_register_000102e0;
    pfVar9[2] = in_register_000102f8 * in_register_000102e0;
    pfVar9[3] = in_vr47 * in_register_000102e0;
    auVar29 = altv207_13(auVar28,in_vs36);
    pfVar9 = (float *)((uint)(local_190 + iVar12) & 0xfffffff0);
    *pfVar9 = fVar30 + in_register_000102b0;
    pfVar9[1] = fVar31 + in_register_000102b4;
    pfVar9[2] = fVar32 + in_register_000102b8;
    pfVar9[3] = fVar33 + in_vr43;
    local_188 = CONCAT44(local_188._0_4_,(float)dVar26);
    altv207_13(auVar28,auVar29);
    puVar10 = (undefined4 *)((uint)(local_190 + iVar12) & 0xfffffff0);
    *puVar10 = in_register_00010290;
    puVar10[1] = in_register_00010294;
    puVar10[2] = in_register_00010298;
    puVar10[3] = in_vr41;
    *(undefined8 *)(iVar7 + 0x3b40) = uVar18;
    *(undefined8 *)(iVar7 + 0x3b48) = local_188;
  }
  *(float *)(iVar7 + 0x3b50) = (float)dVar23;
LAB_82d6a878:
  FUN_82efd1fc();
  return;
}

