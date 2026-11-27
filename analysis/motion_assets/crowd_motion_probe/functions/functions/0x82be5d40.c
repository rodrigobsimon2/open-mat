// rea decompile_all
// name: FUN_82be5d40
// address: 0x82be5d40
// body: available
// range: 0x82be5d40-0x82be60fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be5d40(undefined8 param_1,undefined8 param_2)

{
  int *piVar1;
  code *pcVar2;
  float fVar3;
  undefined4 *puVar4;
  float *pfVar5;
  undefined8 in_r0;
  int iVar6;
  int iVar7;
  float *pfVar8;
  undefined4 *puVar9;
  int iVar10;
  undefined1 *puVar11;
  undefined4 *puVar12;
  int iVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  undefined8 uVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  undefined1 in_vs32 [16];
  undefined1 in_vs34 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar25 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar26 [16];
  undefined1 in_vs51 [16];
  undefined1 in_vs52 [16];
  undefined1 in_vs55 [16];
  undefined1 in_vs56 [16];
  undefined1 auVar27 [16];
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined1 in_vr63 [16];
  float local_1d0;
  float local_1cc;
  int local_1c8 [6];
  undefined1 auStack_1b0 [8];
  float local_1a8;
  undefined1 auStack_190 [12];
  undefined4 local_184;
  float local_180 [4];
  undefined1 auStack_170 [16];
  undefined1 auStack_160 [16];
  undefined1 auStack_150 [16];
  undefined1 auStack_140 [60];
  undefined4 local_104;
  
  FUN_82efc8e4();
  iVar6 = FUN_82efd1a0();
  local_1c8[2] = 0x15;
  local_1c8[1] = 5;
  local_1c8[3] = 0x16;
  dVar20 = 0.30000001192092896;
  dVar19 = 0.699999988079071;
  uVar21 = 0x4000000000000000;
  dVar22 = 0.0833333358168602;
  dVar23 = 0.06666667014360428;
  dVar18 = 0.125;
  local_1c8[0] = 4;
  dVar24 = 1.0;
  dVar16 = 15.0;
  pfVar8 = (float *)(iVar6 + 0xd40c);
  dVar17 = 12.0;
  iVar10 = 0;
  do {
    iVar7 = (*(int *)((int)local_1c8 + iVar10) + 0x34fc) * 4;
    puVar9 = (undefined4 *)(iVar7 + iVar6);
    iVar7 = *(int *)(iVar7 + iVar6);
    if ((iVar7 != 0) && (*(int *)(iVar7 + 8) != 0)) {
      iVar13 = 0;
      puVar11 = auStack_140;
      puVar12 = (undefined4 *)(*(int *)(iVar7 + 0xc) + 0x14);
      do {
        iVar7 = func_0x82be2c50(iVar6,*puVar12);
        if ((iVar7 < 0) || (iVar7 = *(int *)((iVar7 + 0x45) * 4 + iVar6), iVar7 < 0)) {
          if (iVar13 < 2) goto LAB_82be60d8;
          break;
        }
        if ((*(uint *)(iVar7 * 4 + *(int *)((int)param_2 + 0x1c)) & 2) != 0) {
          func_0x8262c118(param_2);
        }
        altv207_13(in_vs32,in_vs43);
        iVar7 = (int)in_r0;
        *(undefined1 (*) [16])((uint)(auStack_170 + iVar7) & 0xfffffff0) = in_vr63;
        altv207_13(in_vs43,in_vs55);
        puVar4 = (undefined4 *)((uint)(auStack_160 + iVar7) & 0xfffffff0);
        *puVar4 = in_register_000103e0;
        puVar4[1] = in_register_000103e4;
        puVar4[2] = in_register_000103e8;
        puVar4[3] = in_vr62;
        altv207_13(in_vs43,in_vs56);
        puVar4 = (undefined4 *)((uint)(auStack_150 + iVar7) & 0xfffffff0);
        *puVar4 = in_register_000103d0;
        puVar4[1] = in_register_000103d4;
        puVar4[2] = in_register_000103d8;
        puVar4[3] = in_vr61;
        func_0x824b47d8(auStack_170,puVar11);
        iVar13 = iVar13 + 1;
        puVar12 = puVar12 + 1;
        puVar11 = puVar11 + 0x40;
      } while (iVar13 < 2);
      piVar1 = (int *)*puVar9;
      altv207_13(in_vs32,in_vs43);
      altv207_13(in_vs32,in_vs42);
      pcVar2 = *(code **)(*piVar1 + 0x28);
      pfVar5 = (float *)((uint)(auStack_190 + (int)in_r0) & 0xfffffff0);
      *pfVar5 = in_register_000103b0 - in_register_000103c0;
      pfVar5[1] = in_register_000103b4 - in_register_000103c4;
      pfVar5[2] = in_register_000103b8 - in_register_000103c8;
      pfVar5[3] = in_vr59 - in_vr60;
      local_184 = local_104;
      (*pcVar2)(piVar1,auStack_1b0);
      auVar27 = vectorSplatImmediateSignedWord128(1);
      auVar27 = vectorConvertFromSignedFixedPoint128(auVar27,1);
      altv207_13(in_vs32,in_vs38);
      fVar3 = in_vr63._0_4_ * in_vr63._0_4_ + in_vr63._4_4_ * in_vr63._4_4_ +
              in_vr63._8_4_ * in_vr63._8_4_;
      in_vr63 = vectorSplatImmediateSignedWord128(0);
      iVar7 = *(int *)((int)local_1c8 + iVar10 + 8);
      in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
      in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
      pfVar5 = (float *)((int)local_180 + (int)in_r0 & 0xfffffff0);
      *pfVar5 = fVar3 * auVar27._0_4_;
      pfVar5[1] = fVar3 * auVar27._4_4_;
      pfVar5[2] = fVar3 * auVar27._8_4_;
      pfVar5[3] = fVar3 * auVar27._12_4_;
      local_1a8 = local_180[0];
      if (((iVar7 < 0) || (0x1a < iVar7)) ||
         (iVar7 = *(int *)((iVar7 + 0x45) * 4 + iVar6), iVar7 == -1)) {
LAB_82be5fb4:
        iVar7 = 0;
      }
      else {
        iVar7 = *(int *)(*(int *)(*(int *)(iVar6 + 0xc) + 0x20) + iVar7 * 4);
        if (iVar7 < 0) goto LAB_82be5fb4;
        iVar7 = *(int *)(iVar7 * 4 + *(int *)(*(int *)(iVar6 + 0xc) + 8));
      }
      if (iVar7 == 0) {
LAB_82be605c:
        dVar14 = (double)*pfVar8;
        if (dVar24 <= dVar14) {
          *pfVar8 = (float)dVar24;
        }
        else {
          local_1a8 = (float)((double)(float)(dVar24 - dVar14) * dVar18 + dVar14);
          *pfVar8 = local_1a8;
          local_1a8 = local_1a8 * local_180[0];
        }
      }
      else {
        in_vs55 = altv207_13(in_vs43,in_vs51);
        altv207_13(in_vs43,in_vs52);
        auVar27 = vectorNegativeMultiplySubtractFloatingPoint(in_vs36,in_vs39,in_vs32);
        in_vs41 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,in_vs37,in_vs32);
        auVar26 = vectorMultiplyAddFloatingPoint(in_vs45,auVar27,in_vs45);
        auVar25 = vectorMultiplyAddFloatingPoint(in_vs44,in_vs41,in_vs44);
        in_vs38 = vectorNegativeMultiplySubtractFloatingPoint(in_vs36,in_vs39,in_vs32);
        auVar27 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,in_vs41,in_vs32);
        auVar26 = vectorMultiplyAddFloatingPoint(auVar26,in_vs38,auVar26);
        in_vs32 = vectorMultiplyAddFloatingPoint(auVar25,auVar27,auVar25);
        in_vs44 = vectorConditionalSelect(auVar26,in_vs42,in_vs34);
        in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs35);
        in_vs51 = altv300_30(in_vs32,in_vs43);
        altv300_30(in_vs32,in_vs42);
        if (((double)local_1d0 <= dVar17) && ((double)local_1cc <= dVar16)) goto LAB_82be605c;
        dVar15 = (double)(float)(dVar24 / (double)(float)((double)local_1cc * dVar23 +
                                                         (double)(float)((double)local_1d0 * dVar22)
                                                         ));
        dVar14 = (double)func_0x82efefa8(dVar15,uVar21);
        fVar3 = (float)((double)(float)((double)(float)(dVar24 - (double)(float)dVar14) * dVar15 +
                                       (double)(float)dVar14) * dVar20 + dVar19);
        *pfVar8 = fVar3;
        local_1a8 = fVar3 * local_1a8;
      }
      piVar1 = (int *)*puVar9;
      (**(code **)(*piVar1 + 0x24))(piVar1,auStack_1b0);
    }
LAB_82be60d8:
    iVar10 = iVar10 + 4;
    pfVar8 = pfVar8 + 1;
    if (7 < iVar10) {
      FUN_82efd1ec();
      return;
    }
  } while( true );
}

