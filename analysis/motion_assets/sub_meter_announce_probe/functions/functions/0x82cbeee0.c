// rea decompile_all
// name: FUN_82cbeee0
// address: 0x82cbeee0
// body: available
// range: 0x82cbeee0-0x82cbf62f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82cbeee0(void)

{
  int iVar1;
  int *piVar2;
  float *pfVar3;
  undefined4 *puVar4;
  bool bVar5;
  bool bVar6;
  undefined8 in_r0;
  int iVar7;
  int iVar8;
  undefined8 uVar9;
  ulonglong uVar10;
  int *piVar11;
  uint uVar12;
  undefined8 uVar13;
  undefined8 *puVar14;
  uint uVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 auVar21 [16];
  undefined1 auVar22 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar23 [16];
  undefined1 auVar24 [16];
  float in_register_000100d0;
  float in_register_000100d4;
  float in_register_000100d8;
  float in_vr13;
  undefined4 in_register_00010200;
  undefined4 in_register_00010204;
  undefined4 in_register_00010208;
  undefined4 in_vr32;
  float in_register_00010220;
  float in_register_00010224;
  float in_register_00010228;
  float in_vr34;
  float in_register_00010230;
  float in_register_00010234;
  float in_register_00010238;
  float in_vr35;
  undefined4 in_register_00010240;
  undefined4 in_register_00010244;
  undefined4 in_register_00010248;
  undefined4 in_vr36;
  float in_register_00010260;
  float in_register_00010264;
  float in_register_00010268;
  float in_vr38;
  float in_register_00010270;
  float in_register_00010274;
  float in_register_00010278;
  float in_vr39;
  undefined4 in_register_00010280;
  undefined4 in_register_00010284;
  undefined4 in_register_00010288;
  undefined4 in_vr40;
  float in_register_000102a0;
  float in_register_000102a4;
  float in_register_000102a8;
  float in_vr42;
  float in_register_000102b0;
  float in_register_000102b4;
  float in_register_000102b8;
  float in_vr43;
  undefined4 in_register_000102c0;
  undefined4 in_register_000102c4;
  undefined4 in_register_000102c8;
  undefined4 in_vr44;
  float in_register_000102e0;
  float in_register_000102e4;
  float in_register_000102e8;
  float in_vr46;
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  float in_vr47;
  float in_register_00010300;
  float in_register_00010304;
  float in_register_00010308;
  float in_vr48;
  float in_register_00010320;
  float in_register_00010324;
  float in_register_00010328;
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  undefined1 auVar25 [16];
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float fVar26;
  float fVar27;
  float fVar29;
  float fVar30;
  float fVar31;
  float fVar32;
  undefined1 auVar28 [16];
  float fVar33;
  float fVar35;
  undefined1 auVar34 [16];
  float local_120 [2];
  undefined8 local_118;
  undefined8 local_110;
  undefined8 local_108;
  float local_100 [4];
  float local_f0 [2];
  undefined8 local_e8;
  float local_e0;
  float fStack_dc;
  float local_d8;
  float fStack_d4;
  float local_d0 [2];
  undefined8 local_c8;
  undefined1 auStack_c0 [16];
  undefined8 local_b0;
  undefined8 local_a8 [2];
  undefined8 local_98;
  undefined4 uStack_94;
  float local_90 [36];
  
  FUN_82efc8fc();
  iVar7 = FUN_82efd1b4();
  if ((DAT_835327ec & 1) == 0) {
    DAT_835327ec = DAT_835327ec | 1;
    DAT_835327d8 = DAT_8333abd0;
    DAT_835327dc = DAT_8333abd4;
    DAT_835327e0 = DAT_8333abd8;
    DAT_835327e4 = DAT_8333abe4;
    DAT_835327e8 = DAT_8333abe8;
  }
  iVar8 = *(int *)(iVar7 + 0x7518);
  auVar34 = vectorSplatImmediateSignedWord128(0);
  iVar1 = *(int *)(iVar7 + 0x751c);
  auVar28 = vectorUnpackD3D128(auVar34,4);
  uVar9 = *(undefined8 *)(iVar8 + 0x50);
  local_118 = *(undefined8 *)(iVar8 + 0x58);
  auVar34 = vectorReciprocalEstimateFloatingPoint(in_vs43);
  uVar13 = *(undefined8 *)(iVar1 + 0x50);
  local_c8 = *(undefined8 *)(iVar1 + 0x58);
  altv207_13(auVar34,in_vs39);
  altv207_13(auVar34,in_vs37);
  auVar21 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar34,in_vs41);
  puVar14 = (undefined8 *)(iVar7 + 0x50);
  piVar11 = (int *)(iVar7 + 0x7518);
  auVar21 = vectorMultiplyAddFloatingPoint(auVar34,auVar21,auVar34);
  pfVar3 = (float *)((int)local_120 + (int)in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000103e0 + in_register_000103d0;
  pfVar3[1] = in_register_000103e4 + in_register_000103d4;
  pfVar3[2] = in_register_000103e8 + in_register_000103d8;
  pfVar3[3] = in_vr62 + in_vr61;
  altv207_13(auVar21,in_vs36);
  auVar23 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar21,in_vs41);
  auVar22 = vectorCompareEqualToFloatingPoint(auVar21,auVar21);
  auVar21 = vectorMultiplyAddFloatingPoint(auVar21,auVar23,auVar21);
  auVar24 = vectorConditionalSelect(auVar34,auVar21,auVar22);
  pfVar3 = (float *)((uint)(auStack_c0 + (int)in_r0) & 0xfffffff0);
  *pfVar3 = in_register_000103b0 * in_register_000100d0;
  pfVar3[1] = in_register_000103b4 * in_register_000100d4;
  pfVar3[2] = in_register_000103b8 * in_register_000100d8;
  pfVar3[3] = in_vr59 * in_vr13;
  local_b0 = *(undefined8 *)(iVar8 + 0x50);
  local_a8[0] = *(undefined8 *)(iVar8 + 0x58);
  local_a8[1] = *(undefined8 *)(iVar1 + 0x50);
  local_98 = *(undefined8 *)(iVar1 + 0x58);
  dVar16 = (double)func_0x8279e090(auStack_c0,puVar14);
  bVar5 = false;
  if ((*(int *)(iVar7 + 0x76a8) == 2) || (*(int *)(iVar7 + 0x76a8) == 5)) {
    in_vs43 = altv207_13(auVar21,in_vs43);
    auVar23 = altv207_13(auVar21,auVar34);
    pfVar3 = (float *)((int)local_120 + (int)in_r0 & 0xfffffff0);
    *pfVar3 = in_register_000102b0 - in_register_000102a0;
    pfVar3[1] = in_register_000102b4 - in_register_000102a4;
    pfVar3[2] = in_register_000102b8 - in_register_000102a8;
    pfVar3[3] = in_vr43 - in_vr42;
    local_118._4_4_ = (float)uStack_94;
    altv207_13(auVar21,auVar22);
    puVar4 = (undefined4 *)((int)local_120 + (int)in_r0 & 0xfffffff0);
    *puVar4 = in_register_00010280;
    puVar4[1] = in_register_00010284;
    puVar4[2] = in_register_00010288;
    puVar4[3] = in_vr40;
    local_120[0] = (float)((ulonglong)uVar9 >> 0x20);
    dVar16 = (double)FUN_82efda48((double)local_120[0],(double)local_118._0_4_);
    dVar17 = (double)func_0x827a47f8((double)((float)dVar16 + 1.5707964));
    dVar16 = dVar17;
    dVar18 = (double)FUN_82efdc58();
    dVar18 = (double)(float)dVar18;
    dVar16 = (double)FUN_82efdb78(dVar16);
    dVar19 = 150.0;
    local_e8._0_4_ = (float)(dVar18 * 150.0);
    dVar18 = 1.0;
    dVar20 = 0.0;
    local_f0[1] = 0.0;
    local_e8._4_4_ = 0x3f800000;
    local_f0[0] = (float)dVar16 * 150.0;
    auVar34 = altv207_13(auVar21,in_vs35);
    altv207_13(auVar21,auVar23);
    pfVar3 = (float *)((int)local_120 + (int)in_r0 & 0xfffffff0);
    *pfVar3 = in_register_00010260 + in_register_00010270;
    pfVar3[1] = in_register_00010264 + in_register_00010274;
    pfVar3[2] = in_register_00010268 + in_register_00010278;
    pfVar3[3] = in_vr38 + in_vr39;
    local_118._4_4_ = 1.0;
    altv207_13(auVar21,auVar34);
    puVar4 = (undefined4 *)((int)local_f0 + (int)in_r0 & 0xfffffff0);
    *puVar4 = in_register_00010240;
    puVar4[1] = in_register_00010244;
    puVar4[2] = in_register_00010248;
    puVar4[3] = in_vr36;
    uVar9 = func_0x827a47f8((double)(float)(dVar17 + 3.1415927410125732),auStack_c0);
    dVar16 = (double)FUN_82efdc58();
    dVar17 = (double)(float)dVar16;
    dVar16 = (double)FUN_82efdb78(uVar9);
    local_d8 = (float)(dVar17 * dVar19);
    fStack_dc = (float)dVar20;
    fStack_d4 = (float)dVar18;
    altv207_13(auVar21,in_vs37);
    local_e0 = (float)((double)(float)dVar16 * dVar19);
    altv207_13(auVar21,in_vs43);
    pfVar3 = (float *)((int)local_120 + (int)in_r0 & 0xfffffff0);
    *pfVar3 = in_register_00010220 + in_register_00010230;
    pfVar3[1] = in_register_00010224 + in_register_00010234;
    pfVar3[2] = in_register_00010228 + in_register_00010238;
    pfVar3[3] = in_vr34 + in_vr35;
    local_118 = CONCAT44(local_118._0_4_,(float)dVar18);
    auVar21 = altv207_13(auVar21,in_vs41);
    puVar4 = (undefined4 *)((int)&local_e0 + (int)in_r0 & 0xfffffff0);
    *puVar4 = in_register_00010200;
    puVar4[1] = in_register_00010204;
    puVar4[2] = in_register_00010208;
    puVar4[3] = in_vr32;
    dVar16 = (double)func_0x8279e0f0(puVar14,local_f0,auStack_c0);
    dVar17 = (double)func_0x8279e0f0(puVar14,&local_e0);
    uVar12 = (uint)(dVar17 < dVar16);
    local_108 = (&local_e8)[uVar12 * 2];
    local_110 = CONCAT44((int)((ulonglong)*(undefined8 *)(local_f0 + uVar12 * 4) >> 0x20),
                         (float)dVar20);
    func_0x82cbde20(iVar7,&local_110,1);
    *(undefined8 *)(iVar7 + 0x7580) = local_110;
    *(undefined8 *)(iVar7 + 0x7588) = local_108;
    dVar16 = (double)func_0x8279e090(local_f0 + uVar12 * 4,puVar14);
  }
  else {
    dVar17 = (double)func_0x8279e0b8(puVar14,&local_b0);
    dVar18 = (double)func_0x8279e0b8(puVar14,local_a8 + 1);
    uVar9 = *puVar14;
    uVar10 = *(ulonglong *)(iVar7 + 0x58);
    auVar25 = vectorSplatImmediateSignedWord128(1);
    altv207_13(auVar21,in_vs38);
    local_108 = local_a8[(uint)(dVar18 < dVar17) * 2];
    vectorConvertFromSignedFixedPoint128(auVar25,1);
    altv207_13(auVar21,auVar34);
    altv207_13(auVar21,in_vs35);
    iVar8 = (int)in_r0;
    pfVar3 = (float *)((int)local_120 + iVar8 & 0xfffffff0);
    *pfVar3 = in_register_00010380 - in_register_000103e0;
    pfVar3[1] = in_register_00010384 - in_register_000103e4;
    pfVar3[2] = in_register_00010388 - in_register_000103e8;
    pfVar3[3] = in_vr56 - in_vr62;
    altv207_13(auVar21,in_vs39);
    fVar26 = auVar28._0_4_;
    fVar29 = auVar28._4_4_;
    fVar31 = auVar28._8_4_;
    fVar33 = fVar26 * fVar26 + fVar29 * fVar29 + fVar31 * fVar31;
    dVar20 = 0.0;
    pfVar3 = (float *)(iVar8 + (int)local_120 & 0xfffffff0);
    *pfVar3 = in_register_00010360 - in_register_000103e0;
    pfVar3[1] = in_register_00010364 - in_register_000103e4;
    pfVar3[2] = in_register_00010368 - in_register_000103e8;
    pfVar3[3] = in_vr54 - in_vr62;
    altv207_13(auVar21,in_vs36);
    fVar35 = in_register_000103e0 * in_register_000103e0 +
             in_register_000103e4 * in_register_000103e4 +
             in_register_000103e8 * in_register_000103e8;
    auVar34 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar34,auVar21);
    vectorMultiplyAddFloatingPoint(auVar24,auVar34,auVar24);
    auVar24 = vectorNegativeMultiplySubtractFloatingPoint(in_vs41,in_vs43,auVar21);
    vectorMultiplyAddFloatingPoint(auVar23,auVar24,auVar23);
    vectorConditionalSelect(auVar21,auVar22,in_vs37);
    pfVar3 = (float *)(iVar8 + (int)local_120 & 0xfffffff0);
    *pfVar3 = 1.0 / SQRT(fVar35);
    pfVar3[1] = 1.0 / SQRT(fVar35);
    pfVar3[2] = 1.0 / SQRT(fVar35);
    pfVar3[3] = 1.0 / SQRT(fVar35);
    altv207_13(auVar21,auVar24);
    *(undefined1 (*) [16])(iVar8 + (int)local_120 & 0xfffffff0) = auVar28;
    local_120[0] = (float)((ulonglong)uVar9 >> 0x20);
    vectorConditionalSelect(auVar21,in_vs39,in_vs36);
    pfVar3 = (float *)(iVar8 + (int)local_120 & 0xfffffff0);
    *pfVar3 = 1.0 / SQRT(fVar33);
    pfVar3[1] = 1.0 / SQRT(fVar33);
    pfVar3[2] = 1.0 / SQRT(fVar33);
    pfVar3[3] = 1.0 / SQRT(fVar33);
    local_118 = uVar10 & 0xffffffff00000000;
    altv207_13(auVar21,auVar22);
    fVar33 = fVar26 * in_register_00010320 + fVar29 * in_register_00010324 +
             fVar31 * in_register_00010328;
    pfVar3 = (float *)((int)local_d0 + iVar8 & 0xfffffff0);
    *pfVar3 = fVar33;
    pfVar3[1] = fVar33;
    pfVar3[2] = fVar33;
    pfVar3[3] = fVar33;
    dVar17 = (double)FUN_82efda48((double)local_120[0],(double)(float)(uVar10 >> 0x20),local_120,
                                  local_120,local_120,local_120,local_120,local_120,local_120,
                                  local_120);
    uVar9 = func_0x827a47f8((double)((float)dVar17 + 1.5707964));
    dVar17 = (double)FUN_82efdc58();
    dVar19 = (double)(float)dVar17;
    dVar18 = (double)FUN_82efdb78(uVar9);
    local_d0[0] = (float)((ulonglong)uVar13 >> 0x20);
    dVar17 = (double)local_d0[0];
    local_108 = CONCAT44((float)(dVar19 * 100.0),0x3f800000);
    local_110 = CONCAT44((float)dVar18 * 100.0,(float)dVar20);
    if (dVar17 < dVar20) {
      dVar17 = -dVar17;
    }
    local_100[0] = (float)dVar17;
    local_100[1] = (float)dVar17;
    local_100[2] = (float)dVar17;
    local_100[3] = 1.0;
    altv207_13(auVar21,in_vs43);
    altv207_13(auVar21,auVar24);
    auVar22._8_8_ = auVar28._8_8_;
    auVar22._4_4_ = in_register_00010304 * in_register_000102f4;
    auVar22._0_4_ = in_register_00010300 * in_register_000102f0;
    auVar28._0_8_ = auVar22._0_8_;
    auVar28._8_4_ = in_register_00010308 * in_register_000102f8;
    auVar28._12_4_ = in_vr48 * in_vr47;
    altv207_13(auVar21,in_vs41);
    iVar8 = (int)in_r0;
    *(undefined1 (*) [16])(iVar8 + (int)&local_110 & 0xfffffff0) = auVar28;
    pfVar3 = (float *)(iVar8 + (int)local_120 & 0xfffffff0);
    *pfVar3 = in_register_00010300 * in_register_000102f0 + in_register_000102e0;
    pfVar3[1] = in_register_00010304 * in_register_000102f4 + in_register_000102e4;
    pfVar3[2] = in_register_00010308 * in_register_000102f8 + in_register_000102e8;
    pfVar3[3] = in_vr48 * in_vr47 + in_vr46;
    local_118 = CONCAT44(local_118._0_4_,0x3f800000);
    altv207_13(auVar21,auVar34);
    puVar4 = (undefined4 *)((int)&local_110 + iVar8 & 0xfffffff0);
    *puVar4 = in_register_000102c0;
    puVar4[1] = in_register_000102c4;
    puVar4[2] = in_register_000102c8;
    puVar4[3] = in_vr44;
    func_0x82cbe4d8(iVar7,local_110,local_108,local_120,local_120,&local_110,auStack_c0,local_100);
  }
  if (dVar16 <= (double)*(float *)(&DAT_835327d4 + *(int *)(iVar7 + 0x76a8) * 4)) {
LAB_82cbf574:
    bVar5 = true;
  }
  else if (*(int *)(iVar7 + 0x76a8) == 3) {
    local_118 = *(undefined8 *)(iVar7 + 0x58);
    local_100[0] = 9.80909e-45;
    uVar12 = 0;
    local_100[1] = 2.8026e-45;
    dVar16 = (double)local_118._4_4_;
    pfVar3 = (float *)((int)local_120 + (int)in_r0 & 0xfffffff0);
    fVar33 = *pfVar3;
    fVar35 = pfVar3[1];
    fVar26 = pfVar3[2];
    fVar29 = pfVar3[3];
    do {
      piVar2 = (int *)*piVar11;
      if (piVar2 != (int *)0x0) {
        uVar15 = 0;
        do {
          iVar8 = (**(code **)(*piVar2 + 8))
                            (piVar2,piVar2[*(int *)((int)local_100 + uVar15) + 0x164]);
          local_118 = *(undefined8 *)(iVar8 + 0x38);
          fVar31 = *(float *)((int)&local_110 + uVar15);
          altv207_13(auVar21,in_vs37);
          fVar27 = auVar28._0_4_;
          fVar30 = auVar28._4_4_;
          fVar32 = auVar28._8_4_;
          pfVar3 = (float *)((int)local_d0 + (int)in_r0 & 0xfffffff0);
          *pfVar3 = fVar33 - fVar27;
          pfVar3[1] = fVar35 - fVar30;
          pfVar3[2] = fVar26 - fVar32;
          pfVar3[3] = fVar29 - auVar28._12_4_;
          local_c8 = CONCAT44(local_c8._0_4_,(float)dVar16);
          altv207_13(auVar21,in_vs43);
          fVar27 = fVar27 * fVar27 + fVar30 * fVar30 + fVar32 * fVar32;
          pfVar3 = (float *)((int)local_90 + (int)in_r0 & 0xfffffff0);
          *pfVar3 = fVar27;
          pfVar3[1] = fVar27;
          pfVar3[2] = fVar27;
          pfVar3[3] = fVar27;
          if (local_90[0] < fVar31) goto LAB_82cbf574;
          uVar15 = uVar15 + 4;
        } while (uVar15 < 8);
      }
      uVar12 = uVar12 + 1;
      piVar11 = piVar11 + 1;
    } while (uVar12 < 2);
  }
  dVar16 = -(double)(DAT_833c80f0 * DAT_8333a044 - *(float *)(iVar7 + 0x7710));
  *(float *)(iVar7 + 0x7710) = (float)dVar16;
  if ((dVar20 < dVar16) || (bVar6 = true, *(int *)(iVar7 + 0x76a8) != 2)) {
    bVar6 = false;
  }
  if (*(int *)(iVar7 + 0x76a8) != 4) {
    if ((!bVar5) && (!bVar6)) {
      dVar16 = (double)func_0x82cb7a50(iVar7);
      *(undefined4 *)(iVar7 + 0x7524) = *(undefined4 *)(iVar7 + 0x7520);
      *(float *)(iVar7 + 0x7520) = (float)dVar16;
      goto LAB_82cbf614;
    }
    *(undefined4 *)(iVar7 + 0x74dc) = 10;
    *(undefined4 *)(iVar7 + 0x76b4) = 1;
    *(undefined4 *)(iVar7 + 0x76d8) = 0;
  }
  *(undefined4 *)(iVar7 + 0x7524) = *(undefined4 *)(iVar7 + 0x7520);
  *(undefined4 *)(iVar7 + 0x7520) = 0xc2c80000;
LAB_82cbf614:
  FUN_82efd200(0);
  return;
}

