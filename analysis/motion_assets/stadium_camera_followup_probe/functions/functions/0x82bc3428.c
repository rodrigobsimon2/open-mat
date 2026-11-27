// rea decompile_all
// name: FUN_82bc3428
// address: 0x82bc3428
// body: available
// range: 0x82bc3428-0x82bc3cdf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ec69310e6fa54f0c629d939c01c86740299604b78cb81859b63ddde4379abd2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stadium_camera_followup_probe/seeds.tsv (sha256 753140768fe53c22a967a85b49f947dcbe682fad66fa2a87d325e0698b9c44cb: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82bc3428(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  float *pfVar6;
  int in_r0;
  int iVar8;
  ulonglong uVar7;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 *puVar11;
  float *pfVar12;
  undefined8 *puVar13;
  longlong lVar14;
  double dVar15;
  double extraout_f1;
  double dVar16;
  double dVar17;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs39 [16];
  undefined1 auVar18 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs60 [16];
  undefined1 auVar19 [16];
  undefined1 auVar20 [16];
  undefined1 in_vs63 [16];
  float in_register_00010200;
  float in_register_00010204;
  float in_register_00010208;
  float in_vr32;
  undefined4 in_register_00010210;
  undefined4 in_register_00010214;
  undefined4 in_register_00010218;
  undefined4 in_vr33;
  undefined4 in_register_00010220;
  undefined4 in_register_00010224;
  undefined4 in_register_00010228;
  undefined4 in_vr34;
  undefined4 in_register_00010230;
  undefined4 in_register_00010234;
  undefined4 in_register_00010238;
  undefined4 in_vr35;
  undefined4 uVar21;
  undefined4 uVar22;
  undefined4 uVar23;
  undefined4 uVar24;
  undefined4 uVar25;
  undefined4 uVar26;
  undefined4 uVar27;
  undefined4 uVar28;
  undefined4 uVar29;
  undefined4 uVar30;
  undefined4 uVar31;
  undefined4 uVar32;
  undefined4 in_register_00010270;
  undefined4 in_register_00010274;
  undefined4 in_register_00010278;
  undefined4 in_vr39;
  float fVar33;
  float fVar34;
  float fVar35;
  float fVar36;
  float fVar37;
  float fVar38;
  float fVar39;
  float fVar40;
  float fVar41;
  float fVar42;
  float fVar43;
  float fVar44;
  float fVar45;
  float fVar46;
  float fVar47;
  float fVar48;
  float fVar49;
  float fVar51;
  float fVar52;
  undefined1 auVar50 [16];
  float fVar53;
  float fVar54;
  float fVar55;
  float fVar56;
  float fVar57;
  float fVar58;
  float fVar59;
  float fVar60;
  float fVar61;
  float fVar62;
  float fVar63;
  float fVar64;
  float fVar65;
  undefined1 auVar66 [16];
  undefined1 auStack_200 [8];
  undefined8 uStack_1f8;
  undefined8 uStack_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  ulonglong uStack_1d0;
  undefined4 uStack_1c4;
  undefined1 auStack_1c0 [16];
  undefined1 auStack_1b0 [16];
  undefined1 auStack_1a0 [16];
  undefined1 auStack_190 [8];
  undefined8 uStack_188;
  undefined1 auStack_170 [16];
  undefined1 auStack_160 [16];
  undefined1 auStack_150 [16];
  undefined1 auStack_140 [8];
  undefined8 uStack_138;
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [16];
  undefined1 auStack_110 [16];
  undefined1 auStack_100 [16];
  undefined1 auStack_f0 [240];
  
  FUN_82efc900();
  iVar8 = FUN_82efd694();
  dVar17 = 0.0;
  dVar16 = extraout_f1;
  if (*(int *)(iVar8 + 0x364) != 0) {
    dVar16 = dVar17;
  }
  *(float *)(iVar8 + 0x36c) = (float)(dVar16 + (double)*(float *)(iVar8 + 0x36c));
  if ((*(int *)(iVar8 + 600) == 1) || (*(int *)(iVar8 + 600) == 2)) {
    if (*(int **)(iVar8 + 0x250) != (int *)0x0) {
      (**(code **)(**(int **)(iVar8 + 0x250) + 0x28))(dVar16);
    }
    if (*(int **)(iVar8 + 0x254) != (int *)0x0) {
      (**(code **)(**(int **)(iVar8 + 0x254) + 0x28))(dVar16);
    }
  }
  iVar1 = *(int *)(iVar8 + 0x250);
  dVar16 = 1.0;
  if (iVar1 == 0) goto LAB_82bc3bec;
  if (*(uint *)(iVar1 + 0x50) == 0) {
    puVar13 = (undefined8 *)0x0;
  }
  else {
    puVar13 = (undefined8 *)
              (-(uint)(*(int *)(iVar1 + 0x78) != 0) - (*(int *)(iVar1 + 0x78) >> 0x1f) &
              *(uint *)(iVar1 + 0x50));
  }
  auVar50 = vectorSplatImmediateSignedWord128(0);
  auVar66 = vectorUnpackD3D128(auVar50,4);
  fVar33 = auVar66._12_4_;
  fVar36 = auVar66._8_4_;
  pfVar12 = (float *)((uint)(auStack_170 + in_r0) & 0xfffffff0);
  *pfVar12 = fVar33;
  pfVar12[1] = fVar33;
  pfVar12[2] = fVar33;
  pfVar12[3] = fVar33;
  pfVar12 = (float *)((uint)(auStack_160 + in_r0) & 0xfffffff0);
  *pfVar12 = fVar33;
  pfVar12[1] = fVar33;
  pfVar12[2] = fVar33;
  pfVar12[3] = fVar36;
  pfVar12 = (float *)((uint)(auStack_150 + in_r0) & 0xfffffff0);
  *pfVar12 = fVar33;
  pfVar12[1] = fVar33;
  pfVar12[2] = fVar33;
  pfVar12[3] = fVar36;
  pfVar12 = (float *)((uint)(auStack_140 + in_r0) & 0xfffffff0);
  *pfVar12 = fVar33;
  pfVar12[1] = fVar33;
  pfVar12[2] = fVar33;
  pfVar12[3] = fVar36;
  fVar34 = fVar33;
  fVar35 = fVar33;
  fVar37 = fVar33;
  fVar38 = fVar33;
  fVar39 = fVar33;
  fVar40 = fVar36;
  fVar41 = fVar33;
  fVar42 = fVar33;
  fVar43 = fVar33;
  fVar44 = fVar36;
  fVar45 = fVar33;
  fVar46 = fVar33;
  fVar47 = fVar33;
  fVar48 = fVar33;
  func_0x8279e318(0x400921fb60000000,auStack_170);
  if (puVar13 == (undefined8 *)0x0) {
    uStack_1f8 = CONCAT44((float)dVar17,(float)dVar16);
  }
  else {
    uStack_1f8 = puVar13[3];
  }
  auVar20 = altv207_13(in_vs32,in_vs43);
  auVar19 = altv207_13(in_vs32,in_vs42);
  in_vs60 = altv207_13(in_vs32,in_vs41);
  altv207_13(in_vs32,in_vs40);
  altv207_13(in_vs32,in_vs39);
  fVar49 = auVar50._0_4_;
  fVar51 = auVar50._4_4_;
  fVar52 = auVar50._8_4_;
  fVar53 = auVar50._12_4_;
  fVar33 = fVar49 * fVar45 + fVar51 * fVar37 + fVar52 * fVar41 + fVar53 * fVar33;
  fVar34 = fVar49 * fVar46 + fVar51 * fVar38 + fVar52 * fVar42 + fVar53 * fVar34;
  fVar35 = fVar49 * fVar47 + fVar51 * fVar39 + fVar52 * fVar43 + fVar53 * fVar35;
  fVar36 = fVar49 * fVar48 + fVar51 * fVar40 + fVar52 * fVar44 + fVar53 * fVar36;
  pfVar12 = (float *)((uint)(auStack_200 + in_r0) & 0xfffffff0);
  *pfVar12 = fVar33;
  pfVar12[1] = fVar34;
  pfVar12[2] = fVar35;
  pfVar12[3] = fVar36;
  fVar37 = fVar33;
  fVar38 = fVar35;
  fVar39 = fVar33;
  fVar40 = fVar35;
  fVar41 = fVar36;
  fVar42 = fVar36;
  fVar43 = fVar36;
  fVar44 = fVar36;
  if (puVar13 == (undefined8 *)0x0) {
    uVar21 = auVar66._12_4_;
    uVar22 = auVar66._8_4_;
    puVar5 = (undefined4 *)((uint)(auStack_1c0 + in_r0) & 0xfffffff0);
    *puVar5 = uVar21;
    puVar5[1] = uVar21;
    puVar5[2] = uVar21;
    puVar5[3] = uVar21;
    puVar5 = (undefined4 *)((uint)(auStack_1b0 + in_r0) & 0xfffffff0);
    *puVar5 = uVar21;
    puVar5[1] = uVar21;
    puVar5[2] = uVar21;
    puVar5[3] = uVar22;
    puVar5 = (undefined4 *)((uint)(auStack_1a0 + in_r0) & 0xfffffff0);
    *puVar5 = uVar21;
    puVar5[1] = uVar21;
    puVar5[2] = uVar21;
    puVar5[3] = uVar22;
    puVar5 = (undefined4 *)((uint)(auStack_190 + in_r0) & 0xfffffff0);
    *puVar5 = uVar21;
    puVar5[1] = uVar21;
    puVar5[2] = uVar21;
    puVar5[3] = uVar22;
  }
  else {
    uVar2 = *(uint *)(iVar8 + 0x310);
    if (uVar2 == 0xffffffff) {
      uVar2 = *(uint *)(iVar8 + 0x314);
      if (uVar2 == 0xffffffff) {
        func_0x827a3bb8(puVar13,auStack_1c0);
        goto LAB_82bc378c;
      }
      uVar10 = *puVar13;
      uVar9 = puVar13[1];
      uStack_1f0._4_4_ = (float)uVar10;
      uStack_1f0._0_4_ = (float)((ulonglong)uVar10 >> 0x20);
      if (uVar2 == 0) {
        uStack_1f0 = CONCAT44(uStack_1f0._0_4_,-uStack_1f0._4_4_);
LAB_82bc3730:
        uStack_1e8._0_4_ = (float)((ulonglong)uVar9 >> 0x20);
        uStack_1e8 = CONCAT44(-uStack_1e8._0_4_,(int)uVar9);
        uVar10 = uStack_1f0;
      }
      else {
        if (uVar2 == 1) {
          uStack_1f0 = CONCAT44(-uStack_1f0._0_4_,uStack_1f0._4_4_);
          goto LAB_82bc3730;
        }
        uStack_1e8 = uVar9;
        if (uVar2 < 3) {
          uStack_1f0 = CONCAT44(-uStack_1f0._0_4_,-uStack_1f0._4_4_);
          func_0x827a3bb8(&uStack_1f0,auStack_1c0);
          goto LAB_82bc378c;
        }
      }
      uStack_1f0 = uVar10;
      func_0x827a3bb8(&uStack_1f0,auStack_1c0);
    }
    else {
      uVar10 = *puVar13;
      uVar9 = puVar13[1];
      uStack_1e0._4_4_ = (float)uVar10;
      uStack_1e0._0_4_ = (float)((ulonglong)uVar10 >> 0x20);
      if (uVar2 == 0) {
        uStack_1e0 = CONCAT44(uStack_1e0._0_4_,-uStack_1e0._4_4_);
LAB_82bc3690:
        uStack_1d8._0_4_ = (float)((ulonglong)uVar9 >> 0x20);
        uStack_1d8 = CONCAT44(-uStack_1d8._0_4_,(int)uVar9);
        uVar10 = uStack_1e0;
      }
      else {
        if (uVar2 == 1) {
          uStack_1e0 = CONCAT44(-uStack_1e0._0_4_,uStack_1e0._4_4_);
          goto LAB_82bc3690;
        }
        uStack_1d8 = uVar9;
        if (uVar2 < 3) {
          uStack_1e0 = CONCAT44(-uStack_1e0._0_4_,-uStack_1e0._4_4_);
          func_0x827a3bb8(&uStack_1e0,auStack_1c0);
          goto LAB_82bc378c;
        }
      }
      uStack_1e0 = uVar10;
      func_0x827a3bb8(&uStack_1e0,auStack_1c0);
    }
  }
LAB_82bc378c:
  auVar18 = altv207_13(in_vs43,in_vs60);
  pfVar12 = (float *)(in_r0 + iVar8 + 800 & 0xfffffff0);
  fVar62 = *pfVar12;
  fVar63 = pfVar12[1];
  fVar64 = pfVar12[2];
  fVar65 = pfVar12[3];
  pfVar12 = (float *)(iVar8 + 0x330U & 0xfffffff0);
  fVar58 = *pfVar12;
  fVar59 = pfVar12[1];
  fVar60 = pfVar12[2];
  fVar61 = pfVar12[3];
  pfVar12 = (float *)(iVar8 + 0x340U & 0xfffffff0);
  fVar49 = *pfVar12;
  fVar51 = pfVar12[1];
  fVar52 = pfVar12[2];
  fVar53 = pfVar12[3];
  pfVar12 = (float *)((uint)(&UNK_820da580 + in_r0) & 0xfffffff0);
  fVar45 = *pfVar12;
  fVar46 = pfVar12[1];
  fVar47 = pfVar12[2];
  fVar48 = pfVar12[3];
  puVar5 = (undefined4 *)((uint)(auStack_100 + in_r0) & 0xfffffff0);
  *puVar5 = in_register_00010270;
  puVar5[1] = in_register_00010274;
  puVar5[2] = in_register_00010278;
  puVar5[3] = in_vr39;
  pfVar12 = (float *)((uint)(auStack_130 + in_r0) & 0xfffffff0);
  *pfVar12 = fVar62;
  pfVar12[1] = fVar63;
  pfVar12[2] = fVar64;
  pfVar12[3] = fVar65;
  pfVar12 = (float *)((uint)(auStack_100 + in_r0) & 0xfffffff0);
  *pfVar12 = fVar45;
  pfVar12[1] = fVar46;
  pfVar12[2] = fVar47;
  pfVar12[3] = fVar48;
  pfVar12 = (float *)((uint)(auStack_120 + in_r0) & 0xfffffff0);
  *pfVar12 = fVar58;
  pfVar12[1] = fVar59;
  pfVar12[2] = fVar60;
  pfVar12[3] = fVar61;
  pfVar12 = (float *)((uint)(auStack_110 + in_r0) & 0xfffffff0);
  *pfVar12 = fVar49;
  pfVar12[1] = fVar51;
  pfVar12[2] = fVar52;
  pfVar12[3] = fVar53;
  func_0x82221ea8(auStack_1c0,auStack_170,auStack_1c0);
  func_0x82221ea8(auStack_1c0,auStack_130,auStack_1c0);
  in_register_00010230 = auVar66._12_4_;
  in_vr35 = auVar66._8_4_;
  puVar5 = (undefined4 *)((uint)(auStack_170 + in_r0) & 0xfffffff0);
  *puVar5 = in_register_00010230;
  puVar5[1] = in_register_00010230;
  puVar5[2] = in_register_00010230;
  puVar5[3] = in_register_00010230;
  puVar5 = (undefined4 *)((uint)(auStack_160 + in_r0) & 0xfffffff0);
  *puVar5 = in_register_00010230;
  puVar5[1] = in_register_00010230;
  puVar5[2] = in_register_00010230;
  puVar5[3] = in_vr35;
  puVar5 = (undefined4 *)((uint)(auStack_150 + in_r0) & 0xfffffff0);
  *puVar5 = in_register_00010230;
  puVar5[1] = in_register_00010230;
  puVar5[2] = in_register_00010230;
  puVar5[3] = in_vr35;
  uStack_188 = uStack_1f8;
  puVar5 = (undefined4 *)((uint)(auStack_140 + in_r0) & 0xfffffff0);
  *puVar5 = in_register_00010230;
  puVar5[1] = in_register_00010230;
  puVar5[2] = in_register_00010230;
  puVar5[3] = in_vr35;
  in_register_00010234 = in_register_00010230;
  in_register_00010238 = in_register_00010230;
  uVar21 = in_register_00010230;
  uVar22 = in_register_00010230;
  uVar23 = in_register_00010230;
  uVar24 = in_vr35;
  uVar25 = in_register_00010230;
  uVar26 = in_register_00010230;
  uVar27 = in_register_00010230;
  uVar28 = in_vr35;
  uVar29 = in_register_00010230;
  uVar30 = in_register_00010230;
  uVar31 = in_register_00010230;
  uVar32 = in_register_00010230;
  func_0x8279e318(0xbff921fb60000000,auStack_170);
  func_0x82221ea8(auStack_1c0,auStack_1c0,auStack_170);
  uVar2 = *(uint *)(iVar8 + 0x314);
  if ((((uVar2 != 0xffffffff) && (uVar2 != 0)) && (uVar2 != 1)) && (uVar2 < 3)) {
    uStack_188 = CONCAT44(-uStack_188._0_4_,uStack_188._4_4_);
  }
  puVar13 = (undefined8 *)(iVar8 + 0x268);
  altv207_13(in_vs43,in_vs60);
  puVar11 = &uStack_138;
  puVar5 = (undefined4 *)((uint)(auStack_100 + in_r0) & 0xfffffff0);
  *puVar5 = in_register_00010220;
  puVar5[1] = in_register_00010224;
  puVar5[2] = in_register_00010228;
  puVar5[3] = in_vr34;
  lVar14 = 6;
  do {
    puVar13 = puVar13 + 1;
    puVar11 = puVar11 + 1;
    *puVar11 = *puVar13;
    lVar14 = lVar14 + -1;
  } while (lVar14 != 0);
  altv207_13(in_vs32,auVar20);
  pfVar12 = (float *)((uint)(auStack_100 + in_r0) & 0xfffffff0);
  fVar54 = *pfVar12;
  fVar55 = pfVar12[1];
  fVar56 = pfVar12[2];
  fVar57 = pfVar12[3];
  puVar5 = (undefined4 *)((uint)(auStack_100 + in_r0) & 0xfffffff0);
  *puVar5 = in_register_00010210;
  puVar5[1] = in_register_00010214;
  puVar5[2] = in_register_00010218;
  puVar5[3] = in_vr33;
  func_0x82221ea8(auStack_1c0,auStack_130,auStack_1c0);
  uVar2 = *(uint *)(iVar8 + 0x310);
  in_vs32 = altv207_13(in_vs32,in_vs41);
  in_register_00010200 = in_register_00010200 + fVar54;
  in_register_00010204 = in_register_00010204 + fVar55;
  in_register_00010208 = in_register_00010208 + fVar56;
  in_vr32 = in_vr32 + fVar57;
  auVar50._4_4_ = in_register_00010204;
  auVar50._0_4_ = in_register_00010200;
  auVar20._0_8_ = auVar50._0_8_;
  auVar20._8_4_ = in_register_00010208;
  auVar20._12_4_ = in_vr32;
  *(undefined1 (*) [16])((int)&uStack_1d0 + in_r0 & 0xfffffff0) = auVar20;
  uStack_1c4 = uStack_188._4_4_;
  in_vs63 = altv207_13(in_vs32,auVar18);
  *(undefined1 (*) [16])((uint)(auStack_190 + in_r0) & 0xfffffff0) = auVar20;
  if (uVar2 != 0xffffffff) {
    if ((uVar2 != 0) && (uVar2 != 1)) {
      if (2 < uVar2) goto LAB_82bc3984;
      uStack_188 = CONCAT44(-uStack_188._0_4_,uStack_188._4_4_);
    }
    in_vs63 = altv207_13(in_vs32,in_vs43);
  }
LAB_82bc3984:
  iVar1 = *(int *)(iVar8 + 0x2b0);
  fVar54 = *(float *)(iVar8 + 0x358);
  pfVar12 = (float *)((uint)(auStack_190 + in_r0) & 0xfffffff0);
  *pfVar12 = in_register_00010200 * fVar62 + in_register_00010204 * fVar58 +
             in_register_00010208 * fVar49 + in_vr32 * fVar45;
  pfVar12[1] = in_register_00010200 * fVar63 + in_register_00010204 * fVar59 +
               in_register_00010208 * fVar51 + in_vr32 * fVar46;
  pfVar12[2] = in_register_00010200 * fVar64 + in_register_00010204 * fVar60 +
               in_register_00010208 * fVar52 + in_vr32 * fVar47;
  pfVar12[3] = in_register_00010200 * fVar65 + in_register_00010204 * fVar61 +
               in_register_00010208 * fVar53 + in_vr32 * fVar48;
  uStack_188 = CONCAT44(fVar54 + uStack_188._0_4_,uStack_188._4_4_);
  if (iVar1 != 0) {
    pfVar12 = (float *)(iVar8 + 0x2d0);
    dVar16 = 1.7453293139624293e-06;
    if ((double)*(float *)(iVar8 + 0x2d0) == dVar17) {
      uVar7 = func_0x827a87d0();
      uStack_1d0 = (uVar7 - (((uVar7 & 0xffffffff) / 10) * 10 & 0xfffffffe)) - 5 & 0xffffffff;
      *pfVar12 = (float)((double)uStack_1d0 * dVar16);
    }
    uVar10 = auVar66._8_8_;
    if ((double)*(float *)(iVar8 + 0x2d4) == dVar17) {
      uVar7 = func_0x827a87d0();
      uVar10 = auVar66._8_8_;
      uStack_1d0 = (uVar7 - (((uVar7 & 0xffffffff) / 10) * 10 & 0xfffffffe)) - 5 & 0xffffffff;
      *(float *)(iVar8 + 0x2d4) = (float)((double)uStack_1d0 * dVar16);
    }
    altv207_13(in_vs32,auVar19);
    uStack_1c4 = *(undefined4 *)(iVar8 + 0x2cc);
    altv207_13(in_vs32,in_vs36);
    pfVar6 = (float *)((int)&uStack_1d0 + in_r0 & 0xfffffff0);
    *pfVar6 = fVar37 + fVar41;
    pfVar6[1] = fVar38 + fVar42;
    pfVar6[2] = fVar39 + fVar43;
    pfVar6[3] = fVar40 + fVar44;
    altv207_13(in_vs32,in_vs42);
    pfVar6 = (float *)(in_r0 + iVar8 + 0x2c0 & 0xfffffff0);
    *pfVar6 = fVar33;
    pfVar6[1] = fVar34;
    pfVar6[2] = fVar35;
    pfVar6[3] = fVar36;
    dVar15 = (double)*(float *)(iVar8 + 0x2c0);
    if ((dVar15 < -0.0003490658709779382) || (0.0003490658709779382 < dVar15)) {
      *pfVar12 = -*pfVar12;
    }
    if ((-1.7453293139624293e-06 < dVar15) && (dVar15 < dVar16)) {
      *pfVar12 = (float)dVar17;
      *(float *)(iVar8 + 0x2c0) = (float)dVar17;
    }
    dVar15 = (double)*(float *)(iVar8 + 0x2c4);
    if ((dVar15 < -0.0003490658709779382) || (0.0003490658709779382 < dVar15)) {
      *(float *)(iVar8 + 0x2d4) = -*(float *)(iVar8 + 0x2d4);
    }
    if ((-1.7453293139624293e-06 < dVar15) && (dVar15 < dVar16)) {
      *(float *)(iVar8 + 0x2d4) = (float)dVar17;
      *(float *)(iVar8 + 0x2c4) = (float)dVar17;
    }
    uVar3 = (undefined4)uVar10;
    uVar4 = (undefined4)((ulonglong)uVar10 >> 0x20);
    puVar5 = (undefined4 *)((uint)(auStack_170 + in_r0) & 0xfffffff0);
    *puVar5 = uVar3;
    puVar5[1] = uVar3;
    puVar5[2] = uVar3;
    puVar5[3] = uVar3;
    puVar5 = (undefined4 *)((uint)(auStack_160 + in_r0) & 0xfffffff0);
    *puVar5 = uVar3;
    puVar5[1] = uVar3;
    puVar5[2] = uVar3;
    puVar5[3] = uVar4;
    puVar5 = (undefined4 *)((uint)(auStack_150 + in_r0) & 0xfffffff0);
    *puVar5 = uVar3;
    puVar5[1] = uVar3;
    puVar5[2] = uVar3;
    puVar5[3] = uVar4;
    puVar5 = (undefined4 *)((uint)(auStack_140 + in_r0) & 0xfffffff0);
    *puVar5 = uVar3;
    puVar5[1] = uVar3;
    puVar5[2] = uVar3;
    puVar5[3] = uVar4;
    func_0x8279ec00(auStack_170);
    func_0x82221ea8(auStack_1c0,auStack_1c0,auStack_170);
  }
  altv207_13(in_vs32,in_vs41);
  puVar5 = (undefined4 *)(iVar8 + 0x40U & 0xfffffff0);
  *puVar5 = uVar25;
  puVar5[1] = uVar26;
  puVar5[2] = uVar27;
  puVar5[3] = uVar28;
  in_vs39 = altv207_13(in_vs32,in_vs43);
  altv207_13(in_vs32,in_vs42);
  altv207_13(in_vs32,in_vs40);
  puVar5 = (undefined4 *)(iVar8 + 0x50U & 0xfffffff0);
  *puVar5 = in_register_00010270;
  puVar5[1] = in_register_00010274;
  puVar5[2] = in_register_00010278;
  puVar5[3] = in_vr39;
  puVar5 = (undefined4 *)(in_r0 + iVar8 + 0x20 & 0xfffffff0);
  *puVar5 = uVar29;
  puVar5[1] = uVar30;
  puVar5[2] = uVar31;
  puVar5[3] = uVar32;
  puVar5 = (undefined4 *)(iVar8 + 0x30U & 0xfffffff0);
  *puVar5 = uVar21;
  puVar5[1] = uVar22;
  puVar5[2] = uVar23;
  puVar5[3] = uVar24;
  if (*(int *)(iVar8 + 0x2e0) != 0) {
    FUN_82bc2f70(iVar8);
  }
LAB_82bc3bec:
  iVar1 = *(int *)(iVar8 + 0x254);
  if (iVar1 == 0) {
    *(undefined4 *)(iVar8 + 0x260) = 0x3f490fdb;
  }
  else if ((*(int *)(iVar1 + 0x50) == 0) || (*(int *)(iVar1 + 0x78) < 1)) {
    *(float *)(iVar8 + 0x260) = (float)dVar17;
    func_0x82745378(dVar17,iVar8);
  }
  else {
    uVar10 = *(undefined8 *)(*(int *)(iVar1 + 0x50) + 0x18);
    uStack_1f8._0_4_ = (undefined4)((ulonglong)uVar10 >> 0x20);
    *(undefined4 *)(iVar8 + 0x260) = uStack_1f8._0_4_;
    uStack_1f8 = uVar10;
    func_0x82745378(iVar8);
  }
  if ((*(int *)(iVar8 + 600) == 2) && (*(int *)(iVar8 + 0x360) != 0)) {
    altv207_13(in_vs43,in_vs60);
    altv207_13(in_vs63,in_vs42);
    puVar5 = (undefined4 *)((int)&uStack_1d0 + in_r0 & 0xfffffff0);
    *puVar5 = in_register_00010220;
    puVar5[1] = in_register_00010224;
    puVar5[2] = in_register_00010228;
    puVar5[3] = in_vr34;
    puVar5 = (undefined4 *)((uint)(auStack_200 + in_r0) & 0xfffffff0);
    *puVar5 = in_register_00010230;
    puVar5[1] = in_register_00010234;
    puVar5[2] = in_register_00010238;
    puVar5[3] = in_vr35;
    FUN_82bc3298(iVar8,&uStack_1d0,auStack_200,auStack_f0);
    altv207_13(in_vs63,in_vs60);
    auVar50 = vectorSplatImmediateSignedWord128(1);
    vectorSplatImmediateSignedWord128(0);
    altv207_13(in_vs32,in_vs39);
    vectorConvertFromSignedFixedPoint128(auVar50,1);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

