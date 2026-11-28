// rea decompile_all
// name: entry
// address: 0x82cbd908
// body: available
// range: 0x82cbd908-0x82cbde1f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1ae2e2a436242ab18b6ded52df4233eaa20c095efc9b6a5f85c32fe8576f7042
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cbde1c to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_path_probe/seeds.tsv (sha256 ec1ee93677d0c369ac4362cc26ac693d54a960618626f65cdbf8750286a84b3a: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,undefined8 param_2,undefined4 param_3,longlong param_4)

{
  float fVar1;
  int iVar2;
  float *pfVar3;
  undefined4 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  int in_r0;
  ulonglong uVar7;
  int iVar8;
  longlong lVar9;
  longlong lVar10;
  ulonglong uVar11;
  longlong lVar12;
  ulonglong uVar13;
  int iVar16;
  longlong lVar14;
  longlong lVar15;
  undefined8 uVar17;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs40 [16];
  undefined1 auVar18 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar19 [16];
  undefined1 in_vs51 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs59 [16];
  undefined1 auVar20 [16];
  undefined1 auVar21 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar22 [16];
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  undefined4 in_register_00010290;
  undefined4 in_register_00010294;
  undefined4 in_register_00010298;
  undefined4 in_vr41;
  float in_register_000102b0;
  float in_register_000102b4;
  float in_register_000102b8;
  float in_vr43;
  undefined4 in_register_000102e0;
  undefined4 in_register_000102e4;
  undefined4 in_register_000102e8;
  undefined4 in_vr46;
  float in_register_00010300;
  float in_register_00010304;
  float in_register_00010308;
  float in_vr48;
  undefined4 in_register_00010320;
  undefined4 in_register_00010324;
  undefined4 in_register_00010328;
  undefined4 in_vr50;
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float fVar27;
  float fVar29;
  float fVar30;
  undefined1 auVar28 [16];
  undefined1 auVar31 [12];
  undefined1 in_vr62 [16];
  undefined1 auVar32 [16];
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 auStack_a0 [12];
  undefined4 uStack_94;
  undefined1 auStack_90 [16];
  undefined4 auStack_80 [32];
  
  FUN_82efc8e4();
  auVar31 = in_vr62._0_12_;
  if (DAT_8344ac50 == 0) {
    uVar7 = 0;
  }
  else {
    uVar7 = (ulonglong)*(uint *)(DAT_8344ac50 + 0x34);
  }
  uVar13 = 0;
  iVar8 = (int)uVar7;
  auVar22 = altv207_13(in_vs32,in_vs42);
  if (3 < iVar8) {
    auVar28 = vectorSplatImmediateSignedWord128(1);
    auVar32 = vectorSplatImmediateSignedWord128(0);
    auVar31 = auVar32._0_12_;
    lVar9 = param_4 + -4;
    auVar32 = vectorConvertFromSignedFixedPoint128(auVar28,1);
    do {
      iVar2 = (int)lVar9;
      iVar16 = (int)uVar13;
      *(int *)(iVar2 + 4) = iVar16;
      auVar20 = altv207_13(in_vs32,in_vs40);
      pfVar3 = (float *)((uint)(auStack_a0 + in_r0) & 0xfffffff0);
      *pfVar3 = in_register_000103f0 - in_register_000103c0;
      pfVar3[1] = in_register_000103f4 - in_register_000103c4;
      pfVar3[2] = in_register_000103f8 - in_register_000103c8;
      pfVar3[3] = in_vr63 - in_vr60;
      altv207_13(in_vs32,in_vs62);
      puVar4 = (undefined4 *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
      *puVar4 = in_register_000103a0;
      puVar4[1] = in_register_000103a4;
      puVar4[2] = in_register_000103a8;
      puVar4[3] = in_vr58;
      *(int *)(iVar2 + 0xc) = iVar16 + 1;
      auVar21 = altv207_13(in_vs32,in_vs62);
      fVar27 = auVar28._0_4_;
      fVar29 = auVar28._4_4_;
      fVar30 = auVar28._8_4_;
      fVar1 = fVar27 * fVar27 + fVar29 * fVar29 + fVar30 * fVar30;
      fVar23 = auVar32._0_4_;
      fVar24 = auVar32._4_4_;
      fVar25 = auVar32._8_4_;
      fVar26 = auVar32._12_4_;
      auVar18 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,in_vs43,in_vs32);
      auVar19 = vectorMultiplyAddFloatingPoint(in_vs45,auVar18,in_vs45);
      auVar18 = vectorConditionalSelect(auVar19,in_vs42,in_vs40);
      pfVar3 = (float *)((int)auStack_80 + in_r0 & 0xfffffff0);
      *pfVar3 = fVar1 * fVar23;
      pfVar3[1] = fVar1 * fVar24;
      pfVar3[2] = fVar1 * fVar25;
      pfVar3[3] = fVar1 * fVar26;
      *(undefined4 *)(iVar2 + 8) = auStack_80[0];
      auVar21 = altv207_13(in_vs32,auVar21);
      pfVar3 = (float *)((uint)(auStack_a0 + in_r0) & 0xfffffff0);
      *pfVar3 = in_register_000103f0 - in_register_00010380;
      pfVar3[1] = in_register_000103f4 - in_register_00010384;
      pfVar3[2] = in_register_000103f8 - in_register_00010388;
      pfVar3[3] = in_vr63 - in_vr56;
      *(int *)(iVar2 + 0x14) = iVar16 + 2;
      altv207_13(in_vs32,in_vs57);
      puVar4 = (undefined4 *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
      *puVar4 = in_register_00010360;
      puVar4[1] = in_register_00010364;
      puVar4[2] = in_register_00010368;
      puVar4[3] = in_vr54;
      altv207_13(in_vs32,in_vs62);
      fVar1 = fVar27 * fVar27 + fVar29 * fVar29 + fVar30 * fVar30;
      auVar18 = vectorNegativeMultiplySubtractFloatingPoint(auVar18,in_vs43,in_vs32);
      auVar19 = vectorMultiplyAddFloatingPoint(auVar19,auVar18,auVar19);
      auVar18 = vectorConditionalSelect(auVar19,in_vs42,in_vs40);
      pfVar3 = (float *)((int)auStack_80 + in_r0 & 0xfffffff0);
      *pfVar3 = fVar1 * fVar23;
      pfVar3[1] = fVar1 * fVar24;
      pfVar3[2] = fVar1 * fVar25;
      pfVar3[3] = fVar1 * fVar26;
      *(undefined4 *)(iVar2 + 0x10) = auStack_80[0];
      altv207_13(in_vs32,auVar22);
      pfVar3 = (float *)((uint)(auStack_a0 + in_r0) & 0xfffffff0);
      *pfVar3 = in_register_000103f0 - in_register_00010340;
      pfVar3[1] = in_register_000103f4 - in_register_00010344;
      pfVar3[2] = in_register_000103f8 - in_register_00010348;
      pfVar3[3] = in_vr63 - in_vr52;
      altv207_13(in_vs32,auVar20);
      puVar4 = (undefined4 *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
      *puVar4 = in_register_00010320;
      puVar4[1] = in_register_00010324;
      puVar4[2] = in_register_00010328;
      puVar4[3] = in_vr50;
      *(int *)(iVar2 + 0x1c) = iVar16 + 3;
      uVar13 = uVar13 + 4;
      altv207_13(in_vs32,in_vs51);
      fVar1 = fVar27 * fVar27 + fVar29 * fVar29 + fVar30 * fVar30;
      auVar18 = vectorNegativeMultiplySubtractFloatingPoint(auVar18,in_vs43,in_vs32);
      auVar19 = vectorMultiplyAddFloatingPoint(auVar19,auVar18,auVar19);
      in_vs44 = vectorConditionalSelect(auVar19,in_vs42,in_vs40);
      pfVar3 = (float *)((int)auStack_80 + in_r0 & 0xfffffff0);
      *pfVar3 = fVar1 * fVar23;
      pfVar3[1] = fVar1 * fVar24;
      pfVar3[2] = fVar1 * fVar25;
      pfVar3[3] = fVar1 * fVar26;
      *(undefined4 *)(iVar2 + 0x18) = auStack_80[0];
      altv207_13(in_vs32,in_vs62);
      pfVar3 = (float *)((uint)(auStack_a0 + in_r0) & 0xfffffff0);
      *pfVar3 = in_register_000103f0 - in_register_00010300;
      pfVar3[1] = in_register_000103f4 - in_register_00010304;
      pfVar3[2] = in_register_000103f8 - in_register_00010308;
      pfVar3[3] = in_vr63 - in_vr48;
      altv207_13(in_vs32,in_vs59);
      puVar4 = (undefined4 *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
      *puVar4 = in_register_000102e0;
      puVar4[1] = in_register_000102e4;
      puVar4[2] = in_register_000102e8;
      puVar4[3] = in_vr46;
      altv207_13(in_vs32,auVar21);
      fVar1 = fVar27 * fVar27 + fVar29 * fVar29 + fVar30 * fVar30;
      in_vs40 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,in_vs42,in_vs32);
      in_vs45 = vectorMultiplyAddFloatingPoint(auVar19,in_vs40,auVar19);
      in_vs43 = vectorConditionalSelect(in_vs45,in_vs44,auVar18);
      pfVar3 = (float *)((int)auStack_80 + in_r0 & 0xfffffff0);
      *pfVar3 = fVar1 * fVar23;
      pfVar3[1] = fVar1 * fVar24;
      pfVar3[2] = fVar1 * fVar25;
      pfVar3[3] = fVar1 * fVar26;
      lVar9 = lVar9 + 0x20;
      *(undefined4 *)lVar9 = auStack_80[0];
      uStack_94 = param_3;
    } while ((int)uVar13 < iVar8 + -3);
  }
  if ((int)uVar13 < iVar8) {
    auVar32 = vectorSplatImmediateSignedWord128(1);
    vectorSplatImmediateSignedWord128(0);
    lVar9 = (uVar13 & 0x1fffffff) * 8 + param_4 + -4;
    vectorConvertFromSignedFixedPoint128(auVar32,1);
    lVar10 = uVar7 - uVar13;
    do {
      *(int *)((int)lVar9 + 4) = (int)uVar13;
      auVar32 = altv207_13(in_vs32,in_vs36);
      pfVar3 = (float *)((uint)(auStack_a0 + in_r0) & 0xfffffff0);
      *pfVar3 = in_register_000103f0 - in_register_000102b0;
      pfVar3[1] = in_register_000103f4 - in_register_000102b4;
      pfVar3[2] = in_register_000103f8 - in_register_000102b8;
      pfVar3[3] = in_vr63 - in_vr43;
      lVar10 = lVar10 + -1;
      uVar13 = uVar13 + 1;
      auVar28 = altv207_13(in_vs32,auVar22);
      puVar4 = (undefined4 *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
      *puVar4 = in_register_00010290;
      puVar4[1] = in_register_00010294;
      puVar4[2] = in_register_00010298;
      puVar4[3] = in_vr41;
      altv207_13(in_vs32,in_vs59);
      fVar1 = auVar31._0_4_ * auVar31._0_4_ + auVar31._4_4_ * auVar31._4_4_ +
              auVar31._8_4_ * auVar31._8_4_;
      auVar32 = vectorNegativeMultiplySubtractFloatingPoint(auVar32,in_vs44,in_vs42);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,auVar32,in_vs32);
      in_vs44 = vectorConditionalSelect(in_vs32,in_vs45,auVar28);
      pfVar3 = (float *)((int)auStack_80 + in_r0 & 0xfffffff0);
      *pfVar3 = (1.0 / SQRT(fVar1)) * (1.0 / SQRT(fVar1));
      pfVar3[1] = (1.0 / SQRT(fVar1)) * (1.0 / SQRT(fVar1));
      pfVar3[2] = (1.0 / SQRT(fVar1)) * (1.0 / SQRT(fVar1));
      pfVar3[3] = (1.0 / SQRT(fVar1)) * (1.0 / SQRT(fVar1));
      lVar9 = lVar9 + 8;
      *(undefined4 *)lVar9 = auStack_80[0];
      uStack_94 = param_3;
    } while (lVar10 != 0);
  }
  lVar9 = uVar7 - 1;
  if (0 < (int)lVar9) {
    uVar13 = 1;
    lVar10 = lVar9;
    lVar12 = param_4;
    do {
      if ((int)uVar13 < iVar8) {
        puVar6 = (undefined8 *)lVar12;
        uVar11 = uVar13;
        if (3 < (int)lVar9) {
          lVar14 = lVar12 + 0x10;
          do {
            puVar5 = (undefined8 *)lVar14;
            if (*(float *)((int)puVar5 + -4) < *(float *)((int)puVar6 + 4)) {
              uVar17 = *puVar6;
              *(undefined4 *)puVar6 = *(undefined4 *)(puVar5 + -1);
              *(undefined4 *)((int)puVar6 + 4) = *(undefined4 *)((int)puVar5 + -4);
              puVar5[-1] = uVar17;
            }
            if (*(float *)((int)puVar5 + 4) < *(float *)((int)puVar6 + 4)) {
              uVar17 = *puVar6;
              *(undefined4 *)puVar6 = *(undefined4 *)puVar5;
              *(undefined4 *)((int)puVar6 + 4) = *(undefined4 *)((int)puVar5 + 4);
              *puVar5 = uVar17;
            }
            if (*(float *)((int)puVar5 + 0xc) < *(float *)((int)puVar6 + 4)) {
              uVar17 = *puVar6;
              *(undefined4 *)puVar6 = *(undefined4 *)(puVar5 + 1);
              *(undefined4 *)((int)puVar6 + 4) = *(undefined4 *)((int)puVar5 + 0xc);
              puVar5[1] = uVar17;
            }
            if (*(float *)((int)puVar5 + 0x14) < *(float *)((int)puVar6 + 4)) {
              uVar17 = *puVar6;
              *(undefined4 *)puVar6 = *(undefined4 *)(puVar5 + 2);
              *(undefined4 *)((int)puVar6 + 4) = *(undefined4 *)((int)puVar5 + 0x14);
              puVar5[2] = uVar17;
            }
            uVar11 = uVar11 + 4;
            lVar14 = lVar14 + 0x20;
          } while ((int)uVar11 < iVar8 + -3);
        }
        if ((int)uVar11 < iVar8) {
          lVar14 = uVar7 - uVar11;
          lVar15 = (uVar11 & 0x1fffffff) * 8 + param_4;
          do {
            puVar5 = (undefined8 *)lVar15;
            if (*(float *)((int)puVar5 + 4) < *(float *)((int)puVar6 + 4)) {
              uVar17 = *puVar6;
              *puVar6 = *puVar5;
              *puVar5 = uVar17;
            }
            lVar15 = lVar15 + 8;
            lVar14 = lVar14 + -1;
          } while (lVar14 != 0);
        }
      }
      lVar10 = lVar10 + -1;
      lVar9 = lVar9 + -1;
      uVar13 = uVar13 + 1;
      lVar12 = lVar12 + 8;
    } while (lVar10 != 0);
  }
  FUN_82efc934(*(undefined4 *)param_4);
  return;
}

