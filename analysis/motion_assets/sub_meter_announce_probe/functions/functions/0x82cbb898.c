// rea decompile_all
// name: FUN_82cbb898
// address: 0x82cbb898
// body: available
// range: 0x82cbb898-0x82cbbcd3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cbb898(void)

{
  undefined4 uVar1;
  float fVar2;
  float fVar3;
  float *pfVar4;
  undefined4 *puVar5;
  int in_r0;
  int iVar6;
  int iVar7;
  undefined8 uVar8;
  ulonglong uVar9;
  int *piVar10;
  bool bVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar15 [16];
  undefined1 auVar16 [16];
  undefined1 auVar17 [16];
  float in_register_000102e0;
  float in_register_000102e4;
  float in_register_000102e8;
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  undefined4 in_register_00010310;
  undefined4 in_register_00010314;
  undefined4 in_register_00010318;
  undefined4 in_vr49;
  undefined4 in_register_00010340;
  undefined4 in_register_00010344;
  undefined4 in_register_00010348;
  undefined4 in_vr52;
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
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  undefined1 auVar18 [16];
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 local_90 [8];
  undefined8 local_88;
  undefined1 local_80 [8];
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  
  iVar6 = FUN_82efc8f8();
  iVar7 = DAT_83574a08;
  piVar10 = (int *)(iVar6 + 0x7518);
  dVar13 = 1.0;
  dVar14 = 0.0;
  local_88 = 0x3f800000;
  local_78 = 0x3f800000;
  if (*(int *)(iVar6 + 0x7518) != 0) {
    local_88 = *(undefined8 *)(*(int *)(iVar6 + 0x7518) + 0x58);
  }
  if (*(int *)(iVar6 + 0x751c) != 0) {
    local_78 = *(undefined8 *)(*(int *)(iVar6 + 0x751c) + 0x58);
  }
  local_70 = *(undefined8 *)(iVar6 + 0x50);
  local_68 = *(undefined8 *)(iVar6 + 0x58);
  uVar1 = *(undefined4 *)(iVar6 + 0x2efc);
  altv207_13(in_vs32,in_vs43);
  altv207_13(in_vs32,in_vs41);
  pfVar4 = (float *)((uint)(local_90 + in_r0) & 0xfffffff0);
  *pfVar4 = in_register_000103f0 + in_register_000103e0;
  pfVar4[1] = in_register_000103f4 + in_register_000103e4;
  pfVar4[2] = in_register_000103f8 + in_register_000103e8;
  pfVar4[3] = in_vr63 + in_vr62;
  iVar7 = func_0x82b7b3a8(iVar7,uVar1,iVar6 + 0x50);
  uVar8 = *(undefined8 *)(iVar7 + 0x1e8);
  auVar18 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  altv207_13(in_vs32,in_vs43);
  local_78._4_4_ = (undefined4)uVar8;
  altv207_13(in_vs32,in_vs41);
  altv207_13(in_vs32,in_vs39);
  altv207_13(in_vs32,in_vs37);
  auVar16 = vectorConvertFromSignedFixedPoint128(auVar18,1);
  pfVar4 = (float *)((uint)(local_90 + in_r0) & 0xfffffff0);
  *pfVar4 = in_register_00010360 - in_register_000103a0 * in_register_00010390;
  pfVar4[1] = in_register_00010364 - in_register_000103a4 * in_register_00010394;
  pfVar4[2] = in_register_00010368 - in_register_000103a8 * in_register_00010398;
  pfVar4[3] = in_vr54 - in_vr58 * in_vr57;
  altv207_13(in_vs32,in_vs40);
  puVar5 = (undefined4 *)((int)&local_70 + in_r0 & 0xfffffff0);
  *puVar5 = in_register_00010340;
  puVar5[1] = in_register_00010344;
  puVar5[2] = in_register_00010348;
  puVar5[3] = in_vr52;
  pfVar4 = (float *)((uint)(local_90 + in_r0) & 0xfffffff0);
  *pfVar4 = in_register_00010380 - in_register_000103a0 * in_register_00010390;
  pfVar4[1] = in_register_00010384 - in_register_000103a4 * in_register_00010394;
  pfVar4[2] = in_register_00010388 - in_register_000103a8 * in_register_00010398;
  pfVar4[3] = in_vr56 - in_vr58 * in_vr57;
  local_88 = CONCAT44((int)((ulonglong)local_88 >> 0x20),local_78._4_4_);
  local_70 = CONCAT44(local_70._0_4_,(float)dVar14);
  altv207_13(in_vs32,in_vs37);
  fVar2 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  altv207_13(in_vs32,in_vs42);
  puVar5 = (undefined4 *)((uint)(local_80 + in_r0) & 0xfffffff0);
  *puVar5 = in_register_00010310;
  puVar5[1] = in_register_00010314;
  puVar5[2] = in_register_00010318;
  puVar5[3] = in_vr49;
  altv207_13(in_vs32,in_vs36);
  fVar3 = in_register_000103e0 * in_register_000103e0 + in_register_000103e4 * in_register_000103e4
          + in_register_000103e8 * in_register_000103e8;
  auVar18 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,in_vs42,in_vs32);
  auVar15 = vectorMultiplyAddFloatingPoint(in_vs45,auVar18,in_vs45);
  auVar18 = vectorNegativeMultiplySubtractFloatingPoint(in_vs41,in_vs43,in_vs32);
  vectorMultiplyAddFloatingPoint(in_vs44,auVar18,in_vs44);
  auVar16._4_4_ = in_register_000103f4 * (1.0 / SQRT(fVar2));
  auVar16._0_4_ = in_register_000103f0 * (1.0 / SQRT(fVar2));
  auVar17._0_8_ = auVar16._0_8_;
  auVar17._8_4_ = in_register_000103f8 * (1.0 / SQRT(fVar2));
  auVar17._12_4_ = in_vr63 * (1.0 / SQRT(fVar2));
  vectorConditionalSelect(auVar18,in_vs40,in_vs36);
  auVar18 = vectorConditionalSelect(auVar15,in_vs39,in_vs38);
  pfVar4 = (float *)((int)&local_70 + in_r0 & 0xfffffff0);
  *pfVar4 = 1.0 / SQRT(fVar3);
  pfVar4[1] = 1.0 / SQRT(fVar3);
  pfVar4[2] = 1.0 / SQRT(fVar3);
  pfVar4[3] = 1.0 / SQRT(fVar3);
  *(undefined1 (*) [16])((uint)(local_80 + in_r0) & 0xfffffff0) = auVar17;
  local_68 = CONCAT44(local_68._0_4_,(float)dVar14);
  local_78 = CONCAT44((int)((ulonglong)uVar8 >> 0x20),(float)dVar14);
  altv207_13(auVar18,in_vs41);
  altv207_13(auVar18,in_vs40);
  fVar2 = in_register_000102f0 * in_register_000102e0 + in_register_000102f4 * in_register_000102e4
          + in_register_000102f8 * in_register_000102e8;
  pfVar4 = (float *)((int)&local_70 + in_r0 & 0xfffffff0);
  *pfVar4 = fVar2;
  pfVar4[1] = fVar2;
  pfVar4[2] = fVar2;
  pfVar4[3] = fVar2;
  bVar11 = dVar14 < (double)local_70._0_4_;
  *(uint *)(iVar6 + 0x7724) = (uint)bVar11;
  *(uint *)(iVar6 + 0x74e4) = (uint)LZCOUNT((uint)bVar11) >> 5;
  dVar12 = (double)((float)(dVar13 - (double)*(float *)(iVar6 + 0x771c)) /
                   *(float *)(iVar6 + 0x7720));
  if (*(int *)(iVar6 + 0x76a8) != 0) {
    uVar9 = 0;
    do {
      iVar7 = *piVar10;
      if (iVar7 != 0) {
        if (*(int *)(*(int *)(iVar7 + 0x6ee4) + 0x334) == 3) {
          uVar8 = func_0x82b9c7e8(iVar7,*(int *)(iVar7 + 0x6ee4) + 0x330);
          iVar7 = func_0x82b97330(iVar7,uVar8);
        }
        else {
          uVar8 = func_0x82b994e8();
          iVar7 = func_0x82b99578(iVar7,uVar8);
        }
        if ((iVar7 == 0) || ((*(short *)(iVar7 + 4) != 0x18 && (*(short *)(iVar7 + 4) != 0x14))))
        break;
      }
      uVar9 = uVar9 + 1;
      piVar10 = piVar10 + 1;
    } while ((uVar9 & 0xffffffff) < 2);
    bVar11 = uVar9 != 2 && bVar11;
  }
  if ((((*(int *)(DAT_83574a08 + 0x3a48) == 0) && (iVar7 = func_0x82b446c0(), iVar7 == 0)) &&
      (*(int *)(DAT_83574a08 + 0x2e8) != 3)) &&
     ((*(int *)(*(int *)(iVar6 + 0x6ee4) + 0x330) != 0x7a236 && (bVar11)))) {
    dVar13 = (double)*(float *)(iVar6 + 0x771c);
    if (dVar13 < (double)*(float *)(iVar6 + 0x7718)) {
      *(float *)(iVar6 + 0x7718) = (float)((double)*(float *)(iVar6 + 0x7718) - dVar12);
    }
    if ((double)*(float *)(iVar6 + 0x7718) < dVar13) {
      *(float *)(iVar6 + 0x7718) = *(float *)(iVar6 + 0x771c);
    }
  }
  else {
    if ((double)*(float *)(iVar6 + 0x7718) < dVar13) {
      *(float *)(iVar6 + 0x7718) = (float)((double)*(float *)(iVar6 + 0x7718) + dVar12);
    }
    if (dVar13 < (double)*(float *)(iVar6 + 0x7718)) {
      *(float *)(iVar6 + 0x7718) = (float)dVar13;
    }
  }
  *(undefined4 *)(iVar6 + 0x16c) = *(undefined4 *)(iVar6 + 0x7718);
  if (*(int *)(iVar6 + 0x694) != 0) {
    *(undefined4 *)(*(int *)(iVar6 + 0x694) + 0x16c) = *(undefined4 *)(iVar6 + 0x7718);
  }
  if (*(int *)(iVar6 + 0x69c) != 0) {
    *(undefined4 *)(*(int *)(iVar6 + 0x69c) + 0x16c) = *(undefined4 *)(iVar6 + 0x7718);
  }
  if (*(int *)(iVar6 + 0x6a0) != 0) {
    *(undefined4 *)(*(int *)(iVar6 + 0x6a0) + 0x16c) = *(undefined4 *)(iVar6 + 0x7718);
  }
  if (*(int *)(iVar6 + 0x6a4) != 0) {
    *(undefined4 *)(*(int *)(iVar6 + 0x6a4) + 0x16c) = *(undefined4 *)(iVar6 + 0x7718);
  }
  if (*(int *)(iVar6 + 0x7540) < 10) {
    *(int *)(iVar6 + 0x7540) = *(int *)(iVar6 + 0x7540) + 1;
  }
  *(undefined4 *)(iVar6 + 0x7a4) = 1;
  if (dVar14 < (double)*(float *)(iVar6 + 0x7718)) {
    *(undefined4 *)(iVar6 + 0xba8) = 1;
    *(undefined4 *)(iVar6 + 0x7a8) = 0;
  }
  else {
    *(undefined4 *)(iVar6 + 0xba8) = 0;
    *(undefined4 *)(iVar6 + 0x7a8) = 1;
  }
  return;
}

