// rea decompile_all
// name: FUN_82755820
// address: 0x82755820
// body: available
// range: 0x82755820-0x82755e23 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82755820(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  byte bVar1;
  float fVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined8 in_r0;
  ulonglong uVar6;
  ulonglong uVar7;
  longlong lVar8;
  undefined4 uVar9;
  int iVar10;
  byte *pbVar11;
  int iVar12;
  undefined8 *puVar14;
  int iVar15;
  ulonglong uVar13;
  int iVar16;
  int iVar17;
  double extraout_f1;
  double dVar18;
  undefined1 in_vs32 [16];
  undefined1 in_vs33 [16];
  undefined1 in_vs34 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 auVar19 [16];
  undefined1 in_vs38 [16];
  undefined1 auVar20 [16];
  undefined1 in_vs39 [16];
  undefined1 auVar21 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  undefined1 in_vs63 [16];
  undefined4 in_vr43;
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
  undefined4 in_vr56;
  undefined4 in_vr57;
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined1 auVar22 [16];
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
  undefined4 uVar33;
  undefined4 uVar34;
  undefined4 uVar35;
  undefined4 uVar36;
  undefined4 uVar37;
  undefined1 auStack_e0 [16];
  undefined1 auStack_d0 [16];
  undefined1 auStack_c0 [16];
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  float fStack_a4;
  
  uVar6 = ZEXT48(&stack0x00000000);
  FUN_82efc8f4();
  uVar7 = FUN_82efd6a4();
  iVar3 = (int)uVar7;
  *(float *)(iVar3 + 0x120) = (float)extraout_f1;
  *(int *)(iVar3 + 0xbc) = (int)param_3;
  dVar18 = 1.0;
  if (0 < (int)param_3) {
    lVar8 = (param_3 & 0x3ffffff) << 6;
    if (0x3ffffff < (param_3 & 0xffffffff)) {
      lVar8 = -1;
    }
    uVar9 = func_0x827a9df0(lVar8);
    *(undefined4 *)(iVar3 + 0xb0) = uVar9;
    lVar8 = ((ulonglong)*(uint *)(iVar3 + 0xbc) & 0x3ffffff) << 6;
    if (0x3ffffff < *(uint *)(iVar3 + 0xbc)) {
      lVar8 = -1;
    }
    uVar9 = func_0x827a9df0(lVar8);
    *(undefined4 *)(iVar3 + 0xb4) = uVar9;
    lVar8 = ((ulonglong)*(uint *)(iVar3 + 0xbc) & 0x3ffffff) << 6;
    if (0x3ffffff < *(uint *)(iVar3 + 0xbc)) {
      lVar8 = -1;
    }
    uVar9 = func_0x827a9df0(lVar8);
    uVar7 = (ulonglong)*(uint *)(iVar3 + 0xbc);
    *(undefined4 *)(iVar3 + 0xc0) = uVar9;
    if (uVar7 < 0x3333334) {
      lVar8 = (uVar7 + ((ulonglong)*(uint *)(iVar3 + 0xbc) & 0x3fffffff) * 4 & 0xfffffff) << 4;
    }
    else {
      lVar8 = -1;
    }
    iVar10 = func_0x827a9df0(lVar8);
    if (iVar10 == 0) {
      iVar10 = 0;
    }
    else if (-1 < (longlong)(uVar7 - 1)) {
      puVar14 = (undefined8 *)(iVar10 + -0x50);
      do {
        puVar14[0xb] = 0;
        puVar14 = puVar14 + 10;
        *puVar14 = 0;
        uVar7 = uVar7 - 1;
      } while (uVar7 != 0);
    }
    *(int *)(iVar3 + 0xb8) = iVar10;
    lVar8 = ((ulonglong)*(uint *)(iVar3 + 0xbc) & 0x3fffffff) << 2;
    if (0x3fffffff < *(uint *)(iVar3 + 0xbc)) {
      lVar8 = -1;
    }
    uVar7 = func_0x827a9df0(lVar8);
    *(int *)(iVar3 + 0xc4) = (int)uVar7;
    if ((*(int *)(iVar3 + 0xb8) != 0) && ((param_2 & 0xffffffff) != 0)) {
      uVar7 = func_0x827a4840(*(int *)(iVar3 + 0xb8),param_2,
                              ((ulonglong)*(uint *)(iVar3 + 0xbc) +
                               ((ulonglong)*(uint *)(iVar3 + 0xbc) & 0x3fffffff) * 4 & 0xfffffff) <<
                              4);
    }
    iVar10 = 0;
    if (0 < *(int *)(iVar3 + 0xbc)) {
      iVar12 = 0;
      do {
        fVar2 = *(float *)(iVar3 + 0x120);
        iVar15 = iVar12 + *(int *)(iVar3 + 0xb8);
        iVar10 = iVar10 + 1;
        iVar12 = iVar12 + 0x50;
        *(float *)(iVar15 + 0x34) = fVar2 * *(float *)(iVar15 + 0x34);
        uVar7 = (ulonglong)*(uint *)(iVar15 + 0x10);
        *(uint *)(iVar15 + 0x10) = *(uint *)(iVar15 + 0x10);
        *(float *)(iVar15 + 0x14) = *(float *)(iVar15 + 0x14) * fVar2;
        *(float *)(iVar15 + 0x18) = *(float *)(iVar15 + 0x18) * fVar2;
        *(undefined4 *)(iVar15 + 0x1c) = *(undefined4 *)(iVar15 + 0x1c);
      } while (iVar10 < *(int *)(iVar3 + 0xbc));
    }
    iVar10 = 0;
    if (0 < *(int *)(iVar3 + 0xbc)) {
      iVar12 = 0;
      iVar15 = 0;
      do {
        uVar13 = 0;
        uVar9 = 0;
        pbVar11 = (byte *)(iVar15 + *(int *)(iVar3 + 0xb8));
        if (pbVar11 != (byte *)0x0) {
          bVar1 = *pbVar11;
          while ((ulonglong)bVar1 != 0) {
            pbVar11 = pbVar11 + 1;
            uVar7 = uVar13 >> 0x19;
            uVar13 = ((uVar13 & 0x1ffffff) << 7 | (ulonglong)bVar1) ^ uVar7;
            uVar9 = (undefined4)uVar13;
            bVar1 = *pbVar11;
          }
        }
        iVar10 = iVar10 + 1;
        iVar15 = iVar15 + 0x50;
        *(undefined4 *)(iVar12 + *(int *)(iVar3 + 0xc4)) = uVar9;
        iVar12 = iVar12 + 4;
      } while (iVar10 < *(int *)(iVar3 + 0xbc));
    }
    iVar10 = 0;
    if (0 < *(int *)(iVar3 + 0xbc)) {
      auVar22 = vectorSplatImmediateSignedWord128(0);
      iVar12 = 0;
      iVar15 = 0;
      auVar22 = vectorUnpackD3D128(auVar22,4);
      uVar9 = auVar22._8_4_;
      uVar23 = auVar22._12_4_;
      uVar24 = uVar23;
      uVar25 = uVar9;
      uVar26 = uVar9;
      uVar27 = uVar23;
      uVar28 = uVar23;
      uVar29 = uVar9;
      uVar30 = uVar9;
      uVar31 = uVar23;
      uVar32 = uVar23;
      uVar33 = uVar9;
      uVar34 = uVar9;
      uVar35 = uVar23;
      uVar36 = uVar23;
      uVar37 = uVar23;
      do {
        iVar17 = iVar15 + *(int *)(iVar3 + 0xb8);
        iVar16 = (int)in_r0;
        puVar4 = (undefined4 *)((uint)(auStack_e0 + iVar16) & 0xfffffff0);
        *puVar4 = uVar34;
        puVar4[1] = uVar35;
        puVar4[2] = uVar36;
        puVar4[3] = uVar37;
        puVar4 = (undefined4 *)((uint)(auStack_d0 + iVar16) & 0xfffffff0);
        *puVar4 = uVar30;
        puVar4[1] = uVar31;
        puVar4[2] = uVar32;
        puVar4[3] = uVar33;
        puVar4 = (undefined4 *)((uint)(auStack_c0 + iVar16) & 0xfffffff0);
        *puVar4 = uVar26;
        puVar4[1] = uVar27;
        puVar4[2] = uVar28;
        puVar4[3] = uVar29;
        puVar4 = (undefined4 *)((int)&uStack_b0 + iVar16 & 0xfffffff0);
        *puVar4 = uVar9;
        puVar4[1] = uVar23;
        puVar4[2] = uVar24;
        puVar4[3] = uVar25;
        func_0x8279ec00(uVar6 - 0xe0,uVar6 - 0xf0,iVar17 + 0x20);
        uStack_b0 = *(undefined4 *)(iVar17 + 0x10);
        uVar7 = uVar6 - 0xe0;
        iVar16 = iVar12 + *(int *)(iVar3 + 0xb0);
        uStack_ac = *(undefined4 *)(iVar17 + 0x14);
        in_vs61 = altv207_13(in_vs32,in_vs38);
        in_vs60 = altv207_13(in_vs32,in_vs37);
        uStack_a8 = *(undefined4 *)(iVar17 + 0x18);
        iVar10 = iVar10 + 1;
        iVar15 = iVar15 + 0x50;
        fStack_a4 = (float)dVar18;
        iVar12 = iVar12 + 0x40;
        in_vs59 = altv207_13(in_vs32,in_vs36);
        altv207_13(in_vs32,in_vs35);
        puVar4 = (undefined4 *)((int)in_r0 + iVar16 & 0xfffffff0);
        *puVar4 = in_register_000103a0;
        puVar4[1] = in_register_000103a4;
        puVar4[2] = in_register_000103a8;
        puVar4[3] = in_vr58;
        puVar4 = (undefined4 *)(iVar16 + 0x10U & 0xfffffff0);
        *puVar4 = in_register_000103d0;
        puVar4[1] = in_register_000103d4;
        puVar4[2] = in_register_000103d8;
        puVar4[3] = in_vr61;
        puVar4 = (undefined4 *)(iVar16 + 0x20U & 0xfffffff0);
        *puVar4 = in_register_000103c0;
        puVar4[1] = in_register_000103c4;
        puVar4[2] = in_register_000103c8;
        puVar4[3] = in_vr60;
        puVar4 = (undefined4 *)(iVar16 + 0x30U & 0xfffffff0);
        *puVar4 = in_register_000103b0;
        puVar4[1] = in_register_000103b4;
        puVar4[2] = in_register_000103b8;
        puVar4[3] = in_vr59;
      } while (iVar10 < *(int *)(iVar3 + 0xbc));
    }
    iVar10 = 0;
    if (0 < *(int *)(iVar3 + 0xbc)) {
      lVar8 = 0;
      iVar12 = 0;
      do {
        iVar17 = iVar12 + *(int *)(iVar3 + 0xb8);
        iVar15 = *(int *)(iVar17 + 0x30);
        iVar16 = (int)lVar8;
        if ((*(uint *)(iVar17 + 0x38) & 1) == 0) {
          uVar7 = func_0x8279e918(lVar8 + (ulonglong)*(uint *)(iVar3 + 0xc0),
                                  lVar8 + (ulonglong)*(uint *)(iVar3 + 0xb0));
LAB_82755cdc:
          if (iVar15 == -1) goto LAB_82755ce4;
          iVar17 = *(int *)(iVar3 + 0xb4);
          iVar15 = iVar15 * 0x40 + iVar17;
          iVar5 = iVar16 + iVar17;
          in_vs44 = altv207_13(in_vs32,in_vs43);
          in_vs43 = altv207_13(in_vs43,in_vs59);
          in_vs42 = altv207_13(in_vs43,in_vs60);
          auVar20 = altv207_13(in_vs43,in_vs61);
          auVar19 = altv207_13(in_vs32,in_vs42);
          puVar4 = (undefined4 *)(iVar15 + 0x10U & 0xfffffff0);
          uVar9 = *puVar4;
          uVar23 = puVar4[1];
          uVar24 = puVar4[2];
          uVar25 = puVar4[3];
          puVar4 = (undefined4 *)(iVar15 + 0x20U & 0xfffffff0);
          uVar26 = *puVar4;
          uVar27 = puVar4[1];
          uVar28 = puVar4[2];
          uVar29 = puVar4[3];
          in_vs60 = vectorMultiplyAddFloatingPoint(in_vs59,in_vs32,in_vs60);
          in_vs62 = vectorMultiplyAddFloatingPoint(in_vs61,in_vs32,in_vs62);
          in_vs33 = vectorMultiplyAddFloatingPoint(in_vs63,in_vs32,in_vs33);
          auVar22 = vectorMultiplyAddFloatingPoint(in_vs34,in_vs32,in_vs35);
          in_vs36 = vectorMultiplyAddFloatingPoint(in_vs36,in_vs45,in_vs60);
          in_vs37 = vectorMultiplyAddFloatingPoint(auVar19,in_vs45,in_vs62);
          in_vs38 = vectorMultiplyAddFloatingPoint(in_vs38,in_vs45,in_vs33);
          auVar22 = vectorMultiplyAddFloatingPoint(in_vs39,in_vs45,auVar22);
          in_vs40 = vectorMultiplyAddFloatingPoint(auVar20,in_vs44,in_vs36);
          in_vs41 = vectorMultiplyAddFloatingPoint(in_vs41,in_vs44,in_vs37);
          in_vs45 = vectorMultiplyAddFloatingPoint(in_vs42,in_vs44,in_vs38);
          in_vs32 = vectorMultiplyAddFloatingPoint(in_vs43,in_vs44,auVar22);
          puVar4 = (undefined4 *)(iVar16 + iVar17 & 0xfffffff0);
          *puVar4 = in_vr44;
          puVar4[1] = in_vr44;
          puVar4[2] = in_vr44;
          puVar4[3] = in_vr44;
          puVar4 = (undefined4 *)(iVar5 + 0x10U & 0xfffffff0);
          *puVar4 = in_vr43;
          puVar4[1] = in_vr43;
          puVar4[2] = in_vr43;
          puVar4[3] = in_vr43;
          puVar4 = (undefined4 *)(iVar5 + 0x20U & 0xfffffff0);
          *puVar4 = uVar26;
          puVar4[1] = uVar27;
          puVar4[2] = uVar28;
          puVar4[3] = uVar29;
          puVar4 = (undefined4 *)(iVar5 + 0x30U & 0xfffffff0);
          *puVar4 = uVar9;
          puVar4[1] = uVar23;
          puVar4[2] = uVar24;
          puVar4[3] = uVar25;
        }
        else {
          if (iVar15 != -1) {
            iVar17 = iVar15 * 0x40 + *(int *)(iVar3 + 0xb0);
            altv207_13(in_vs62,in_vs41);
            altv207_13(in_vs42,in_vs59);
            altv207_13(in_vs42,in_vs60);
            altv207_13(in_vs42,in_vs61);
            altv207_13(in_vs32,in_vs43);
            puVar4 = (undefined4 *)(iVar17 + 0x10U & 0xfffffff0);
            uVar9 = *puVar4;
            uVar23 = puVar4[1];
            uVar24 = puVar4[2];
            uVar25 = puVar4[3];
            puVar4 = (undefined4 *)(iVar17 + 0x20U & 0xfffffff0);
            uVar26 = *puVar4;
            uVar27 = puVar4[1];
            uVar28 = puVar4[2];
            uVar29 = puVar4[3];
            iVar17 = iVar16 + *(int *)(iVar3 + 0xc0);
            auVar21 = vectorMultiplyAddFloatingPoint(in_vs39,in_vs32,in_vs38);
            auVar20 = vectorMultiplyAddFloatingPoint(in_vs37,in_vs32,in_vs36);
            auVar19 = vectorMultiplyAddFloatingPoint(in_vs35,in_vs32,in_vs34);
            auVar22 = vectorMultiplyAddFloatingPoint(in_vs33,in_vs32,in_vs63);
            in_vs39 = vectorMultiplyAddFloatingPoint(in_vs62,in_vs45,auVar21);
            in_vs38 = vectorMultiplyAddFloatingPoint(in_vs61,in_vs45,auVar20);
            in_vs37 = vectorMultiplyAddFloatingPoint(in_vs60,in_vs45,auVar19);
            auVar22 = vectorMultiplyAddFloatingPoint(in_vs59,in_vs45,auVar22);
            in_vs40 = vectorMultiplyAddFloatingPoint(in_vs40,in_vs44,in_vs39);
            in_vs41 = vectorMultiplyAddFloatingPoint(in_vs41,in_vs44,in_vs38);
            in_vs45 = vectorMultiplyAddFloatingPoint(in_vs42,in_vs44,in_vs37);
            in_vs32 = vectorMultiplyAddFloatingPoint(in_vs43,in_vs44,auVar22);
            puVar4 = (undefined4 *)(iVar16 + *(int *)(iVar3 + 0xc0) & 0xfffffff0);
            *puVar4 = in_vr57;
            puVar4[1] = in_vr57;
            puVar4[2] = in_vr57;
            puVar4[3] = in_vr57;
            puVar4 = (undefined4 *)(iVar17 + 0x10U & 0xfffffff0);
            *puVar4 = in_vr56;
            puVar4[1] = in_vr56;
            puVar4[2] = in_vr56;
            puVar4[3] = in_vr56;
            puVar4 = (undefined4 *)(iVar17 + 0x20U & 0xfffffff0);
            *puVar4 = uVar26;
            puVar4[1] = uVar27;
            puVar4[2] = uVar28;
            puVar4[3] = uVar29;
            puVar4 = (undefined4 *)(iVar17 + 0x30U & 0xfffffff0);
            *puVar4 = uVar9;
            puVar4[1] = uVar23;
            puVar4[2] = uVar24;
            puVar4[3] = uVar25;
            goto LAB_82755cdc;
          }
LAB_82755ce4:
          iVar16 = iVar16 + *(int *)(iVar3 + 0xb4);
          altv207_13(in_vs32,in_vs43);
          altv207_13(in_vs43,in_vs59);
          altv207_13(in_vs43,in_vs60);
          in_vs45 = altv207_13(in_vs43,in_vs61);
          puVar4 = (undefined4 *)((int)in_r0 + iVar16 & 0xfffffff0);
          *puVar4 = in_register_00010300;
          puVar4[1] = in_register_00010304;
          puVar4[2] = in_register_00010308;
          puVar4[3] = in_vr48;
          puVar4 = (undefined4 *)(iVar16 + 0x10U & 0xfffffff0);
          *puVar4 = in_register_000102f0;
          puVar4[1] = in_register_000102f4;
          puVar4[2] = in_register_000102f8;
          puVar4[3] = in_vr47;
          puVar4 = (undefined4 *)(iVar16 + 0x20U & 0xfffffff0);
          *puVar4 = in_register_000102e0;
          puVar4[1] = in_register_000102e4;
          puVar4[2] = in_register_000102e8;
          puVar4[3] = in_vr46;
          puVar4 = (undefined4 *)(iVar16 + 0x30U & 0xfffffff0);
          *puVar4 = in_register_000102d0;
          puVar4[1] = in_register_000102d4;
          puVar4[2] = in_register_000102d8;
          puVar4[3] = in_vr45;
        }
        iVar10 = iVar10 + 1;
        iVar12 = iVar12 + 0x50;
        lVar8 = lVar8 + 0x40;
      } while (iVar10 < *(int *)(iVar3 + 0xbc));
    }
  }
  *(float *)(iVar3 + 0x11c) = (float)dVar18;
  *(undefined4 *)(iVar3 + 0x118) = 0;
  *(undefined4 *)(iVar3 + 0x114) = 0;
  *(undefined4 *)(iVar3 + 0x110) = 0;
  FUN_82efd93c(uVar7);
  return;
}

