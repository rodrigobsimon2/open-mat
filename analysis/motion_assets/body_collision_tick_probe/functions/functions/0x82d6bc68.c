// rea decompile_all
// name: FUN_82d6bc68
// address: 0x82d6bc68
// body: available
// range: 0x82d6bc68-0x82d6de27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82d6bc68(undefined8 param_1,ulonglong param_2)

{
  float fVar1;
  short sVar2;
  undefined2 uVar3;
  int *piVar4;
  undefined4 uVar5;
  float fVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined1 auVar11 [16];
  undefined1 auVar12 [16];
  undefined8 uVar13;
  undefined1 auVar14 [16];
  undefined1 auVar15 [16];
  int *piVar16;
  undefined4 *puVar17;
  undefined8 uVar18;
  undefined8 in_r0;
  ulonglong uVar19;
  undefined1 *puVar21;
  longlong lVar20;
  int iVar22;
  int iVar23;
  undefined8 *puVar24;
  int iVar25;
  int iVar26;
  bool bVar27;
  uint uVar29;
  undefined8 uVar28;
  ulonglong uVar30;
  float *pfVar31;
  int iVar32;
  uint *puVar33;
  float *pfVar34;
  double dVar35;
  double dVar36;
  double dVar37;
  double dVar38;
  double dVar39;
  double dVar40;
  double dVar41;
  double dVar42;
  double dVar43;
  double dVar44;
  double dVar45;
  double dVar46;
  double dVar47;
  double dVar48;
  double dVar49;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs60 [16];
  undefined4 in_register_00010200;
  undefined4 in_register_00010204;
  undefined4 in_register_00010208;
  undefined4 in_vr32;
  float in_register_00010210;
  float in_register_00010220;
  float in_register_00010224;
  float in_register_00010228;
  float in_vr34;
  float in_register_00010230;
  float in_register_00010234;
  float in_register_00010238;
  float in_vr35;
  float in_register_00010240;
  float in_register_00010244;
  float in_register_00010248;
  float in_vr36;
  float in_register_00010250;
  float in_register_00010254;
  float in_register_00010258;
  float in_vr37;
  undefined1 auVar50 [16];
  float in_register_00010270;
  float in_register_00010274;
  float in_register_00010278;
  float in_vr39;
  undefined1 in_vr40 [16];
  undefined1 auVar51 [16];
  undefined1 in_vr41 [16];
  float in_register_000102a0;
  float in_register_000102a4;
  float in_register_000102a8;
  float in_vr42;
  undefined1 in_vr46 [16];
  undefined1 auVar53 [16];
  float in_register_00010300;
  float in_register_00010304;
  float in_register_00010308;
  float in_vr48;
  float in_register_00010320;
  float in_register_00010324;
  float in_register_00010328;
  float in_vr50;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  undefined1 in_vr52 [16];
  undefined1 auVar55 [16];
  undefined1 in_vr53 [16];
  undefined1 auVar56 [16];
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  undefined1 in_vr57 [16];
  undefined1 auVar57 [16];
  undefined1 in_vr58 [16];
  undefined1 auVar58 [16];
  undefined1 in_vr59 [16];
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined1 auVar60 [16];
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined8 local_480;
  undefined8 local_478;
  float local_470;
  float fStack_46c;
  undefined8 local_468;
  float local_460;
  float fStack_45c;
  undefined8 local_458;
  ulonglong local_450;
  ulonglong local_448;
  float local_440;
  undefined4 local_430;
  undefined4 uStack_42c;
  undefined8 local_428;
  ulonglong local_418;
  float local_410;
  undefined8 local_400;
  undefined8 local_3f8;
  undefined8 local_3f0;
  float local_3e8;
  undefined4 uStack_3e4;
  undefined8 local_3e0;
  undefined8 local_3d8;
  undefined1 local_3d0 [8];
  ulonglong local_3c8;
  float local_3c0 [6];
  undefined8 local_3a8;
  undefined8 local_3a0;
  undefined8 local_390;
  longlong local_388;
  undefined1 auStack_360 [16];
  undefined1 auStack_350 [16];
  undefined1 auStack_340 [16];
  int local_330;
  int local_32c;
  int local_328;
  undefined4 local_320;
  undefined4 local_31c;
  undefined4 local_318;
  undefined4 local_310;
  float local_30c;
  float local_300;
  undefined4 local_2fc;
  undefined4 local_2f8;
  float local_2f0;
  float local_2e0;
  undefined4 local_2dc;
  undefined4 local_2d8;
  float local_2d0;
  undefined4 local_2cc;
  undefined4 local_2c8;
  float local_2c0;
  undefined4 local_2bc;
  undefined4 local_2b8;
  float local_2b0;
  float local_2ac;
  float local_2a8;
  float local_2a4;
  float local_2a0 [2];
  ulonglong local_298;
  undefined1 auStack_250 [16];
  undefined1 auStack_240 [16];
  undefined1 auStack_230 [16];
  undefined4 local_220;
  undefined4 local_21c;
  undefined4 local_218;
  undefined1 auStack_210 [16];
  undefined1 auStack_200 [16];
  undefined1 auStack_1f0 [16];
  undefined4 local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined1 auStack_1d0 [16];
  undefined1 auStack_1c0 [16];
  undefined1 auStack_1b0 [16];
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined1 auStack_190 [16];
  undefined1 auStack_180 [16];
  undefined1 auStack_170 [16];
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined1 auStack_150 [16];
  undefined1 auStack_140 [16];
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [288];
  undefined1 auVar52 [16];
  undefined1 auVar54 [16];
  undefined1 auVar59 [16];
  
  uVar18 = local_3f0;
  uVar19 = ZEXT48(&stack0x00000000);
  FUN_82efc8e8();
  puVar21 = (undefined1 *)FUN_82efd180();
  piVar16 = (int *)param_2;
  iVar23 = piVar16[0x1a0];
  *puVar21 = 0;
  *(undefined4 *)(puVar21 + 4) = 0;
  *(undefined4 *)(puVar21 + 8) = 0xffffffff;
  if ((((iVar23 == 7) || (iVar23 == 8)) || (iVar23 == 10)) || (iVar23 == 9)) goto LAB_82d6de0c;
  uVar30 = *(ulonglong *)(piVar16 + 0x14);
  local_3d8 = *(undefined8 *)(piVar16 + 0x16);
  dVar49 = 0.0;
  local_3f0._0_4_ = 0.0;
  local_3f0._4_4_ = 0.0;
  local_3e8 = 0.0;
  uStack_3e4 = 0;
  func_0x82c99560(uVar19 - 0x3e0);
  func_0x82c99560(param_2 + 0xf0);
  lVar20 = 0;
  if ((int *)piVar16[0x1c8b] != (int *)0x0) {
    lVar20 = (**(code **)(*(int *)piVar16[0x1c8b] + 4))();
  }
  fVar1 = (float)piVar16[0x1b10];
  bVar27 = false;
  dVar42 = 1.0;
  local_440 = 1.0;
  dVar46 = dVar42;
  if (1.0 < fVar1) {
    dVar46 = (double)(1.0 / fVar1);
  }
  fVar1 = -(DAT_833c80f0 * DAT_8333a044 - fVar1);
  piVar16[0x1b10] = (int)fVar1;
  if (fVar1 < 1.0) {
    piVar16[0x1b10] = (int)(float)dVar49;
  }
  if (((piVar16[0x19a3] == 3) && (piVar16[0x1b0f] == -1)) &&
     ((piVar16[0xf72] == 0 && ((piVar16[0xed8] != 0 || (piVar16[0xecc] != 0)))))) {
    lVar20 = FUN_82d6a148(param_2);
  }
  dVar43 = 3.1415927410125732;
  local_2f0 = 3.1415927;
  if (((piVar16[0xfc1] == 0) || ((piVar16[0xfc4] & 0x10000000U) == 0)) ||
     (iVar23 = piVar16[0xfce], iVar23 == piVar16[0x199])) {
    iVar23 = piVar16[0x19a3];
    if ((iVar23 != 1) || (piVar16[0x1b0f] != -1)) {
      iVar26 = (int)in_r0;
      if ((iVar23 == 6) && ((piVar16[0x1b0f] == -1 && (piVar16[4000] == 0)))) {
        in_vr59 = vectorSplatImmediateSignedWord128(0);
        local_480 = *(undefined8 *)(piVar16 + 0x38);
        local_478 = *(longlong *)(piVar16 + 0x3a);
        uVar28 = *(undefined8 *)(piVar16 + 0x19a8);
        in_vr58 = vectorUnpackD3D128(in_vr59,4);
        local_428 = *(longlong *)(piVar16 + 0x19aa);
        in_register_00010370 = in_vr58._8_4_;
        auVar57._8_8_ = in_vr57._8_8_;
        auVar57._4_4_ = in_register_00010370;
        auVar57._0_4_ = in_register_00010370;
        in_register_00010378 = in_vr58._12_4_;
        in_vr57._0_8_ = auVar57._0_8_;
        in_vr57._8_4_ = in_register_00010378;
        in_vr57._12_4_ = in_register_00010378;
        *(undefined1 (*) [16])((uint)(auStack_1d0 + iVar26) & 0xfffffff0) = in_vr57;
        pfVar34 = (float *)((uint)(auStack_1c0 + iVar26) & 0xfffffff0);
        *pfVar34 = in_register_00010370;
        pfVar34[1] = in_register_00010370;
        pfVar34[2] = in_register_00010378;
        pfVar34[3] = in_register_00010370;
        pfVar34 = (float *)((uint)(auStack_1b0 + iVar26) & 0xfffffff0);
        *pfVar34 = in_register_00010370;
        pfVar34[1] = in_register_00010370;
        pfVar34[2] = in_register_00010378;
        pfVar34[3] = in_register_00010370;
        pfVar34 = (float *)((int)&local_1a0 + iVar26 & 0xfffffff0);
        *pfVar34 = in_register_00010370;
        pfVar34[1] = in_register_00010370;
        pfVar34[2] = in_register_00010378;
        pfVar34[3] = in_register_00010370;
        in_register_00010374 = in_register_00010370;
        in_vr55 = in_register_00010370;
        func_0x8279e7c8(0x400921fb60000000,uVar19 - 0x1d0,uVar19 - 0x1d0);
        func_0x8279e778((double)(float)piVar16[0x19b0],uVar19 - 0x1d0,uVar19 - 0x1d0);
        local_430 = (undefined4)((ulonglong)uVar28 >> 0x20);
        uStack_42c = (undefined4)uVar28;
        local_1a0 = local_430;
        local_19c = uStack_42c;
        local_198 = local_428._0_4_;
        func_0x8279e918(uVar19 - 0x290,uVar19 - 0x1d0);
        func_0x82286450(uVar19 - 0x290,uVar19 - 0x430,uVar19 - 0x3e0);
        lVar20 = func_0x82286450(uVar19 - 0x1d0,uVar19 - 0x480,uVar19 - 0x480);
        *(undefined8 *)(piVar16 + 0x1b14) = local_480;
        *(longlong *)(piVar16 + 0x1b16) = local_478;
      }
      else {
        if (iVar23 == 2) goto LAB_82d6c504;
        if (((iVar23 == 3) && (piVar16[0x1b0f] == -1)) && (piVar16[0xecc] != 0)) {
          dVar46 = (double)(float)(dVar42 / (double)(float)piVar16[0xeca]);
          *(undefined8 *)(piVar16 + 0x1b14) = *(undefined8 *)(piVar16 + 0xed0);
          *(undefined8 *)(piVar16 + 0x1b16) = *(undefined8 *)(piVar16 + 0xed2);
        }
        else {
          if ((iVar23 == 7) && (piVar16[4000] == 0)) {
            uVar28 = *(undefined8 *)(piVar16 + 0x38);
            local_428 = *(longlong *)(piVar16 + 0x3a);
            iVar23 = piVar16[0x19b1];
            if (iVar23 == 0) {
              local_480 = *(undefined8 *)(piVar16 + 0x19a8);
              local_478 = *(longlong *)(piVar16 + 0x19aa);
            }
            else {
              local_478 = *(longlong *)(iVar23 + 0xf8);
              local_480 = *(undefined8 *)(iVar23 + 0xf0);
              *(longlong *)(piVar16 + 0x19aa) = local_478;
              *(undefined8 *)(piVar16 + 0x19a8) = local_480;
            }
            in_vr53 = vectorSplatImmediateSignedWord128(0);
            in_vr52 = vectorUnpackD3D128(in_vr53,4);
            in_register_00010300 = in_vr52._0_4_;
            in_register_00010304 = in_vr52._4_4_;
            in_register_00010308 = in_vr52._12_4_;
            in_vr48 = in_vr52._8_4_;
            uVar13 = in_vr52._0_8_;
            auVar15._0_8_ = uVar13;
            auVar15._8_4_ = in_register_00010308;
            auVar15._12_4_ = in_register_00010308;
            *(undefined1 (*) [16])((uint)(auStack_210 + iVar26) & 0xfffffff0) = auVar15;
            auVar14._0_8_ = uVar13;
            auVar14._8_4_ = in_register_00010308;
            auVar14._12_4_ = in_vr48;
            *(undefined1 (*) [16])((uint)(auStack_200 + iVar26) & 0xfffffff0) = auVar14;
            auVar50._0_8_ = uVar13;
            auVar50._8_4_ = in_register_00010308;
            auVar50._12_4_ = in_vr48;
            *(undefined1 (*) [16])((uint)(auStack_1f0 + iVar26) & 0xfffffff0) = auVar50;
            auVar60._0_8_ = uVar13;
            auVar60._8_4_ = in_register_00010308;
            auVar60._12_4_ = in_vr48;
            *(undefined1 (*) [16])((int)&local_1e0 + iVar26 & 0xfffffff0) = auVar60;
            in_register_00010320 = in_register_00010300;
            in_register_00010324 = in_register_00010304;
            in_register_00010328 = in_register_00010308;
            in_vr50 = in_vr48;
            in_register_00010330 = in_register_00010300;
            in_register_00010334 = in_register_00010304;
            in_register_00010338 = in_register_00010308;
            in_vr51 = in_register_00010308;
            func_0x8279e7c8(0x400921fb60000000,uVar19 - 0x210,uVar19 - 0x210);
            func_0x8279e778((double)(float)piVar16[0xf6f],uVar19 - 0x210,uVar19 - 0x210);
            local_1e0 = local_480._0_4_;
            local_1dc = local_480._4_4_;
            local_1d8 = local_478._0_4_;
            func_0x8279e918(uVar19 - 0x290,uVar19 - 0x210);
            func_0x82286450(uVar19 - 0x290,uVar19 - 0x400,uVar19 - 0x3e0);
            func_0x82286450(uVar19 - 0x210,uVar19 - 0x430,uVar19 - 0x430);
            bVar27 = true;
            *(undefined8 *)(piVar16 + 0x1b14) = uVar28;
            *(longlong *)(piVar16 + 0x1b16) = local_428;
            lVar20 = local_428;
            if (piVar16[0x19a4] == piVar16[0x19a3]) {
              dVar46 = dVar42;
            }
            goto LAB_82d6c504;
          }
          if (((iVar23 == 5) || (iVar23 == 4)) && (piVar16[0x1b0f] == -1)) {
            local_480 = *(undefined8 *)(piVar16 + 0x38);
            local_478 = *(longlong *)(piVar16 + 0x3a);
            lVar20 = uVar19 - 0x3b0;
            uVar28 = *(undefined8 *)(piVar16 + 0x19a8);
            local_428 = *(longlong *)(piVar16 + 0x19aa);
            iVar23 = piVar16[0x19d4];
            *(undefined8 *)lVar20 = local_3e0;
            local_3a8 = local_3d8;
            if (((iVar23 != -1) && (-1 < iVar23)) && (iVar23 < 10)) {
              uVar29 = *(uint *)((iVar23 + 0x5f) * 4 + DAT_83574a08);
              if ((ulonglong)uVar29 != 0) {
                local_3a8 = *(undefined8 *)(uVar29 + 0x58);
                lVar20 = (ulonglong)uVar29 + 0x50;
              }
            }
            auVar60 = vectorSplatImmediateSignedWord128(0);
            in_vr46 = vectorUnpackD3D128(auVar60,4);
            in_register_000102a0 = in_vr46._8_4_;
            in_register_000102a4 = in_vr46._12_4_;
            uVar13 = in_vr46._8_8_;
            auVar12._0_8_ = uVar13;
            auVar12._8_4_ = in_register_000102a0;
            auVar12._12_4_ = in_register_000102a4;
            *(undefined1 (*) [16])((uint)(auStack_190 + iVar26) & 0xfffffff0) = auVar12;
            auVar11._0_8_ = uVar13;
            auVar11._8_4_ = in_register_000102a0;
            auVar11._12_4_ = in_register_000102a0;
            *(undefined1 (*) [16])((uint)(auStack_180 + iVar26) & 0xfffffff0) = auVar11;
            auVar10._0_8_ = uVar13;
            auVar10._8_4_ = in_register_000102a0;
            auVar10._12_4_ = in_register_000102a0;
            *(undefined1 (*) [16])((uint)(auStack_170 + iVar26) & 0xfffffff0) = auVar10;
            auVar9._0_8_ = uVar13;
            auVar9._8_4_ = in_register_000102a0;
            auVar9._12_4_ = in_register_000102a0;
            *(undefined1 (*) [16])((int)&local_160 + iVar26 & 0xfffffff0) = auVar9;
            in_register_000102a8 = in_register_000102a0;
            in_vr42 = in_register_000102a0;
            func_0x8279e7c8(0x400921fb60000000,uVar19 - 400,uVar19 - 400,uVar28,local_478,lVar20);
            func_0x8279e778((double)(float)piVar16[0x19b0],uVar19 - 400,uVar19 - 400);
            local_430 = (undefined4)((ulonglong)uVar28 >> 0x20);
            uStack_42c = (undefined4)uVar28;
            local_160 = local_430;
            local_15c = uStack_42c;
            local_158 = local_428._0_4_;
            func_0x8279e918(uVar19 - 0x290,uVar19 - 400);
            func_0x82286450(uVar19 - 0x290,uVar19 - 0x400,uVar19 - 0x3b0);
            lVar20 = func_0x82286450(uVar19 - 400,uVar19 - 0x480,uVar19 - 0x480);
            *(undefined8 *)(piVar16 + 0x1b14) = local_480;
            *(longlong *)(piVar16 + 0x1b16) = local_478;
          }
          else {
            iVar23 = piVar16[0x1b0f];
            if (((iVar23 < 0) || (9 < iVar23)) ||
               (iVar23 = *(int *)((iVar23 + 0x5f) * 4 + DAT_83574a08), iVar23 == 0))
            goto LAB_82d6c504;
            in_vr41 = vectorSplatImmediateSignedWord128(0);
            uVar28 = *(undefined8 *)(iVar23 + 0x50);
            local_478 = *(undefined8 *)(iVar23 + 0x58);
            in_vr40 = vectorUnpackD3D128(in_vr41,4);
            in_register_00010240 = in_vr40._0_4_;
            in_register_00010244 = in_vr40._8_4_;
            in_vr39 = in_vr40._12_4_;
            pfVar34 = (float *)((uint)(auStack_250 + iVar26) & 0xfffffff0);
            *pfVar34 = in_register_00010240;
            pfVar34[1] = in_register_00010244;
            pfVar34[2] = in_register_00010244;
            pfVar34[3] = in_vr39;
            pfVar34 = (float *)((uint)(auStack_240 + iVar26) & 0xfffffff0);
            *pfVar34 = in_register_00010240;
            pfVar34[1] = in_register_00010244;
            pfVar34[2] = in_register_00010244;
            pfVar34[3] = in_register_00010244;
            pfVar34 = (float *)((uint)(auStack_230 + iVar26) & 0xfffffff0);
            *pfVar34 = in_register_00010240;
            pfVar34[1] = in_register_00010244;
            pfVar34[2] = in_register_00010244;
            pfVar34[3] = in_register_00010244;
            pfVar34 = (float *)((int)&local_220 + iVar26 & 0xfffffff0);
            *pfVar34 = in_register_00010240;
            pfVar34[1] = in_register_00010244;
            pfVar34[2] = in_register_00010244;
            pfVar34[3] = in_register_00010244;
            in_register_00010248 = in_register_00010244;
            in_vr36 = in_register_00010244;
            in_register_00010250 = in_register_00010240;
            in_register_00010254 = in_register_00010244;
            in_register_00010258 = in_register_00010244;
            in_vr37 = in_register_00010244;
            in_register_00010270 = in_register_00010240;
            in_register_00010274 = in_register_00010244;
            in_register_00010278 = in_register_00010244;
            func_0x8279e7c8(0x400921fb60000000,uVar19 - 0x250,uVar19 - 0x250);
            if (*(int *)(iVar23 + 0x3dc8) == 0) {
              fVar1 = *(float *)(iVar23 + 0x3dbc);
            }
            else {
              fVar1 = *(float *)(*(int *)(iVar23 + 0x3dc8) + 0x3dbc);
            }
            func_0x8279e778((double)fVar1,uVar19 - 0x250,uVar19 - 0x250);
            local_480._0_4_ = (float)((ulonglong)uVar28 >> 0x20);
            local_480._4_4_ = (float)uVar28;
            piVar4 = (int *)piVar16[0x2ec];
            local_220 = local_480._0_4_;
            local_21c = local_480._4_4_;
            local_218 = local_478._0_4_;
            uVar3 = *(undefined2 *)(piVar16[0x165] * 2 + piVar4[0x50]);
            iVar26 = (**(code **)(*piVar4 + 8))(piVar4,uVar3);
            local_478 = *(undefined8 *)(iVar26 + 0x38);
            iVar23 = (**(code **)(**(int **)(iVar23 + 0xbb0) + 8))(*(int **)(iVar23 + 0xbb0),uVar3);
            local_480 = *(undefined8 *)(iVar23 + 0x30);
            local_3f8 = *(longlong *)(iVar23 + 0x38);
            altv207_13(in_vs32,in_vs37);
            altv207_13(in_vs32,in_vs43);
            in_register_00010210 = in_register_00010230 - in_register_00010220;
            pfVar34 = (float *)((int)&local_430 + (int)in_r0 & 0xfffffff0);
            *pfVar34 = in_register_00010210;
            pfVar34[1] = in_register_00010234 - in_register_00010224;
            pfVar34[2] = in_register_00010238 - in_register_00010228;
            pfVar34[3] = in_vr35 - in_vr34;
            local_428 = CONCAT44(local_428._0_4_,local_478._4_4_);
            in_vs32 = altv207_13(in_vs32,in_vs40);
            puVar17 = (undefined4 *)((int)in_r0 + (int)(uVar19 - 0x400) & 0xfffffff0);
            *puVar17 = in_register_00010200;
            puVar17[1] = in_register_00010204;
            puVar17[2] = in_register_00010208;
            puVar17[3] = in_vr32;
            local_478 = local_3f8;
            lVar20 = func_0x82286450(uVar19 - 0x250,param_2 + 0x6c50,uVar19 - 0x480,uVar19 - 0x400,
                                     local_3f8,uVar19 - 0x430);
            local_400 = local_480;
          }
        }
      }
      bVar27 = true;
    }
  }
  else if (((-1 < iVar23) && (iVar23 < 10)) &&
          (iVar23 = *(int *)((iVar23 + 0x5f) * 4 + DAT_83574a08), iVar23 != 0)) {
    local_2a8 = -(float)piVar16[0xfcd];
    local_2ac = (float)dVar49;
    local_2b0 = (float)dVar49;
    local_2a4 = (float)dVar42;
    if (*(int *)(iVar23 + 0x3dc8) == 0) {
      fVar1 = *(float *)(iVar23 + 0x3dbc);
    }
    else {
      fVar1 = *(float *)(*(int *)(iVar23 + 0x3dc8) + 0x3dbc);
    }
    func_0x8279e238(-(double)fVar1,uVar19 - 0x2b0);
    local_480 = *(undefined8 *)(iVar23 + 0x50);
    local_478 = *(longlong *)(iVar23 + 0x58);
    iVar23 = piVar16[0x1085];
    altv207_13(in_vs32,in_vs40);
    altv207_13(in_vs32,in_vs37);
    bVar27 = true;
    pfVar34 = (float *)((int)&local_430 + (int)in_r0 & 0xfffffff0);
    *pfVar34 = in_register_000103f0 + in_register_000103e0;
    pfVar34[1] = in_register_000103f4 + in_register_000103e4;
    pfVar34[2] = in_register_000103f8 + in_register_000103e8;
    pfVar34[3] = in_vr63 + in_vr62;
    local_428 = CONCAT44(local_428._0_4_,local_478._4_4_);
    in_vs60 = altv207_13(in_vs32,in_vs35);
    puVar17 = (undefined4 *)((int)&local_480 + (int)in_r0 & 0xfffffff0);
    *puVar17 = in_register_000103c0;
    puVar17[1] = in_register_000103c4;
    puVar17[2] = in_register_000103c8;
    puVar17[3] = in_vr60;
    *(longlong *)(piVar16 + 0x1b16) = local_478;
    *(undefined8 *)(piVar16 + 0x1b14) = local_480;
    lVar20 = uVar19 - 0x430;
    dVar46 = dVar42;
    if (iVar23 != 0) {
      piVar16[0x1084] = 1;
    }
  }
LAB_82d6c504:
  local_3e0._0_4_ = (float)(uVar30 >> 0x20);
  if (bVar27) {
    lVar20 = func_0x82b975c8(param_2);
    dVar40 = (double)local_3e0._0_4_;
    piVar16[0xf84] = (int)(float)dVar49;
    piVar16[0xf86] = (int)(float)dVar49;
    local_3f0._0_4_ = (float)((double)(float)((double)(float)piVar16[0x1b14] - dVar40) * dVar46);
    local_3e8 = (float)((double)((float)piVar16[0x1b16] - local_3d8._0_4_) * dVar46);
    local_3e0 = uVar30;
    if (((piVar16[0xf9c] == 0) ||
        ((((piVar16[0x1b0f] == -1 && (iVar23 = piVar16[0x19a3], iVar23 != 1)) && (iVar23 != 2)) &&
         (iVar23 != 5)))) ||
       ((((iVar23 = piVar16[0xbb9], -1 < iVar23 && (iVar23 < 10)) &&
         (iVar23 = *(int *)((iVar23 + 0x5f) * 4 + DAT_83574a08), iVar23 != 0)) &&
        ((piVar16[0x1b0e] != 0 && (*(int *)(iVar23 + 0x3e70) == 0)))))) {
      piVar16[0xf85] = (int)(float)dVar49;
    }
    else {
      local_3f0._4_4_ = (float)dVar49;
    }
  }
  else {
    pfVar34 = (float *)(param_2 + 0xf0);
    fVar1 = (float)piVar16[0x3e];
    *pfVar34 = (float)piVar16[0xf84] + *pfVar34;
    piVar16[0x3e] = (int)(fVar1 + (float)piVar16[0xf86]);
    dVar40 = (double)((float)piVar16[0xf84] + local_3e0._0_4_);
    local_3e0 = uVar30 & 0xffffffff;
    local_3d8 = CONCAT44(local_3d8._0_4_ + (float)piVar16[0xf86],local_3d8._4_4_);
  }
  if (((piVar16[0x19a3] == 3) && (piVar16[0xf72] == 0)) && (piVar16[0xed8] != 0)) {
    dVar46 = (double)((float)piVar16[0xeda] + (float)piVar16[0xed9]);
    if ((piVar16[0x1b0e] != 0) && (lVar20 = func_0x82b9a478(param_2,0), (int)lVar20 != 0)) {
      dVar46 = (double)(float)(dVar46 + dVar43);
    }
    dVar43 = (double)(float)(dVar42 / (double)(float)piVar16[0xeca]);
    dVar46 = (double)func_0x827a47f8((double)(float)(dVar46 - (double)(float)piVar16[0xf6f]),lVar20)
    ;
    piVar16[0xf6f] = (int)(float)(dVar46 * dVar43 + (double)(float)piVar16[0xf6f]);
  }
  else {
    if (piVar16[0xf72] == 0) {
      dVar43 = (double)(float)piVar16[0xf71];
      dVar46 = dVar49;
      if (dVar43 != dVar49) {
        dVar45 = 0.1745329350233078;
        if ((0.1745329350233078 < dVar43) ||
           (dVar46 = dVar43, dVar45 = -0.1745329350233078, dVar43 < -0.1745329350233078)) {
          dVar46 = dVar45;
        }
        piVar16[0xf71] = (int)(float)(dVar43 - dVar46);
      }
      dVar46 = (double)func_0x827a47f8((double)(float)((double)(float)piVar16[0xf6f] + dVar46),
                                       lVar20);
    }
    else {
      dVar43 = (double)func_0x827a47f8((double)(*(float *)(piVar16[0xf72] + 0x3dbc) -
                                               (float)piVar16[0xf6f]),lVar20);
      dVar46 = (double)func_0x827a47f8((double)(float)(dVar43 * dVar46 +
                                                      (double)(float)piVar16[0xf6f]));
      piVar16[0xf71] = (int)(float)dVar49;
    }
    piVar16[0xf6f] = (int)(float)dVar46;
  }
  func_0x82d67f38(param_2);
  fVar1 = (float)dVar49;
  local_3c8 = (ulonglong)(uint)fVar1 << 0x20;
  altv207_13(in_vs32,in_vs41);
  local_30c = 0.0001;
  local_310 = 0x40000000;
  iVar23 = (int)in_r0;
  pfVar34 = (float *)((int)&local_450 + iVar23 & 0xfffffff0);
  *pfVar34 = in_register_000103f0;
  pfVar34[1] = in_register_000103f4;
  pfVar34[2] = in_register_000103f8;
  pfVar34[3] = in_vr63;
  if (((piVar16[0x1b0e] == 0) && (0 < piVar16[0xf5c])) &&
     ((piVar16[0xf59] = (int)(float)dVar49, 0.0001 < ABS((float)piVar16[0xf58]) ||
      (0.0001 < ABS((float)piVar16[0xf5a]))))) {
    altv207_13(in_vs32,in_vs43);
    auVar60 = vectorSplatImmediateSignedWord128(1);
    fVar6 = in_register_000103e0 * in_register_000103e0 +
            in_register_000103e4 * in_register_000103e4 +
            in_register_000103e8 * in_register_000103e8;
    in_vr59 = vectorSplatImmediateSignedWord128(0);
    auVar60 = vectorConvertFromSignedFixedPoint128(auVar60,1);
    in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
    in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
    in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
    pfVar34 = (float *)((int)&local_480 + iVar23 & 0xfffffff0);
    *pfVar34 = fVar6 * auVar60._0_4_;
    pfVar34[1] = fVar6 * auVar60._4_4_;
    pfVar34[2] = fVar6 * auVar60._8_4_;
    pfVar34[3] = fVar6 * auVar60._12_4_;
    local_478 = CONCAT44(local_478._0_4_,(float)dVar49);
    altv207_13(in_vs32,in_vs42);
    *(undefined1 (*) [16])((uint)(local_3d0 + iVar23) & 0xfffffff0) = in_vr58;
    fVar1 = fVar1 * 2.0;
  }
  dVar46 = (double)fVar1;
  dVar43 = 0.5;
  if (DAT_8333aa08 == 0) {
    piVar16[0xe2c] = (int)(float)dVar49;
  }
  else {
    dVar45 = -1.0;
    if (((piVar16[0xf39] == 0) && (piVar16[0xf4d] == -1)) &&
       (piVar4 = (int *)piVar16[0x1bb9], piVar4 != (int *)0x0)) {
      dVar44 = (double)(float)piVar4[0xc];
      dVar35 = (double)(**(code **)(*piVar4 + 0x30))(piVar4,0x21);
      if (((dVar49 <= dVar35) && (dVar35 <= dVar44)) &&
         ((dVar36 = (double)(**(code **)(*piVar4 + 0x30))(piVar4,0xf4), dVar49 <= dVar36 &&
          (dVar35 < dVar36)))) {
        local_3c0[0] = (float)dVar42;
        iVar23 = -0x3c0;
        local_410 = (float)(dVar44 - dVar35) / (float)(dVar36 - dVar35);
        if ((double)local_410 <= dVar42) {
          iVar23 = -0x410;
        }
        local_480 = CONCAT44((float)dVar43,(float)dVar49);
        local_478 = (ulonglong)(uint)(float)dVar49 << 0x20;
        dVar45 = (double)func_0x8223a088(dVar42,(double)*(float *)(&stack0x00000000 + iVar23));
        if (dVar49 <= dVar45) {
          piVar16[0xe2c] = (int)(float)dVar45;
          goto LAB_82d6ca14;
        }
      }
    }
    pfVar34 = (float *)(piVar16 + 0xe2c);
    if (dVar49 < (double)(float)piVar16[0xe2c]) {
      if ((piVar16[0xf39] == 0) && ((piVar16[0xf4d] == -2 || (piVar16[0xf4d] == -3)))) {
        piVar4 = (int *)piVar16[0x1bb9];
        dVar35 = dVar45;
        if (piVar4 != (int *)0x0) {
          dVar36 = (double)(float)piVar4[0xc];
          dVar35 = dVar49;
          dVar44 = (double)(**(code **)(*piVar4 + 0x30))(piVar4,0x20);
          dVar49 = dVar35;
          if (dVar36 < dVar44) {
            local_3c0[0] = (float)dVar35;
            iVar23 = -0x3c0;
            local_410 = (float)(dVar45 - (double)(float)(dVar45 / (double)(float)(dVar44 - dVar36)))
            ;
            if (dVar35 <= (double)local_410) {
              iVar23 = -0x410;
            }
            local_480 = CONCAT44((float)dVar43,(float)dVar35);
            local_478 = (ulonglong)(uint)(float)dVar35 << 0x20;
            dVar49 = (double)func_0x8223a088(dVar42,(double)*(float *)(&stack0x00000000 + iVar23));
            *pfVar34 = (float)dVar49;
            dVar49 = dVar35;
            goto LAB_82d6ca14;
          }
        }
        *pfVar34 = (float)dVar35;
      }
      else {
        local_3c0[0] = (float)dVar49;
        dVar42 = -(double)(float)((double)(DAT_833c80f0 * DAT_8333a044) * 0.009999999776482582 -
                                 (double)(float)piVar16[0xe2c]);
        *pfVar34 = (float)dVar42;
        pfVar31 = local_3c0;
        if (dVar49 <= dVar42) {
          pfVar31 = pfVar34;
        }
        *pfVar34 = *pfVar31;
      }
    }
  }
LAB_82d6ca14:
  iVar23 = (int)in_r0;
  uVar28 = in_vr46._8_8_;
  dVar44 = (double)local_3e0._4_4_;
  dVar42 = 25.0;
  dVar45 = 50.0;
  dVar35 = 100.0;
  if (piVar16[0xf57] == 0) {
    dVar36 = (double)(**(code **)(*piVar16 + 0x1c8))(param_2,0);
    dVar37 = (double)(**(code **)(*piVar16 + 0x1c8))(param_2,1);
    iVar23 = (int)in_r0;
    uVar28 = in_vr46._8_8_;
    iVar26 = piVar16[0x19a3];
    if (iVar26 == 0) {
      dVar42 = (double)local_448._0_4_;
      if (piVar16[0xf4c] != 0) {
        dVar45 = (double)(float)piVar16[0xe2c];
        iVar32 = 0;
        iVar26 = 0x17c;
        dVar41 = 0.8999999761581421;
        do {
          if ((iVar32 < 0) || (9 < iVar32)) {
            uVar30 = 0;
LAB_82d6caf0:
            bVar27 = false;
          }
          else {
            uVar29 = *(uint *)(iVar26 + DAT_83574a08);
            uVar30 = (ulonglong)uVar29;
            if ((((uVar30 == 0) || (uVar30 == (param_2 & 0xffffffff))) ||
                (*(int *)(uVar29 + 0x2dd0) == 0)) || (bVar27 = true, *(int *)(uVar29 + 0x5530) != 0)
               ) goto LAB_82d6caf0;
          }
          uVar29 = 0;
          lVar20 = param_2 + 0x3d38;
          do {
            if (*(int *)lVar20 == iVar32) goto LAB_82d6cda8;
            if (*(int *)lVar20 < 0) break;
            uVar29 = uVar29 + 1;
            lVar20 = lVar20 + 4;
          } while (uVar29 < 9);
          if ((bVar27) &&
             ((piVar4 = (int *)uVar30, piVar16[0x1b0e] == 0 || (piVar16[0x1b1b] != piVar4[0x1b1b])))
             ) {
            iVar23 = piVar4[0xf39];
            iVar25 = 3;
            if (iVar23 == 0) {
              iVar25 = piVar4[0xf4d];
            }
            iVar22 = func_0x82d671b0(param_2);
            if ((iVar22 <= iVar25) && (piVar4[0xf4c] != 0)) {
              iVar25 = 3;
              if (iVar23 == 0) {
                iVar25 = piVar4[0xf4d];
              }
              dVar48 = dVar43;
              if (iVar22 != iVar25) {
                dVar48 = (double)local_440;
              }
              iVar23 = (**(code **)(*piVar16 + 0xb8))(param_2);
              if ((iVar23 == 0) || (*(int *)(DAT_83574a08 + 0x3d10) == -1)) {
                dVar38 = (double)(**(code **)(*piVar4 + 0x1c8))(uVar30,0);
                dVar38 = dVar38 + dVar36;
              }
              else {
                dVar38 = (double)(**(code **)(*piVar4 + 0x1c8))(uVar30,1);
                dVar38 = dVar38 + dVar37;
              }
              dVar47 = (double)(float)dVar38;
              dVar38 = (double)(float)piVar4[0xe2c];
              iVar23 = func_0x82d671b0(param_2);
              if (((iVar23 == -2) || (iVar23 == -3)) || (iVar23 == -1)) {
                dVar39 = (double)(**(code **)(*piVar16 + 0x1cc))(param_2);
                dVar39 = (double)(float)((double)local_440 - dVar39) * dVar45 + dVar39;
LAB_82d6ccc8:
                dVar47 = (double)(float)((double)(float)dVar39 * dVar47);
              }
              else if ((piVar4[0xf39] == 0) &&
                      (((piVar4[0xf4d] == -2 || (piVar4[0xf4d] == -3)) || (piVar4[0xf4d] == -1)))) {
                dVar39 = (double)(**(code **)(*piVar4 + 0x1cc))(uVar30);
                dVar39 = (double)(float)((double)local_440 - dVar39) * dVar38 + dVar39;
                goto LAB_82d6ccc8;
              }
              puVar24 = (undefined8 *)func_0x82d68ef0(uVar19 - 0x2a0,uVar30);
              uVar28 = *puVar24;
              local_458 = puVar24[1];
              func_0x82d68ef0(uVar19 - 0x480,param_2);
              local_460 = (float)((ulonglong)uVar28 >> 0x20);
              fVar1 = local_478._0_4_ - local_458._0_4_;
              fStack_45c = (float)uVar28;
              local_458 = CONCAT44(fVar1,local_458._4_4_);
              dVar38 = (double)SQRT(fVar1 * fVar1 +
                                    (local_480._0_4_ - local_460) * (local_480._0_4_ - local_460));
              if (((dVar49 < dVar38) && (dVar38 < dVar47)) &&
                 (ABS((double)(local_480._4_4_ - fStack_45c)) < dVar35)) {
                fVar1 = (float)((double)(float)((double)(float)(dVar47 - dVar38) / dVar38) * dVar48)
                        * fVar1;
                local_458 = CONCAT44(fVar1,local_458._4_4_);
                dVar42 = (double)(float)((double)fVar1 + dVar42);
                if (((dVar38 < (double)(float)(dVar47 * dVar41)) && (piVar4[0xf39] == 0)) &&
                   (piVar4[0xf4d] == 0)) {
                  *(int *)(puVar21 + 8) = iVar32;
                  *puVar21 = 1;
                  *(undefined4 *)(puVar21 + 4) = 1;
                }
              }
            }
          }
LAB_82d6cda8:
          iVar23 = (int)in_r0;
          uVar28 = in_vr46._8_8_;
          iVar26 = iVar26 + 4;
          iVar32 = iVar32 + 1;
        } while (iVar26 < 0x1a4);
      }
      local_448 = CONCAT44((float)(dVar42 + dVar46),local_448._4_4_);
    }
    else if ((iVar26 == 6) || (iVar26 == 5)) {
      if ((piVar16[0xf4c] != 0) && (piVar16[0xc8d] == 0)) {
        dVar41 = (double)local_448._0_4_;
        iVar26 = 0;
        iVar32 = 0x17c;
        dVar37 = (double)local_3d8._0_4_;
        dVar48 = 0.25;
        dVar36 = dVar49;
        do {
          if ((iVar26 < 0) || (9 < iVar26)) {
            uVar30 = 0;
          }
          else {
            uVar30 = (ulonglong)*(uint *)(iVar32 + DAT_83574a08);
          }
          dVar49 = dVar36;
          if (((((uVar30 != (param_2 & 0xffffffff)) && (uVar30 != 0)) &&
               (iVar23 = (int)uVar30, *(int *)(iVar23 + 0x2dd0) != 0)) &&
              ((*(int *)(iVar23 + 0x5530) == 0 && (*(int *)(iVar23 + 0x3234) == 0)))) &&
             ((piVar16[0x1b0e] == 0 || (piVar16[0x1b1b] != *(int *)(iVar23 + 0x6c6c))))) {
            iVar25 = 3;
            if (*(int *)(iVar23 + 0x3ce4) == 0) {
              iVar25 = *(int *)(iVar23 + 0x3d34);
            }
            dVar38 = dVar45;
            iVar22 = func_0x82d671b0(param_2);
            dVar49 = dVar36;
            if (((iVar22 <= iVar25) && (*(int *)(iVar23 + 0x3d30) != 0)) &&
               ((*(int *)(iVar23 + 0x668c) != 5 || (*(int *)(iVar23 + 0x6750) == -1)))) {
              if (((param_2 + 0x563e != 0) &&
                  ((sVar2 = *(short *)(param_2 + 0x563e), sVar2 == 5 || (sVar2 == 0xb)))) ||
                 ((uVar30 + 0x563e != 0 &&
                  ((sVar2 = *(short *)(uVar30 + 0x563e), sVar2 == 5 || (sVar2 == 0xb)))))) {
                dVar38 = dVar42;
              }
              dVar46 = (double)(float)(dVar46 * dVar48);
              local_418 = local_418 & 0xffffffff00000000;
              fStack_45c = (float)*(undefined8 *)(iVar23 + 0x50);
              local_460 = (float)((ulonglong)*(undefined8 *)(iVar23 + 0x50) >> 0x20);
              local_458._0_4_ = (float)((ulonglong)*(undefined8 *)(iVar23 + 0x58) >> 0x20);
              fVar6 = (float)(dVar37 - (double)local_458._0_4_);
              local_458._4_4_ = (undefined4)*(undefined8 *)(iVar23 + 0x58);
              local_458 = CONCAT44(fVar6,local_458._4_4_);
              fVar1 = (float)((double)(float)(dVar44 - (double)fStack_45c) * dVar43);
              dVar47 = (double)SQRT((float)(dVar40 - (double)local_460) *
                                    (float)(dVar40 - (double)local_460) +
                                    fVar6 * fVar6 + fVar1 * fVar1);
              if ((dVar36 < dVar47) && (dVar47 < dVar38)) {
                in_vr57 = vectorSplatImmediateSignedWord128(0);
                fVar1 = (float)piVar16[0x19b0];
                auVar60 = vectorUnpackD3D128(in_vr57,4);
                in_register_00010370 = auVar60._0_4_;
                in_register_00010374 = auVar60._8_4_;
                in_register_00010378 = auVar60._12_4_;
                auVar56._8_8_ = in_vr53._8_8_;
                auVar56._4_4_ = in_register_00010374;
                auVar56._0_4_ = in_register_00010370;
                in_vr53._0_8_ = auVar56._0_8_;
                in_vr53._8_4_ = in_register_00010378;
                in_vr53._12_4_ = in_register_00010374;
                auVar55._8_8_ = in_vr52._8_8_;
                auVar55._4_4_ = in_register_00010374;
                auVar55._0_4_ = in_register_00010370;
                in_vr52._0_8_ = auVar55._0_8_;
                in_vr52._8_4_ = in_register_00010378;
                in_vr52._12_4_ = in_register_00010374;
                iVar23 = (int)in_r0;
                pfVar34 = (float *)((uint)(auStack_150 + iVar23) & 0xfffffff0);
                *pfVar34 = in_register_00010370;
                pfVar34[1] = in_register_00010374;
                pfVar34[2] = in_register_00010378;
                pfVar34[3] = in_register_00010378;
                pfVar34 = (float *)((uint)(auStack_140 + iVar23) & 0xfffffff0);
                *pfVar34 = in_register_00010370;
                pfVar34[1] = in_register_00010374;
                pfVar34[2] = in_register_00010378;
                pfVar34[3] = in_register_00010374;
                *(undefined1 (*) [16])((uint)(auStack_130 + iVar23) & 0xfffffff0) = in_vr53;
                *(undefined1 (*) [16])((uint)(auStack_120 + iVar23) & 0xfffffff0) = in_vr52;
                fVar6 = (float)((double)(float)((double)(float)(dVar38 - dVar47) / dVar47) * dVar43)
                        * fVar6;
                local_458 = CONCAT44(fVar6,local_458._4_4_);
                local_418 = (ulonglong)(uint)(float)(dVar46 + (double)fVar6) << 0x20;
                in_vr55 = in_register_00010378;
                func_0x8279e778((double)fVar1,uVar19 - 0x150,uVar19 - 0x150);
                func_0x82254bb0(uVar19 - 0x150,uVar19 - 0x420,uVar19 - 0x420);
                local_418 = CONCAT44((float)dVar49,local_418._4_4_);
                func_0x8279e918(uVar19 - 0x150,uVar19 - 0x150);
                func_0x82254bb0(uVar19 - 0x150,uVar19 - 0x420,uVar19 - 0x420);
                dVar46 = (double)local_418._0_4_;
              }
              dVar41 = (double)(float)(dVar46 + dVar41);
              dVar46 = dVar36;
            }
          }
          iVar23 = (int)in_r0;
          uVar28 = in_vr46._8_8_;
          iVar32 = iVar32 + 4;
          iVar26 = iVar26 + 1;
          dVar36 = dVar49;
        } while (iVar32 < 0x1a4);
        local_448 = CONCAT44((float)dVar41,local_448._4_4_);
      }
    }
    else if (((iVar26 == 7) && (piVar16[0xf4c] != 0)) && (piVar16[0xf9c] == 0)) {
      iVar26 = 0;
      dVar46 = (double)local_3d8._0_4_;
      puVar33 = (uint *)(DAT_83574a08 + 0x17c);
      do {
        if ((iVar26 < 0) || (9 < iVar26)) {
          uVar30 = 0;
        }
        else {
          uVar30 = (ulonglong)*puVar33;
        }
        if ((((uVar30 != (param_2 & 0xffffffff)) && (uVar30 != 0)) &&
            ((iVar23 = (int)uVar30, *(int *)(iVar23 + 0x2dd0) != 0 &&
             (((*(int *)(iVar23 + 0x5530) == 0 && (piVar16[0xc8d] == 0)) &&
              (*(int *)(iVar23 + 0x3234) == 0)))))) &&
           ((piVar16[0x1b0e] == 0 || (piVar16[0x1b1b] != *(int *)(iVar23 + 0x6c6c))))) {
          iVar32 = 3;
          if (*(int *)(iVar23 + 0x3ce4) == 0) {
            iVar32 = *(int *)(iVar23 + 0x3d34);
          }
          iVar25 = func_0x82d671b0(param_2);
          if ((iVar25 <= iVar32) && (*(int *)(iVar23 + 0x3d30) != 0)) {
            local_458._0_4_ = (float)((ulonglong)*(undefined8 *)(iVar23 + 0x58) >> 0x20);
            local_458._4_4_ = (undefined4)*(undefined8 *)(iVar23 + 0x58);
            local_458 = CONCAT44((float)(dVar46 - (double)local_458._0_4_),local_458._4_4_);
          }
        }
        iVar23 = (int)in_r0;
        uVar28 = in_vr46._8_8_;
        iVar26 = iVar26 + 1;
        puVar33 = puVar33 + 1;
      } while (iVar26 < 10);
    }
  }
  iVar26 = piVar16[0x19a3];
  local_390 = CONCAT44((float)dVar49,(float)dVar49);
  altv207_13(in_vs32,in_vs42);
  altv207_13(in_vs32,in_vs41);
  local_388 = (ulonglong)(uint)(float)dVar49 << 0x20;
  *(ulonglong *)(piVar16 + 0xf8c) = local_450;
  dVar46 = -10.0;
  local_298 = local_448;
  *(ulonglong *)(piVar16 + 0xf8e) = local_448;
  *(ulonglong *)(piVar16 + 0xf90) = local_450;
  pfVar34 = (float *)((int)&local_480 + iVar23 & 0xfffffff0);
  *pfVar34 = in_register_00010330 + in_register_00010320;
  pfVar34[1] = in_register_00010334 + in_register_00010324;
  pfVar34[2] = in_register_00010338 + in_register_00010328;
  pfVar34[3] = in_vr51 + in_vr50;
  *(ulonglong *)(piVar16 + 0xf92) = local_448;
  local_478 = CONCAT44(local_478._0_4_,uStack_3e4);
  altv207_13(in_vs32,in_vs36);
  pfVar34 = (float *)((int)&local_3f0 + iVar23 & 0xfffffff0);
  *pfVar34 = in_register_00010300;
  pfVar34[1] = in_register_00010304;
  pfVar34[2] = in_register_00010308;
  pfVar34[3] = in_vr48;
  if (((iVar26 == 6) || (iVar26 == 5)) && ((piVar16[0x1b0e] == 0 || (piVar16[0x1b18] == -1)))) {
    uVar5 = *(undefined4 *)(DAT_83574a08 + 0x294);
    local_3a0 = CONCAT44((float)dVar49,0x41200000);
    local_418 = 0x4170000000000000;
    local_2e0 = (float)dVar49;
    local_448 = 0x4170000000000000;
    local_2dc = 0x41200000;
    local_2d8 = 0xbc23d70a;
    local_320 = 0xc2c80000;
    local_31c = 0x41200000;
    local_318 = 0xbc23d70a;
    local_2c0 = (float)dVar35;
    local_2bc = 0x41200000;
    local_2b8 = 0xbc23d70a;
    local_3a8 = 0x4170000000000000;
    local_458 = 0x4170000000000000;
    local_3c8 = 0x4170000000000000;
    fVar1 = (float)dVar49;
    local_478 = -0x43dc28f600000000;
    local_300 = (float)dVar49;
    local_2fc = 0xc2c80000;
    local_2f8 = 0xbc23d70a;
    local_2d0 = (float)dVar49;
    local_2cc = 0xc1200000;
    local_428 = -0x43dc28f600000000;
    local_2c8 = 0xc1200000;
    auVar60 = vectorSplatImmediateSignedWord128(0);
    auVar60 = vectorUnpackD3D128(auVar60,4);
    uVar7 = auVar60._12_4_;
    auVar53._4_4_ = uVar7;
    auVar53._8_8_ = uVar28;
    auVar53._0_4_ = uVar7;
    uVar8 = auVar60._8_4_;
    auVar54._0_8_ = auVar53._0_8_;
    auVar54._8_4_ = uVar8;
    auVar54._12_4_ = uVar7;
    *(undefined1 (*) [16])((uint)(auStack_360 + iVar23) & 0xfffffff0) = auVar54;
    puVar17 = (undefined4 *)((uint)(auStack_350 + iVar23) & 0xfffffff0);
    *puVar17 = uVar7;
    puVar17[1] = uVar7;
    puVar17[2] = uVar8;
    puVar17[3] = uVar8;
    puVar17 = (undefined4 *)((uint)(auStack_340 + iVar23) & 0xfffffff0);
    *puVar17 = uVar7;
    puVar17[1] = uVar7;
    puVar17[2] = uVar8;
    puVar17[3] = uVar8;
    puVar17 = (undefined4 *)((int)&local_330 + iVar23 & 0xfffffff0);
    *puVar17 = uVar7;
    puVar17[1] = uVar7;
    puVar17[2] = uVar8;
    puVar17[3] = uVar8;
    func_0x8279e7c8((double)local_2f0,uVar19 - 0x360,uVar19 - 0x360);
    func_0x8279e778((double)(float)piVar16[0x19b0],uVar19 - 0x360,uVar19 - 0x360);
    local_330 = piVar16[0x19a8];
    local_32c = piVar16[0x19a9];
    local_328 = piVar16[0x19aa];
    func_0x8279e918(uVar19 - 0x290,uVar19 - 0x360);
    func_0x82286450(uVar19 - 0x290,uVar19 - 0x470,param_2 + 0x3df0);
    dVar42 = dVar49;
    if (piVar16[0x19a3] != 5) {
      dVar42 = (double)fStack_46c;
    }
    func_0x8223c200((double)local_470,dVar42,dVar49,uVar19 - 0x360,uVar19 - 0x360);
    func_0x82286450(uVar19 - 0x360,uVar19 - 0x3a0,uVar19 - 0x3a0);
    func_0x82286450(uVar19 - 0x360,uVar19 - 0x420,uVar19 - 0x420);
    func_0x82286450(uVar19 - 0x360,uVar19 - 0x450,uVar19 - 0x450);
    func_0x82286450(uVar19 - 0x360,uVar19 - 0x2e0,uVar19 - 0x2e0);
    func_0x82286450(uVar19 - 0x360,uVar19 - 800,uVar19 - 800);
    func_0x82286450(uVar19 - 0x360,uVar19 - 0x2c0,uVar19 - 0x2c0);
    func_0x82286450(uVar19 - 0x360,uVar19 - 0x2d0,uVar19 - 0x2d0);
    func_0x82286450(uVar19 - 0x360,uVar19 - 0x370,uVar19 - 0x370);
    func_0x82286450(uVar19 - 0x360,uVar19 - 0x380,uVar19 - 0x380);
    iVar26 = func_0x82cff828(uVar5,uVar19 - 0x3a0,uVar19 - 0x420,uVar19 - 0x470,0,0,0,0);
    if ((iVar26 != 0) ||
       ((iVar26 = func_0x82cff828(uVar5,uVar19 - 0x420,uVar19 - 800,uVar19 - 0x470,0,0,0,0),
        iVar26 == 0 &&
        (iVar26 = func_0x82cff828(uVar5,uVar19 - 0x2e0,uVar19 - 800,uVar19 - 0x470,0,0,0,0),
        iVar26 != 0)))) {
      local_418 = local_468;
    }
    iVar26 = func_0x82cff828(uVar5,uVar19 - 0x3a0,uVar19 - 0x450,uVar19 - 0x470,0,0,0,0);
    if ((iVar26 != 0) ||
       ((iVar26 = func_0x82cff828(uVar5,uVar19 - 0x450,uVar19 - 0x2c0,uVar19 - 0x470,0,0,0,0),
        iVar26 == 0 &&
        (iVar26 = func_0x82cff828(uVar5,uVar19 - 0x2e0,uVar19 - 0x2c0,uVar19 - 0x470,0,0,0,0),
        iVar26 != 0)))) {
      local_448 = local_468;
    }
    if (piVar16[0x19a3] == 5) {
      func_0x82cff828(uVar5,uVar19 - 0x2d0,uVar19 - 0x370,uVar19 - 0x470,0,0,0,0);
      func_0x82cff828(uVar5,uVar19 - 0x2d0,uVar19 - 0x380,uVar19 - 0x470,0,0,0,0);
    }
    uVar28 = in_vr40._8_8_;
    if (piVar16[0x19a3] == 6) {
      func_0x82286450(uVar19 - 0x360,uVar19 - 0x3b0,uVar19 - 0x3b0);
      func_0x82286450(uVar19 - 0x360,uVar19 - 0x460,uVar19 - 0x460);
      func_0x82286450(uVar19 - 0x360,uVar19 - 0x3d0,uVar19 - 0x3d0);
      func_0x82286450(uVar19 - 0x360,uVar19 - 0x480,uVar19 - 0x480);
      func_0x82286450(uVar19 - 0x360,uVar19 - 0x300,uVar19 - 0x300);
      func_0x82286450(uVar19 - 0x360,uVar19 - 0x430,uVar19 - 0x430);
      iVar26 = func_0x82cff828(uVar5,uVar19 - 0x3b0,uVar19 - 0x460,uVar19 - 0x470,0,0,0,0);
      if ((iVar26 != 0) ||
         ((iVar26 = func_0x82cff828(uVar5,uVar19 - 0x460,uVar19 - 0x300,uVar19 - 0x470,0,0,0,0),
          iVar26 == 0 &&
          (iVar26 = func_0x82cff828(uVar5,uVar19 - 0x480,uVar19 - 0x300,uVar19 - 0x470,0,0,0,0),
          iVar26 != 0)))) {
        local_458 = local_468;
      }
      iVar26 = func_0x82cff828(uVar5,uVar19 - 0x3b0,uVar19 - 0x3d0,uVar19 - 0x470,0,0,0,0);
      uVar28 = in_vr40._8_8_;
      if (iVar26 == 0) {
        iVar26 = func_0x82cff828(uVar5,uVar19 - 0x3d0,uVar19 - 0x430,uVar19 - 0x470,0,0,0,0);
        uVar28 = in_vr40._8_8_;
        if (iVar26 == 0) {
          iVar26 = func_0x82cff828(uVar5,uVar19 - 0x480,uVar19 - 0x430,uVar19 - 0x470,0,0,0,0);
          uVar28 = in_vr40._8_8_;
          if (iVar26 != 0) goto LAB_82d6d95c;
        }
      }
      else {
LAB_82d6d95c:
        local_3c8 = local_468;
      }
    }
    auVar60 = altv207_13(in_vs32,in_vs43);
    in_vs41 = altv207_13(in_vs32,auVar60);
    auVar51._4_4_ = in_vr41._4_4_ + in_register_000102a4;
    auVar51._8_8_ = uVar28;
    auVar51._0_4_ = in_vr41._0_4_ + in_register_000102a0;
    auVar52._0_8_ = auVar51._0_8_;
    auVar52._8_4_ = in_vr41._8_4_ + in_register_000102a8;
    auVar52._12_4_ = in_vr41._12_4_ + in_vr42;
    *(undefined1 (*) [16])((int)&local_400 + iVar23 & 0xfffffff0) = auVar52;
    local_3f8 = CONCAT44(local_3f8._0_4_,local_3d8._4_4_);
    altv207_13(in_vs32,in_vs40);
    pfVar34 = (float *)((int)&local_400 + iVar23 & 0xfffffff0);
    *pfVar34 = in_register_00010270;
    pfVar34[1] = in_register_00010274;
    pfVar34[2] = in_register_00010278;
    pfVar34[3] = in_vr39;
    local_3a0 = local_400;
    func_0x8279e918(uVar19 - 0x290,uVar19 - 0x360);
    func_0x82286450(uVar19 - 0x290,uVar19 - 0x420,uVar19 - 0x420);
    func_0x82286450(uVar19 - 0x290,uVar19 - 0x450,uVar19 - 0x450);
    func_0x82286450(uVar19 - 0x290,uVar19 - 0x470,uVar19 - 0x3a0);
    iVar26 = piVar16[0x19a3];
    if (iVar26 == 5) {
      func_0x82286450(uVar19 - 0x290,uVar19 - 0x370,uVar19 - 0x370);
      func_0x82286450(uVar19 - 0x290,uVar19 - 0x380,uVar19 - 0x380);
    }
    if (iVar26 == 6) {
      func_0x82286450(uVar19 - 0x290,uVar19 - 0x460,uVar19 - 0x460);
      func_0x82286450(uVar19 - 0x290,uVar19 - 0x3d0,uVar19 - 0x3d0);
    }
    func_0x82286450(uVar19 - 0x360,uVar19 - 0x470,uVar19 - 0x470);
    auVar50 = vectorSplatImmediateSignedWord128(1);
    altv207_13(in_vs32,in_vs43);
    altv207_13(in_vs32,auVar60);
    auVar50 = vectorConvertFromSignedFixedPoint128(auVar50,1);
    pfVar34 = (float *)((int)&local_400 + iVar23 & 0xfffffff0);
    *pfVar34 = in_register_00010240 - in_register_00010250;
    pfVar34[1] = in_register_00010244 - in_register_00010254;
    pfVar34[2] = in_register_00010248 - in_register_00010258;
    pfVar34[3] = in_vr36 - in_vr37;
    local_3f8 = CONCAT44(local_3f8._0_4_,local_468._4_4_);
    altv207_13(in_vs32,in_vs40);
    fVar6 = in_register_000103f0 * in_register_000103f0 +
            in_register_000103f4 * in_register_000103f4 +
            in_register_000103f8 * in_register_000103f8;
    pfVar34 = (float *)((int)&local_400 + iVar23 & 0xfffffff0);
    *pfVar34 = in_register_000103f0;
    pfVar34[1] = in_register_000103f4;
    pfVar34[2] = in_register_000103f8;
    pfVar34[3] = in_vr63;
    local_468 = local_3f8;
    in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,auVar60);
    in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
    in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
    pfVar34 = (float *)((int)&local_480 + iVar23 & 0xfffffff0);
    *pfVar34 = fVar6 * auVar50._0_4_;
    pfVar34[1] = fVar6 * auVar50._4_4_;
    pfVar34[2] = fVar6 * auVar50._8_4_;
    pfVar34[3] = fVar6 * auVar50._12_4_;
    local_410 = local_440;
    if (5.0 < fVar1) {
      local_410 = 5.0 / fVar1;
    }
    altv300_21(in_vs32,in_vs43);
    pfVar34 = (float *)((int)&local_400 + iVar23 & 0xfffffff0);
    *pfVar34 = in_register_000103f0 * in_register_00010210;
    pfVar34[1] = in_register_000103f4 * in_register_00010210;
    pfVar34[2] = in_register_000103f8 * in_register_00010210;
    pfVar34[3] = in_vr63 * in_register_00010210;
    local_3f8 = CONCAT44(local_3f8._0_4_,local_468._4_4_);
    local_388 = local_3f8;
    local_390 = local_400;
  }
  local_3c8 = local_3c8 & 0xffffffff00000000;
  FUN_82d69608(param_2,uVar19 - 0x3f0,uVar19 - 0x390);
  dVar42 = dVar49;
  if (piVar16[0x1b0e] != 0) {
    dVar42 = dVar46;
  }
  piVar16[0xf78] = (int)(float)dVar49;
  piVar16[0xf79] = (int)local_440;
  piVar16[0xf7a] = (int)(float)dVar49;
  fVar1 = (float)(dVar42 - (double)(float)piVar16[0xf73]) * 0.1;
  piVar16[0xf73] = (int)fVar1;
  piVar16[0xf74] = (int)fVar1;
  func_0x82c99560(uVar19 - 0x3f0);
  func_0x82c99560(uVar19 - 0x390);
  func_0x82c99560(uVar19 - 0x2a0);
  altv207_13(in_vs32,in_vs60);
  auVar60 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  altv207_13(in_vs32,in_vs42);
  auVar58._8_8_ = in_vr58._8_8_;
  auVar58._4_4_ = in_register_000103e4 + in_vr59._4_4_;
  auVar58._0_4_ = in_register_000103e0 + in_vr59._0_4_;
  auVar59._0_8_ = auVar58._0_8_;
  auVar59._8_4_ = in_register_000103e8 + in_vr59._8_4_;
  auVar59._12_4_ = in_vr62 + in_vr59._12_4_;
  auVar50 = vectorConvertFromSignedFixedPoint128(auVar60,1);
  *(undefined1 (*) [16])((int)&local_400 + iVar23 & 0xfffffff0) = auVar59;
  altv207_13(in_vs32,in_vs40);
  *(undefined1 (*) [16])(iVar23 + (int)(piVar16 + 0xf8c) & 0xfffffff0) = in_vr57;
  iVar26 = piVar16[0x1083];
  altv207_13(in_vs32,in_vs43);
  pfVar34 = (float *)((int)&local_400 + iVar23 & 0xfffffff0);
  *pfVar34 = in_register_00010370 + in_vr57._0_4_;
  pfVar34[1] = in_register_00010374 + in_vr57._4_4_;
  pfVar34[2] = in_register_00010378 + in_vr57._8_4_;
  pfVar34[3] = in_vr55 + in_vr57._12_4_;
  local_3f8 = CONCAT44((int)(local_3f8 >> 0x20),iVar26);
  altv207_13(in_vs32,in_vs38);
  *(undefined1 (*) [16])((int)piVar16 + iVar23 + 0x4200 & 0xfffffff0) = in_vr53;
  altv207_13(in_vs32,in_vs60);
  fVar1 = in_vr52._0_4_ * in_vr52._0_4_ + in_vr52._4_4_ * in_vr52._4_4_ +
          in_vr52._8_4_ * in_vr52._8_4_;
  auVar60 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
  auVar60 = vectorMultiplyAddFloatingPoint(in_vs32,auVar60,in_vs32);
  vectorConditionalSelect(auVar60,in_vs43,in_vs41);
  pfVar34 = (float *)((int)local_2a0 + iVar23 & 0xfffffff0);
  *pfVar34 = fVar1 * auVar50._0_4_;
  pfVar34[1] = fVar1 * auVar50._4_4_;
  pfVar34[2] = fVar1 * auVar50._8_4_;
  pfVar34[3] = fVar1 * auVar50._12_4_;
  local_2a0[0] = (float)(local_450 >> 0x20);
  if (local_2a0[0] < local_30c) {
    piVar16[0xf8c] = (int)(float)dVar49;
    piVar16[0xf8d] = (int)(float)dVar49;
    piVar16[0xf8e] = (int)(float)dVar49;
    piVar16[0xf8f] = (int)(float)dVar49;
  }
  local_3f0._0_4_ = local_390._0_4_ + local_3f0._0_4_;
  local_3f0._4_4_ = local_390._4_4_ + local_3f0._4_4_;
  local_3e8 = local_388._0_4_ + local_3e8;
  func_0x82c99560(uVar19 - 0x3f0);
  piVar16[0xf84] = (int)(float)dVar49;
  piVar16[0xfa3] = 0;
  piVar16[0xf85] = (int)(float)dVar49;
  piVar16[0xf86] = (int)(float)dVar49;
  piVar16[0x1b2c] = (int)(float)dVar49;
  piVar16[0x1b2d] = (int)(float)dVar49;
  piVar16[0x1b2e] = (int)(float)dVar49;
  func_0x82c99560(uVar19 - 0x3f0);
  fVar1 = (float)(dVar40 + (double)local_3f0._0_4_);
  fVar6 = (float)(dVar44 + (double)local_3f0._4_4_);
  local_3e0 = CONCAT44(fVar1,fVar6);
  local_3d8 = CONCAT44(local_3d8._0_4_ + local_3e8,local_3d8._4_4_);
  *(undefined8 *)(piVar16 + 0xf88) = uVar18;
  *(ulonglong *)(piVar16 + 0xf8a) = CONCAT44(local_3e8,uStack_3e4);
  func_0x82c99560(uVar19 - 0x3e0);
  piVar16[0x14] = (int)fVar1;
  piVar16[0x15] = (int)fVar6;
  piVar16[0x16] = (int)local_3d8._0_4_;
  *(ulonglong *)(piVar16 + 0xf7c) = local_3e0;
  *(undefined8 *)(piVar16 + 0xf7e) = local_3d8;
  func_0x82756648(param_2,uVar19 - 0x3f0);
LAB_82d6de0c:
  FUN_82efd1cc(puVar21);
  return;
}

