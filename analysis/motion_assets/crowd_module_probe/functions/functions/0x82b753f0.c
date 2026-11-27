// rea decompile_all
// name: FUN_82b753f0
// address: 0x82b753f0
// body: available
// range: 0x82b753f0-0x82b75767 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

int * FUN_82b753f0(undefined8 param_1,undefined8 *param_2)

{
  int *piVar1;
  float fVar2;
  float *pfVar3;
  undefined4 *puVar4;
  undefined8 *puVar5;
  int in_r0;
  int iVar6;
  int *piVar7;
  int iVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  double dVar11;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 auVar12 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs63 [16];
  float in_register_000100d0;
  float in_register_000100d4;
  float in_register_000100d8;
  float in_vr13;
  undefined4 in_register_00010250;
  undefined4 in_register_00010254;
  undefined4 in_register_00010258;
  undefined4 in_vr37;
  float in_register_00010270;
  float in_register_00010274;
  float in_register_00010278;
  float in_vr39;
  float in_register_00010280;
  float in_register_00010284;
  float in_register_00010288;
  float in_vr40;
  undefined4 in_register_000102b0;
  undefined4 in_register_000102b4;
  undefined4 in_register_000102b8;
  undefined4 in_vr43;
  float in_register_000102d0;
  float in_register_000102d4;
  float in_register_000102d8;
  float in_vr45;
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  float in_vr47;
  float in_register_00010310;
  undefined1 auVar13 [16];
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  undefined1 auVar14 [12];
  undefined1 in_vr62 [16];
  undefined1 in_vr63 [16];
  undefined1 auVar15 [16];
  int local_50 [2];
  undefined8 local_48;
  undefined8 local_40 [8];
  
  iVar6 = FUN_82efc90c();
  uVar9 = in_vr63._8_8_;
  auVar14 = in_vr62._0_12_;
  dVar11 = 1.0;
  *(undefined4 *)(param_2 + 1) = 0;
  *(undefined4 *)((int)param_2 + 4) = 0;
  *(undefined4 *)param_2 = 0;
  *(undefined4 *)((int)param_2 + 0xc) = 0x3f800000;
  piVar7 = *(int **)(iVar6 + 0x43960);
  if (piVar7 == (int *)0x0) {
    piVar7 = (int *)0x0;
    auVar12 = in_vs42;
    if (DAT_83574a08 != 0) {
      piVar7 = (int *)func_0x822ca7e0();
      uVar9 = in_vr63._8_8_;
      auVar14 = in_vr62._0_12_;
      auVar12 = in_vs42;
      if (piVar7 == (int *)0x0) {
        piVar7 = *(int **)(DAT_83574a08 + 0x17c);
        piVar1 = *(int **)(DAT_83574a08 + 0x180);
        if ((piVar7 != (int *)0x0) && (piVar1 != (int *)0x0)) {
          iVar8 = (**(code **)(*piVar7 + 8))(piVar7,0xffffffffffffffff);
          local_48 = *(undefined8 *)(iVar8 + 0x38);
          piVar7 = (int *)(**(code **)(*piVar1 + 8))(piVar1,0xffffffffffffffff);
          local_40[0] = *(undefined8 *)(piVar7 + 0xc);
          uVar10 = *(undefined8 *)(piVar7 + 0xe);
          auVar13 = vectorSplatImmediateSignedWord128(0);
          uVar9 = auVar13._8_8_;
          altv207_13(in_vs32,in_vs40);
          auVar12 = vectorReciprocalEstimateFloatingPoint(in_vs43);
          altv207_13(auVar12,in_vs38);
          auVar13 = vectorUnpackD3D128(auVar13,4);
          auVar14 = auVar13._0_12_;
          pfVar3 = (float *)((int)local_50 + in_r0 & 0xfffffff0);
          *pfVar3 = in_register_000103d0 + in_register_000103c0;
          pfVar3[1] = in_register_000103d4 + in_register_000103c4;
          pfVar3[2] = in_register_000103d8 + in_register_000103c8;
          pfVar3[3] = in_vr61 + in_vr60;
          altv207_13(auVar12,in_vs42);
          puVar4 = (undefined4 *)((int)local_40 + in_r0 & 0xfffffff0);
          *puVar4 = in_register_000103a0;
          puVar4[1] = in_register_000103a4;
          puVar4[2] = in_register_000103a8;
          puVar4[3] = in_vr58;
          auVar13 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar12,in_vs41);
          *param_2 = local_40[0];
          auVar13 = vectorMultiplyAddFloatingPoint(auVar12,auVar13,auVar12);
          param_2[1] = uVar10;
          altv207_13(auVar13,in_vs63);
          in_vs44 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar13,in_vs41);
          in_vs40 = vectorCompareEqualToFloatingPoint(auVar13,auVar13);
          in_vs32 = vectorMultiplyAddFloatingPoint(auVar13,in_vs44,auVar13);
          in_vs45 = vectorConditionalSelect(auVar12,in_vs32,in_vs40);
          pfVar3 = (float *)(in_r0 + (int)param_2 & 0xfffffff0);
          *pfVar3 = in_register_00010390 * in_register_000100d0;
          pfVar3[1] = in_register_00010394 * in_register_000100d4;
          pfVar3[2] = in_register_00010398 * in_register_000100d8;
          pfVar3[3] = in_vr57 * in_vr13;
        }
      }
    }
  }
  else {
    piVar7 = (int *)(**(code **)(*piVar7 + 8))(piVar7,1);
    uVar9 = in_vr63._8_8_;
    auVar14 = in_vr62._0_12_;
    *param_2 = *(undefined8 *)(piVar7 + 0xc);
    param_2[1] = *(undefined8 *)(piVar7 + 0xe);
    auVar12 = in_vs42;
  }
  if (*(int *)(iVar6 + 0x168) == 0) {
    puVar5 = (undefined8 *)(iVar6 + 0x43950);
    piVar7 = (int *)0x82000000;
    altv207_13(in_vs32,in_vs43);
    altv207_13(in_vs32,in_vs40);
    pfVar3 = (float *)((int)local_50 + in_r0 & 0xfffffff0);
    *pfVar3 = in_register_00010370 - in_register_00010360;
    pfVar3[1] = in_register_00010374 - in_register_00010364;
    pfVar3[2] = in_register_00010378 - in_register_00010368;
    pfVar3[3] = in_vr55 - in_vr54;
    altv207_13(in_vs32,in_vs37);
    fVar2 = auVar14._0_4_ * auVar14._0_4_ + auVar14._4_4_ * auVar14._4_4_ +
            auVar14._8_4_ * auVar14._8_4_;
    auVar13._4_4_ = fVar2;
    auVar13._8_8_ = uVar9;
    auVar13._0_4_ = fVar2;
    auVar15._0_8_ = auVar13._0_8_;
    auVar15._8_4_ = fVar2;
    auVar15._12_4_ = fVar2;
    *(undefined1 (*) [16])((int)local_40 + in_r0 & 0xfffffff0) = auVar15;
    if ((double)local_40[0]._0_4_ <= 16.0) {
      if (dVar11 < (double)local_40[0]._0_4_) {
        auVar13 = vectorSplatImmediateSignedWord128(1);
        vectorSplatImmediateSignedWord128(0);
        altv207_13(in_vs32,in_vs43);
        vectorConvertFromSignedFixedPoint128(auVar13,1);
        auVar12 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,in_vs44,auVar12);
        auVar12 = vectorMultiplyAddFloatingPoint(in_vs32,auVar12,in_vs32);
        vectorConditionalSelect(auVar12,in_vs45,in_vs41);
        pfVar3 = (float *)((int)local_50 + in_r0 & 0xfffffff0);
        *pfVar3 = (1.0 / SQRT(fVar2)) * (1.0 / SQRT(fVar2));
        pfVar3[1] = (1.0 / SQRT(fVar2)) * (1.0 / SQRT(fVar2));
        pfVar3[2] = (1.0 / SQRT(fVar2)) * (1.0 / SQRT(fVar2));
        pfVar3[3] = (1.0 / SQRT(fVar2)) * (1.0 / SQRT(fVar2));
        auVar13 = altv207_13(auVar12,in_vs41);
        pfVar3 = (float *)((int)local_50 + in_r0 & 0xfffffff0);
        *pfVar3 = in_register_00010280 + in_register_00010270;
        pfVar3[1] = in_register_00010284 + in_register_00010274;
        pfVar3[2] = in_register_00010288 + in_register_00010278;
        pfVar3[3] = in_vr40 + in_vr39;
        altv207_13(auVar12,auVar13);
        puVar4 = (undefined4 *)(in_r0 + (int)puVar5 & 0xfffffff0);
        *puVar4 = in_register_00010250;
        puVar4[1] = in_register_00010254;
        puVar4[2] = in_register_00010258;
        puVar4[3] = in_vr37;
      }
      *param_2 = *puVar5;
      param_2[1] = *(undefined8 *)(iVar6 + 0x43958);
    }
    else {
      auVar13 = vectorSplatImmediateSignedWord128(1);
      vectorSplatImmediateSignedWord128(0);
      vectorConvertFromSignedFixedPoint128(auVar13,1);
      altv300_21(in_vs32,in_vs40);
      auVar12 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,in_vs44,auVar12);
      auVar12 = vectorMultiplyAddFloatingPoint(in_vs32,auVar12,in_vs32);
      vectorConditionalSelect(auVar12,in_vs45,in_vs41);
      pfVar3 = (float *)((int)local_50 + in_r0 & 0xfffffff0);
      *pfVar3 = (1.0 / SQRT(fVar2)) * (1.0 / SQRT(fVar2));
      pfVar3[1] = (1.0 / SQRT(fVar2)) * (1.0 / SQRT(fVar2));
      pfVar3[2] = (1.0 / SQRT(fVar2)) * (1.0 / SQRT(fVar2));
      pfVar3[3] = (1.0 / SQRT(fVar2)) * (1.0 / SQRT(fVar2));
      altv207_13(auVar12,in_vs39);
      pfVar3 = (float *)((int)local_50 + in_r0 & 0xfffffff0);
      *pfVar3 = in_register_000102f0 * in_register_00010310;
      pfVar3[1] = in_register_000102f4 * in_register_00010310;
      pfVar3[2] = in_register_000102f8 * in_register_00010310;
      pfVar3[3] = in_vr47 * in_register_00010310;
      altv207_13(auVar12,in_vs37);
      pfVar3 = (float *)((int)local_50 + in_r0 & 0xfffffff0);
      *pfVar3 = in_register_00010360 + in_register_000102d0;
      pfVar3[1] = in_register_00010364 + in_register_000102d4;
      pfVar3[2] = in_register_00010368 + in_register_000102d8;
      pfVar3[3] = in_vr54 + in_vr45;
      altv207_13(auVar12,in_vs35);
      puVar4 = (undefined4 *)(in_r0 + (int)puVar5 & 0xfffffff0);
      *puVar4 = in_register_000102b0;
      puVar4[1] = in_register_000102b4;
      puVar4[2] = in_register_000102b8;
      puVar4[3] = in_vr43;
      *param_2 = *puVar5;
      param_2[1] = *(undefined8 *)(iVar6 + 0x43958);
      piVar7 = local_50;
    }
  }
  else {
    *(undefined8 *)(iVar6 + 0x43950) = *param_2;
    uVar9 = param_2[1];
    *(int *)(iVar6 + 0x168) = *(int *)(iVar6 + 0x168) + -1;
    *(undefined8 *)(iVar6 + 0x43958) = uVar9;
  }
  return piVar7;
}

