// rea decompile_all
// name: FUN_82cb97c0
// address: 0x82cb97c0
// body: available
// range: 0x82cb97c0-0x82cb9aef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ccf8853d90cae5ebd958ffe6c3463930b1e15c02fff87796222b68db1cc9680
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_gesture_probe/seeds.tsv (sha256 dbd0ce61646c9d40f719b9bc303ca92ea289161b9161aad27ac56e4ec6bb279e: 34 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 33 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82cb97c0(undefined8 param_1,undefined8 param_2)

{
  int *piVar1;
  float *pfVar2;
  float fVar3;
  int in_r0;
  undefined4 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  double dVar10;
  double dVar11;
  undefined1 auVar12 [16];
  undefined1 auVar13 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs37 [16];
  undefined1 auVar14 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar15 [16];
  undefined1 in_vs61 [16];
  float in_register_000100d0;
  float in_register_000100d4;
  float in_register_000100d8;
  float in_vr13;
  undefined4 in_register_00010370;
  undefined4 in_register_00010374;
  undefined4 in_register_00010378;
  undefined4 in_vr55;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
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
  undefined1 auVar16 [16];
  undefined8 local_100 [2];
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined8 local_b8;
  undefined1 local_a0 [8];
  undefined8 local_98;
  undefined4 auStack_90 [36];
  
  puVar4 = (undefined4 *)FUN_82efc904();
  *puVar4 = 0;
  auVar16 = vectorSplatImmediateSignedWord128(0);
  puVar4[1] = 0;
  puVar4[2] = 0;
  puVar4[5] = 0;
  puVar4[6] = 0;
  dVar11 = 0.0;
  puVar4[8] = 8;
  puVar4[4] = 0;
  puVar4[9] = 1;
  puVar4[7] = 0;
  puVar4[3] = 0xffffffff;
  puVar4[0xb] = 0xffffffff;
  vectorUnpackD3D128(auVar16,4);
  puVar4[10] = 0;
  puVar4[0xc] = 0;
  puVar4[0xd] = 0;
  puVar4[0xf] = 0xffffffff;
  puVar4[0x10] = 0xffffffff;
  puVar4[0x11] = 0xffffffff;
  puVar4[0xe] = 0;
  auVar12 = vectorReciprocalEstimateFloatingPoint(in_vs43);
  puVar4[0x12] = 0;
  puVar4[0x13] = 0;
  piVar1 = (int *)param_2;
  iVar5 = piVar1[0x1d46];
  altv207_13(in_vs61,in_vs35);
  local_98 = *(undefined8 *)(piVar1[0x1d47] + 0x58);
  auVar14 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar12,in_vs41);
  uVar8 = *(undefined8 *)(iVar5 + 0x58);
  uVar9 = *(undefined8 *)(iVar5 + 0x50);
  auVar13 = vectorMultiplyAddFloatingPoint(auVar12,auVar14,auVar12);
  altv207_13(auVar13,in_vs37);
  altv207_13(auVar13,auVar14);
  auVar15 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar13,in_vs41);
  pfVar2 = (float *)((int)local_100 + in_r0 & 0xfffffff0);
  *pfVar2 = in_register_000103b0 + in_register_000103c0;
  pfVar2[1] = in_register_000103b4 + in_register_000103c4;
  pfVar2[2] = in_register_000103b8 + in_register_000103c8;
  pfVar2[3] = in_vr59 + in_vr60;
  auVar14 = vectorCompareEqualToFloatingPoint(auVar13,auVar13);
  fVar3 = (float)((ulonglong)uVar8 >> 0x20);
  altv207_13(auVar13,in_vs35);
  auVar13 = vectorMultiplyAddFloatingPoint(auVar13,auVar15,auVar13);
  vectorConditionalSelect(auVar12,auVar13,auVar14);
  auVar12._8_8_ = auVar16._8_8_;
  auVar12._4_4_ = in_register_00010394 * in_register_000100d4;
  auVar12._0_4_ = in_register_00010390 * in_register_000100d0;
  auVar15._0_8_ = auVar12._0_8_;
  auVar15._8_4_ = in_register_00010398 * in_register_000100d8;
  auVar15._12_4_ = in_vr57 * in_vr13;
  *(undefined1 (*) [16])((uint)(local_a0 + in_r0) & 0xfffffff0) = auVar15;
  pfVar2 = (float *)(in_r0 + (int)local_100 & 0xfffffff0);
  *pfVar2 = in_register_00010390 * in_register_000100d0 - in_register_000103d0;
  pfVar2[1] = in_register_00010394 * in_register_000100d4 - in_register_000103d4;
  pfVar2[2] = in_register_00010398 * in_register_000100d8 - in_register_000103d8;
  pfVar2[3] = in_vr57 * in_vr13 - in_vr61;
  local_100[1] = CONCAT44(fVar3,local_98._4_4_);
  altv207_13(auVar13,auVar14);
  puVar6 = (undefined4 *)(in_r0 + (int)local_100 & 0xfffffff0);
  *puVar6 = in_register_00010370;
  puVar6[1] = in_register_00010374;
  puVar6[2] = in_register_00010378;
  puVar6[3] = in_vr55;
  local_100[0]._0_4_ = (float)((ulonglong)uVar9 >> 0x20);
  dVar10 = (double)local_100[0]._0_4_;
  local_100[0] = uVar9;
  dVar10 = (double)FUN_82efda48(dVar10,-(double)fVar3,local_100,local_100,local_100,local_98,
                                local_100,local_100,local_100,iVar5 + 0x50);
  dVar10 = (double)func_0x827a47f8((double)((float)dVar10 - (float)piVar1[0xf6f]));
  iVar5 = (**(code **)(*piVar1 + 0x17c))(param_2);
  if (iVar5 != 0) {
    dVar10 = -dVar10;
  }
  if (ABS(dVar10) < 0.5235987901687622) {
    return puVar4;
  }
  local_f0 = 0x7a219;
  local_ec = 0x7a21a;
  local_e8 = 0x7a21b;
  local_e4 = 0x7a21c;
  local_e0 = 0x7a21d;
  local_dc = 0x7a21e;
  local_d8 = 0x7a21f;
  local_d4 = 0x7a220;
  local_c8 = 0;
  local_c0 = 0;
  local_b8 = 0;
  if (dVar10 <= dVar11) {
    if (dVar10 <= -1.1780972480773926) {
      uVar7 = local_dc;
      if (dVar10 <= -1.9634954929351807) {
        uVar7 = 0x7a21f;
        if (dVar10 <= -2.7488937377929688) {
          uVar7 = 0x7a220;
        }
        func_0x82b7fe00(auStack_90,puVar4,uVar7);
        iVar5 = piVar1[0x1d5a];
        uVar7 = local_dc;
        goto joined_r0x82cb9a68;
      }
    }
    else {
      uVar7 = 0x7a21d;
    }
  }
  else {
    if (dVar10 < 1.1780972480773926) {
      uVar7 = 0x7a219;
      puVar6 = &local_f0;
      goto LAB_82cb9ad4;
    }
    if (dVar10 < 1.9634954929351807) {
      uVar7 = 0x7a21a;
      puVar6 = &local_f0;
      goto LAB_82cb9ad4;
    }
    if (dVar10 < 2.7488937377929688) {
      func_0x82b7fe00(auStack_90,puVar4,0x7a21b);
      iVar5 = piVar1[0x1d5a];
      uVar7 = local_ec;
    }
    else {
      func_0x82b7fe00(auStack_90,puVar4,0x7a21c);
      iVar5 = piVar1[0x1d5a];
      uVar7 = local_ec;
    }
joined_r0x82cb9a68:
    if (iVar5 < 1) {
      return puVar4;
    }
  }
  puVar6 = auStack_90;
LAB_82cb9ad4:
  func_0x82b7fe00(puVar6,puVar4,uVar7);
  return puVar4;
}

