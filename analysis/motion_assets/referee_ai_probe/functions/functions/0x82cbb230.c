// rea decompile_all
// name: FUN_82cbb230
// address: 0x82cbb230
// body: available
// range: 0x82cbb230-0x82cbb6c3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cbb230(undefined8 param_1,double param_2)

{
  int *piVar1;
  float *pfVar2;
  int in_r0;
  int iVar3;
  undefined8 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int in_r6;
  int in_r7;
  ulonglong in_r8;
  uint uVar8;
  uint uVar9;
  double extraout_f1;
  double dVar10;
  double dVar11;
  double dVar12;
  undefined8 uVar13;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 auVar14 [16];
  undefined1 auVar15 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar16 [16];
  float in_register_000100d0;
  float in_register_000100d4;
  float in_register_000100d8;
  float in_vr13;
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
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
  undefined1 auVar17 [16];
  undefined1 local_130 [8];
  undefined8 local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined1 local_110 [8];
  undefined8 local_108;
  undefined8 local_100 [4];
  undefined8 local_e0;
  undefined8 local_d8;
  undefined1 auStack_d0 [16];
  undefined8 local_c0;
  undefined8 local_b8;
  undefined8 local_b0;
  undefined8 local_a8;
  undefined1 auStack_a0 [24];
  undefined8 local_88;
  undefined8 local_78;
  
  FUN_82efc8fc();
  iVar3 = FUN_82efd1b8();
  iVar6 = *(int *)(*(int *)(iVar3 + 0x7518) + 0x6c60);
  iVar7 = *(int *)(*(int *)(iVar3 + 0x751c) + 0x6c60);
  dVar12 = extraout_f1;
  puVar4 = (undefined8 *)FUN_82cb6c88(&local_120);
  piVar1 = *(int **)(iVar3 + 0x7518);
  local_100[1] = puVar4[1];
  local_100[2] = *(undefined8 *)(piVar1 + 0x14);
  local_100[3] = *(undefined8 *)(piVar1 + 0x16);
  iVar5 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[0x16b],*puVar4,piVar1 + 0x14);
  local_e0 = *(undefined8 *)(iVar5 + 0x30);
  piVar1 = *(int **)(iVar3 + 0x7518);
  local_d8 = *(undefined8 *)(iVar5 + 0x38);
  iVar5 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[0x173],iVar5 + 0x30);
  piVar1 = *(int **)(iVar3 + 0x7518);
  local_120 = *(undefined8 *)(iVar5 + 0x30);
  local_118 = *(undefined8 *)(iVar5 + 0x38);
  iVar5 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[0x172]);
  local_128 = *(undefined8 *)(iVar5 + 0x38);
  auVar17 = vectorSplatImmediateSignedWord128(0);
  altv207_13(in_vs32,in_vs40);
  vectorUnpackD3D128(auVar17,4);
  altv207_13(in_vs32,in_vs39);
  auVar17 = vectorReciprocalEstimateFloatingPoint(in_vs43);
  pfVar2 = (float *)((uint)(local_130 + in_r0) & 0xfffffff0);
  *pfVar2 = in_register_000103d0 + in_register_000103e0;
  pfVar2[1] = in_register_000103d4 + in_register_000103e4;
  pfVar2[2] = in_register_000103d8 + in_register_000103e8;
  pfVar2[3] = in_vr61 + in_vr62;
  auVar14 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar17,in_vs41);
  altv207_13(auVar17,in_vs41);
  piVar1 = *(int **)(iVar3 + 0x751c);
  auVar14 = vectorMultiplyAddFloatingPoint(auVar17,auVar14,auVar17);
  auVar16 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar14,in_vs41);
  auVar15 = vectorCompareEqualToFloatingPoint(auVar14,auVar14);
  auVar14 = vectorMultiplyAddFloatingPoint(auVar14,auVar16,auVar14);
  vectorConditionalSelect(auVar17,auVar14,auVar15);
  pfVar2 = (float *)((uint)(auStack_d0 + in_r0) & 0xfffffff0);
  *pfVar2 = in_register_000103b0 * in_register_000100d0;
  pfVar2[1] = in_register_000103b4 * in_register_000100d4;
  pfVar2[2] = in_register_000103b8 * in_register_000100d8;
  pfVar2[3] = in_vr59 * in_vr13;
  local_c0 = *(undefined8 *)(piVar1 + 0x14);
  local_b8 = *(undefined8 *)(piVar1 + 0x16);
  iVar5 = (**(code **)(*piVar1 + 8))
                    (piVar1,piVar1[0x16b],local_c0,piVar1 + 0x14,&local_c0,auStack_d0,local_130);
  local_b0 = *(undefined8 *)(iVar5 + 0x30);
  piVar1 = *(int **)(iVar3 + 0x751c);
  local_a8 = *(undefined8 *)(iVar5 + 0x38);
  iVar5 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[0x173],local_a8,local_b0,iVar5 + 0x30);
  piVar1 = *(int **)(iVar3 + 0x751c);
  local_120 = *(undefined8 *)(iVar5 + 0x30);
  local_118 = *(undefined8 *)(iVar5 + 0x38);
  iVar5 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[0x172]);
  auVar14 = vectorReciprocalEstimateFloatingPoint(in_vs43);
  local_128 = *(undefined8 *)(iVar5 + 0x38);
  iVar5 = iVar6 + 1;
  altv207_13(auVar14,auVar17);
  altv207_13(auVar14,auVar15);
  auVar17 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar14,in_vs41);
  pfVar2 = (float *)((int)&local_120 + in_r0 & 0xfffffff0);
  *pfVar2 = in_register_00010380 + in_register_00010390;
  pfVar2[1] = in_register_00010384 + in_register_00010394;
  pfVar2[2] = in_register_00010388 + in_register_00010398;
  pfVar2[3] = in_vr56 + in_vr57;
  local_118 = CONCAT44(local_118._0_4_,local_128._4_4_);
  altv207_13(auVar14,in_vs35);
  piVar1 = *(int **)(((iVar5 - (iVar6 + (uint)(iVar5 == 0))) + 0x1d46) * 4 + iVar3);
  auVar17 = vectorMultiplyAddFloatingPoint(auVar14,auVar17,auVar14);
  auVar16 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar17,in_vs41);
  auVar15 = vectorCompareEqualToFloatingPoint(auVar17,auVar17);
  auVar17 = vectorMultiplyAddFloatingPoint(auVar17,auVar16,auVar17);
  vectorConditionalSelect(auVar14,auVar17,auVar15);
  pfVar2 = (float *)((uint)(auStack_a0 + in_r0) & 0xfffffff0);
  *pfVar2 = in_register_00010360 * in_register_000100d0;
  pfVar2[1] = in_register_00010364 * in_register_000100d4;
  pfVar2[2] = in_register_00010368 * in_register_000100d8;
  pfVar2[3] = in_vr54 * in_vr13;
  iVar6 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[0x165]);
  iVar5 = iVar7 + 1;
  local_88 = *(undefined8 *)(iVar6 + 0x38);
  piVar1 = *(int **)(((iVar5 - (iVar7 + (uint)(iVar5 == 0))) + 0x1d46) * 4 + iVar3);
  iVar7 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[0x165]);
  iVar6 = DAT_8344ac50;
  local_108 = *(undefined8 *)(iVar3 + 0x58);
  local_78 = *(undefined8 *)(iVar7 + 0x38);
  if (in_r7 == 0) {
    uVar8 = 0;
    puVar4 = local_100;
    uVar13 = 0x4024000000000000;
    do {
      if (((((in_r6 >> (uVar8 & 0x3f) & 1U) != 0) &&
           ((iVar6 == 0 || (iVar7 = func_0x82c06458(uVar13,iVar6,puVar4), iVar7 != 0)))) &&
          (dVar10 = (double)func_0x8279e090(puVar4,local_110), dVar12 <= dVar10)) &&
         (dVar10 < param_2)) {
        uVar13 = 1;
        goto LAB_82cbb6ac;
      }
      uVar8 = uVar8 + 1;
      puVar4 = puVar4 + 2;
    } while ((int)uVar8 < 9);
  }
  else if (in_r7 == 1) {
    uVar8 = 0xffffffff;
    uVar9 = 0;
    puVar4 = local_100;
    dVar10 = 10000000.0;
    uVar13 = 0x4024000000000000;
    do {
      if (((in_r6 >> (uVar9 & 0x3f) & 1U) != 0) &&
         (((iVar6 == 0 || (iVar7 = func_0x82c06458(uVar13,iVar6,puVar4), iVar7 != 0)) &&
          (dVar11 = (double)func_0x8279e090(puVar4,local_110), dVar11 < dVar10)))) {
        dVar10 = dVar11;
        uVar8 = uVar9;
      }
      uVar9 = uVar9 + 1;
      puVar4 = puVar4 + 2;
    } while ((int)uVar9 < 9);
    if (-1 < (int)uVar8) {
      if ((in_r8 & 0xffffffff) != 0) {
        uVar13 = local_100[uVar8 * 2 + 1];
        *(undefined8 *)in_r8 = local_100[uVar8 * 2];
        ((undefined8 *)in_r8)[1] = uVar13;
      }
      if ((dVar12 <= dVar10) && (uVar13 = 1, dVar10 < param_2)) goto LAB_82cbb6ac;
    }
  }
  uVar13 = 0;
LAB_82cbb6ac:
  FUN_82efd204(uVar13);
  return;
}

