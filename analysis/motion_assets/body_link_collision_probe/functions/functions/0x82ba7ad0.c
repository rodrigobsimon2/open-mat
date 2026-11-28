// rea decompile_all
// name: FUN_82ba7ad0
// address: 0x82ba7ad0
// body: available
// range: 0x82ba7ad0-0x82ba7f9f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82ba7d48) */

uint FUN_82ba7ad0(undefined8 param_1,ulonglong param_2)

{
  ushort uVar1;
  uint uVar2;
  int *piVar3;
  int *piVar4;
  float fVar5;
  float *pfVar6;
  bool bVar7;
  bool bVar8;
  int in_r0;
  int *piVar9;
  int iVar10;
  int iVar11;
  undefined8 *puVar12;
  undefined4 *puVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  uint uVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 auVar20 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar21 [16];
  undefined1 auVar22 [16];
  float fVar23;
  float fVar25;
  float fVar26;
  undefined1 auVar24 [16];
  float local_80;
  float local_78;
  undefined8 local_70;
  undefined8 local_68;
  
  piVar9 = (int *)FUN_82efc8f4();
  puVar13 = (undefined4 *)param_2;
  if ((param_2 & 0xffffffff) != 0) {
    *puVar13 = 0;
  }
  if (-1 < (int)DAT_8333a7ec) {
    return DAT_8333a7ec;
  }
  iVar10 = (**(code **)(*piVar9 + 0xbc))(piVar9);
  if (((iVar10 < 0) || (9 < iVar10)) ||
     (piVar4 = *(int **)((iVar10 + 0x5f) * 4 + DAT_83574a08), piVar4 == (int *)0x0)) {
    return 0;
  }
  iVar10 = func_0x822c1278(piVar9,(ulonglong)(uint)piVar9[0x1bb9] + 0x330);
  bVar8 = false;
  bVar7 = false;
  iVar11 = func_0x82c8be58(piVar9);
  if (*(int *)(iVar11 + 0x120) == 1) {
    iVar11 = func_0x82ba1090(piVar9);
    if (iVar11 == 1) {
LAB_82ba7bdc:
      bVar8 = true;
    }
    else if (iVar11 == 2) {
      bVar7 = true;
    }
  }
  else if (((iVar10 != 0) && (*(short *)(iVar10 + 4) == 3)) &&
          (iVar11 = func_0x82ba1090(piVar9), iVar11 == 1)) goto LAB_82ba7bdc;
  uVar16 = 0;
  uVar2 = *(uint *)(piVar4[0x1bb9] + 0xc1c);
  if (-1 < (int)uVar2) {
    iVar11 = (**(code **)(*piVar4 + 0x180))(piVar4);
    uVar16 = uVar2;
    if ((iVar11 != 0) && ((uVar2 & 1) != 0)) {
      uVar16 = uVar2 ^ 2;
    }
    goto LAB_82ba7ee0;
  }
  dVar18 = 0.0;
  iVar11 = *(int *)(piVar4[0x1bb9] + 0xc18);
  if (bVar8) {
    if (iVar11 == 1) {
      dVar17 = (double)func_0x82c5e908(piVar9,3);
    }
    else {
      piVar3 = (int *)piVar4[0x2fd];
      iVar11 = (**(code **)(*piVar3 + 8))(piVar3,piVar3[0x57]);
      piVar3 = (int *)piVar4[0x2fd];
      uVar14 = *(undefined8 *)(iVar11 + 0x20);
      uVar15 = *(undefined8 *)(iVar11 + 0x28);
      puVar12 = (undefined8 *)(**(code **)(*piVar3 + 8))(piVar3,piVar3[0x57]);
      local_68 = puVar12[1];
      auVar24 = vectorSplatImmediateSignedWord128(1);
      local_80 = (float)((ulonglong)uVar14 >> 0x20);
      vectorSplatImmediateSignedWord128(0);
      auVar21 = vectorConvertFromSignedFixedPoint128(auVar24,1);
      local_70._0_4_ = (float)((ulonglong)*puVar12 >> 0x20);
      local_70 = CONCAT44(local_70._0_4_,(float)dVar18);
      altv207_13(in_vs32,in_vs40);
      fVar23 = auVar24._0_4_;
      fVar25 = auVar24._4_4_;
      fVar26 = auVar24._8_4_;
      fVar5 = fVar23 * fVar23 + fVar25 * fVar25 + fVar26 * fVar26;
      altv207_13(in_vs32,in_vs39);
      fVar23 = fVar23 * fVar23 + fVar25 * fVar25 + fVar26 * fVar26;
      auVar20 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,in_vs42,in_vs32);
      auVar24 = vectorNegativeMultiplySubtractFloatingPoint(in_vs41,in_vs40,in_vs32);
      auVar20 = vectorMultiplyAddFloatingPoint(in_vs45,auVar20,in_vs45);
      vectorMultiplyAddFloatingPoint(in_vs44,auVar24,in_vs44);
      auVar21._4_4_ = fVar5 * (1.0 / SQRT(fVar5));
      auVar21._0_4_ = fVar5 * (1.0 / SQRT(fVar5));
      auVar22._0_8_ = auVar21._0_8_;
      auVar22._8_4_ = fVar5 * (1.0 / SQRT(fVar5));
      auVar22._12_4_ = fVar5 * (1.0 / SQRT(fVar5));
      vectorConditionalSelect(auVar24,in_vs39,in_vs36);
      vectorConditionalSelect(auVar20,in_vs38,in_vs35);
      pfVar6 = (float *)((int)&local_70 + in_r0 & 0xfffffff0);
      *pfVar6 = 1.0 / SQRT(fVar23);
      pfVar6[1] = 1.0 / SQRT(fVar23);
      pfVar6[2] = 1.0 / SQRT(fVar23);
      pfVar6[3] = 1.0 / SQRT(fVar23);
      *(undefined1 (*) [16])((int)&local_70 + in_r0 & 0xfffffff0) = auVar22;
      local_78 = (float)((ulonglong)uVar15 >> 0x20);
      dVar17 = (double)FUN_82efda48((double)local_80,-(double)local_78);
      dVar19 = (double)(float)dVar17;
      dVar17 = (double)(**(code **)(*piVar9 + 200))(piVar9);
LAB_82ba7e44:
      dVar17 = (double)func_0x827a47f8(-(double)(float)((double)(float)(dVar19 + 3.1415927410125732)
                                                       - dVar17));
    }
  }
  else {
    if (iVar11 != 1) {
      piVar3 = (int *)piVar4[0x2fd];
      iVar11 = (**(code **)(*piVar3 + 8))(piVar3,piVar3[0x56]);
      local_70._0_4_ = (float)((ulonglong)*(undefined8 *)(iVar11 + 0x20) >> 0x20);
      dVar19 = (double)local_70._0_4_;
      local_68._0_4_ = (float)((ulonglong)*(undefined8 *)(iVar11 + 0x28) >> 0x20);
      dVar17 = (double)local_68._0_4_;
      local_70 = *(undefined8 *)(iVar11 + 0x20);
      local_68 = *(undefined8 *)(iVar11 + 0x28);
      dVar17 = (double)FUN_82efda48(dVar19,-dVar17);
      dVar19 = (double)(float)dVar17;
      dVar17 = (double)(**(code **)(*piVar9 + 200))(piVar9);
      goto LAB_82ba7e44;
    }
    dVar17 = (double)func_0x82c5e908(piVar9,2);
  }
  dVar17 = (double)(float)(dVar17 * 57.295780181884766);
  if (dVar17 < dVar18) {
    dVar17 = (double)(float)(dVar17 + 360.0);
  }
  iVar11 = 0;
  if (bVar7) {
    iVar11 = 3;
  }
  else if (bVar8) {
    iVar11 = func_0x82ba4bd8(piVar4);
    iVar11 = (iVar11 == 0 ^ 1) + 1;
  }
  do {
    if (dVar17 < (double)(float)(&DAT_8333a7ac)[iVar11 * 4 + uVar16]) {
      if ((int)uVar16 < 4) goto LAB_82ba7ee0;
      break;
    }
    uVar16 = uVar16 + 1;
  } while ((int)uVar16 < 4);
  uVar16 = 0;
LAB_82ba7ee0:
  if (iVar10 == 0) {
    return uVar16;
  }
  if (*(short *)(iVar10 + 4) != 3) {
    return uVar16;
  }
  uVar1 = *(ushort *)(iVar10 + 8);
  if (10 < uVar1) {
    if (uVar1 < 0xe) {
      if (((*(int *)(piVar4[0x1bb9] + 0xbe4) == 2) || (*(int *)(piVar4[0x1bb9] + 0xbe4) == 3)) &&
         ((param_2 & 0xffffffff) != 0)) {
        *puVar13 = 1;
      }
      return 0;
    }
    if (uVar1 == 0x10) {
      if (uVar16 != 2) {
        return uVar16;
      }
      if ((param_2 & 0xffffffff) == 0) {
        return 1;
      }
      *puVar13 = 1;
      return 1;
    }
  }
  if (!bVar8) {
    uVar16 = -(uint)bVar7 & uVar16;
  }
  return uVar16;
}

