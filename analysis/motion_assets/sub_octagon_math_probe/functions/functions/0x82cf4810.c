// rea decompile_all
// name: entry
// address: 0x82cf4810
// body: available
// range: 0x82cf4810-0x82cf541f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7525d0bfcebf58f46aaa85865c852f9b14a4ad94f245d355c3ab6a18b73a672b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_octagon_math_probe/seeds.tsv (sha256 3247db60c20dee5c1f49b8edb8d7b6a98416c8cbb33a8bb76367bea5fde590b1: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,undefined8 param_2,undefined8 param_3,int param_4)

{
  uint uVar1;
  float fVar2;
  byte bVar3;
  float fVar4;
  int iVar5;
  int iVar6;
  float *pfVar9;
  int iVar10;
  ulonglong uVar7;
  int iVar11;
  longlong lVar8;
  uint *puVar12;
  float *pfVar13;
  float *pfVar14;
  float *pfVar15;
  float *pfVar16;
  float *pfVar17;
  float *pfVar18;
  float *pfVar19;
  float *pfVar20;
  float *pfVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  double dVar29;
  double dVar30;
  double dVar31;
  longlong lStack_110;
  ulonglong uStack_108;
  undefined1 auStack_100 [256];
  
  FUN_82efc8e8();
  pfVar9 = (float *)FUN_82efd1a4();
  iVar10 = func_0x82c8be68(param_2);
  pfVar9[0xb] = 4.2039e-45;
  pfVar9[0xc] = 4.2039e-45;
  dVar31 = 0.0;
  *pfVar9 = 0.0;
  pfVar14 = pfVar9 + 2;
  pfVar9[6] = 0.0;
  pfVar18 = pfVar9 + 3;
  pfVar9[7] = 0.0;
  pfVar19 = pfVar9 + 4;
  pfVar9[10] = 0.0;
  pfVar20 = pfVar9 + 5;
  pfVar9[1] = 0.0;
  pfVar9[2] = 0.0;
  pfVar9[3] = 0.0;
  pfVar9[4] = 0.0;
  pfVar9[5] = 0.0;
  pfVar9[8] = 0.0;
  pfVar9[9] = 0.0;
  pfVar9[0x18] = 4.2039e-45;
  pfVar9[0xd] = 0.0;
  pfVar9[0x19] = 4.2039e-45;
  pfVar9[0xe] = 0.0;
  pfVar9[0xf] = 0.0;
  pfVar9[0x10] = 0.0;
  pfVar9[0x11] = 0.0;
  pfVar9[0x12] = 0.0;
  pfVar9[0x13] = 0.0;
  pfVar9[0x14] = 0.0;
  pfVar9[0x15] = 0.0;
  pfVar9[0x16] = 0.0;
  pfVar9[0x17] = 0.0;
  dVar29 = 2.0;
  dVar24 = 1.0;
  *pfVar9 = DAT_8333b7d8;
  pfVar9[0xd] = DAT_8333b7e0;
  if ((DAT_8333b7dc != 0.0) && (1.0 <= DAT_8333b7dc)) {
    uVar7 = func_0x82ecf7e8(0xf,0);
    lStack_110 = (longlong)(int)DAT_8333b7d8;
    uVar1 = (uint)((double)DAT_8333b7dc * dVar29);
    trapWord(6,(ulonglong)uVar1,0);
    uStack_108 = uVar7 - (longlong)(int)((uVar7 & 0xffffffff) / (ulonglong)uVar1) *
                         (longlong)(int)uVar1 & 0xffffffff;
    *pfVar9 = ((float)uStack_108 - (float)lStack_110) + *pfVar9;
  }
  if (((double)DAT_8333b7e4 != dVar31) && (dVar24 <= (double)DAT_8333b7e4)) {
    uVar7 = func_0x82ecf7e8(0xf,0);
    uVar1 = (uint)((double)DAT_8333b7e4 * dVar29);
    trapWord(6,(ulonglong)uVar1,0);
    uStack_108 = uVar7 - (longlong)(int)((uVar7 & 0xffffffff) / (ulonglong)uVar1) *
                         (longlong)(int)uVar1 & 0xffffffff;
    pfVar9[0xd] = ((float)uStack_108 - (float)(longlong)(int)DAT_8333b7d8) + pfVar9[0xd];
  }
  dVar29 = 360.0;
  iVar6 = (int)param_2;
  if (DAT_8333b7e8 != 0) {
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      if (*(int *)(iVar6 + 0x664) == 0) {
        dVar22 = -(double)*pfVar9;
        dVar23 = -(double)pfVar9[0xd];
        *pfVar9 = (float)dVar22;
        pfVar9[0xd] = (float)dVar23;
        for (; 360.0 < dVar22; dVar22 = (double)(float)(dVar22 - 360.0)) {
        }
        for (; dVar22 < dVar31; dVar22 = (double)(float)(dVar22 + 360.0)) {
        }
        *pfVar9 = (float)dVar22;
        for (; 360.0 < dVar23; dVar23 = (double)(float)(dVar23 - 360.0)) {
        }
        for (; dVar23 < dVar31; dVar23 = (double)(float)(dVar23 + 360.0)) {
        }
        goto LAB_82cf4b38;
      }
    }
    else if (*(int *)(iVar6 + 0x664) == 1) {
      dVar22 = -(double)*pfVar9;
      dVar23 = -(double)pfVar9[0xd];
      *pfVar9 = (float)dVar22;
      pfVar9[0xd] = (float)dVar23;
      for (; 360.0 < dVar22; dVar22 = (double)(float)(dVar22 - 360.0)) {
      }
      for (; dVar22 < dVar31; dVar22 = (double)(float)(dVar22 + 360.0)) {
      }
      *pfVar9 = (float)dVar22;
      for (; 360.0 < dVar23; dVar23 = (double)(float)(dVar23 - 360.0)) {
      }
      for (; dVar23 < dVar31; dVar23 = (double)(float)(dVar23 + 360.0)) {
      }
LAB_82cf4b38:
      pfVar9[0xd] = (float)dVar23;
    }
  }
  iVar5 = (int)param_3;
  dVar23 = (double)*(float *)(iVar5 + 0xf20);
  bVar3 = *(byte *)(iVar6 + 0xdc4);
  dVar22 = (double)*(float *)(iVar5 + 0xf1c);
  iVar11 = func_0x82ee6308(param_3,*(undefined4 *)(iVar10 + 0x220));
  pfVar15 = pfVar9 + 0xf;
  pfVar21 = pfVar9 + 0x10;
  fVar2 = ((float)bVar3 - (float)(longlong)iVar11) * DAT_8333b7a0 +
          (float)(dVar23 / dVar22) * DAT_8333b7a4 + DAT_8333b79c;
  pfVar9[0xe] = fVar2;
  pfVar9[0xf] = fVar2;
  pfVar9[0x10] = fVar2;
  uStack_108 = (ulonglong)*(byte *)(iVar6 + 0xdc4);
  dVar30 = (double)*(float *)(iVar6 + 0xf20);
  dVar28 = (double)*(float *)(iVar6 + 0xf1c);
  dVar27 = (double)uStack_108;
  iVar11 = func_0x82ee6308(param_3,*(undefined4 *)(iVar10 + 0x220));
  uStack_108 = (ulonglong)iVar11;
  dVar26 = (double)*(float *)(iVar5 + 0xf20);
  dVar25 = (double)*(float *)(iVar5 + 0xf1c);
  dVar23 = (double)(longlong)uStack_108;
  lVar8 = func_0x82c8be68(param_2);
  FUN_82efcac0(auStack_100,lVar8 + 0x158,0x50);
  puVar12 = (uint *)func_0x82b9c8a8(param_2,auStack_100);
  dVar22 = dVar24;
  if ((puVar12 != (uint *)0x0) && ((puVar12[8] & 1) != 0)) {
    dVar22 = (double)(float)((double)(((ulonglong)*puVar12 / 0x2400000) % 10) + dVar24);
  }
  fVar2 = (float)((double)DAT_8333b970 * dVar22 +
                 (double)((float)(dVar30 / dVar28) * DAT_8333b968 +
                         (float)(dVar24 - (double)(float)(dVar26 / dVar25)) * DAT_8333b974 +
                         (float)(dVar27 - dVar23) * DAT_8333b96c));
  if (fVar2 < DAT_8333b978) {
    fVar2 = DAT_8333b978;
  }
  *pfVar18 = fVar2;
  pfVar16 = pfVar9 + 0x11;
  pfVar17 = pfVar9 + 0x12;
  *pfVar14 = DAT_8333b98c;
  *pfVar19 = DAT_8333b7a8;
  pfVar9[0x11] = DAT_8333b7b4;
  *pfVar20 = DAT_8333b7ac;
  pfVar9[0x12] = DAT_8333b7b8;
  pfVar9[8] = DAT_8333b7ec;
  pfVar9[0x15] = DAT_8333b808;
  if (param_4 == 2) {
    *pfVar18 = DAT_8333b828 + fVar2;
    *pfVar21 = *pfVar21 + DAT_8333b850;
    *pfVar20 = *pfVar20 + DAT_8333b8c8;
    *pfVar19 = *pfVar19 + DAT_8333b878;
    *pfVar17 = *pfVar17 + DAT_8333b8f0;
    *pfVar16 = DAT_8333b8a0 + *pfVar16;
    pfVar9[9] = pfVar9[9] + DAT_8333b918;
    fVar2 = DAT_8333b940;
    goto LAB_82cf4ef8;
  }
  if (param_4 == 3) {
    *pfVar18 = DAT_8333b82c + fVar2;
    *pfVar21 = *pfVar21 + DAT_8333b854;
    *pfVar20 = *pfVar20 + DAT_8333b8cc;
    *pfVar19 = *pfVar19 + DAT_8333b87c;
    *pfVar17 = *pfVar17 + DAT_8333b8f4;
    *pfVar16 = DAT_8333b8a4 + *pfVar16;
    pfVar9[9] = pfVar9[9] + DAT_8333b91c;
    fVar2 = pfVar9[0x16] + DAT_8333b944;
LAB_82cf4f00:
    pfVar9[0x16] = fVar2;
  }
  else {
    if (param_4 == 4) {
      *pfVar18 = DAT_8333b830 + fVar2;
      *pfVar21 = *pfVar21 + DAT_8333b858;
      *pfVar20 = *pfVar20 + DAT_8333b8d0;
      *pfVar19 = *pfVar19 + DAT_8333b880;
      *pfVar17 = *pfVar17 + DAT_8333b8f8;
      *pfVar16 = DAT_8333b8a8 + *pfVar16;
      pfVar9[9] = pfVar9[9] + DAT_8333b920;
      fVar2 = DAT_8333b948;
LAB_82cf4ef8:
      fVar2 = pfVar9[0x16] + fVar2;
      goto LAB_82cf4f00;
    }
    if (param_4 == 5) {
      *pfVar18 = DAT_8333b834 + fVar2;
      *pfVar21 = *pfVar21 + DAT_8333b85c;
      *pfVar20 = *pfVar20 + DAT_8333b8d4;
      *pfVar19 = *pfVar19 + DAT_8333b884;
      *pfVar17 = *pfVar17 + DAT_8333b8fc;
      *pfVar16 = DAT_8333b8ac + *pfVar16;
      pfVar9[9] = pfVar9[9] + DAT_8333b924;
      fVar2 = DAT_8333b94c;
      goto LAB_82cf4ef8;
    }
  }
  if ((*(int *)(iVar6 + 0x2c8c) != 0) && (*(int *)(iVar6 + 0xfc8) == 0)) {
    *pfVar18 = *pfVar18 + DAT_8333b838;
    *pfVar21 = *pfVar21 + DAT_8333b860;
    *pfVar20 = *pfVar20 + DAT_8333b8d8;
    *pfVar19 = *pfVar19 + DAT_8333b888;
    *pfVar17 = *pfVar17 + DAT_8333b900;
    *pfVar16 = DAT_8333b8b0 + *pfVar16;
  }
  if (*(int *)(iVar10 + 0x98) != 0) {
    *pfVar18 = *pfVar18 + DAT_8333b83c;
    *pfVar21 = *pfVar21 + DAT_8333b864;
    *pfVar20 = *pfVar20 + DAT_8333b8dc;
    *pfVar19 = *pfVar19 + DAT_8333b88c;
    *pfVar17 = *pfVar17 + DAT_8333b904;
    *pfVar16 = DAT_8333b8b4 + *pfVar16;
  }
  if ((*(int *)(iVar5 + 0x2c8c) != 0) && (*(int *)(iVar5 + 0xfc8) == 0)) {
    *pfVar18 = DAT_8333b840 + *pfVar18;
    *pfVar21 = *pfVar21 + DAT_8333b868;
    *pfVar20 = DAT_8333b8e0 + *pfVar20;
    *pfVar19 = *pfVar19 + DAT_8333b890;
    *pfVar17 = *pfVar17 + DAT_8333b908;
    *pfVar16 = DAT_8333b8b8 + *pfVar16;
  }
  if (*(int *)(iVar10 + 0x9c) != 0) {
    *pfVar18 = DAT_8333b844 + *pfVar18;
    *pfVar21 = *pfVar21 + DAT_8333b86c;
    *pfVar20 = DAT_8333b8e4 + *pfVar20;
    *pfVar19 = *pfVar19 + DAT_8333b894;
    *pfVar17 = *pfVar17 + DAT_8333b90c;
    *pfVar16 = DAT_8333b8bc + *pfVar16;
  }
  if (param_4 == 6) {
    *pfVar18 = DAT_8333b848 + *pfVar18;
    *pfVar21 = *pfVar21 + DAT_8333b870;
    *pfVar20 = DAT_8333b8e8 + *pfVar20;
    *pfVar19 = *pfVar19 + DAT_8333b898;
    *pfVar17 = *pfVar17 + DAT_8333b910;
    *pfVar16 = DAT_8333b8c0 + *pfVar16;
    pfVar9[9] = DAT_8333b938 + pfVar9[9];
    fVar2 = DAT_8333b960;
  }
  else {
    if (param_4 != 7) goto LAB_82cf51d4;
    *pfVar18 = DAT_8333b84c + *pfVar18;
    *pfVar21 = *pfVar21 + DAT_8333b874;
    *pfVar20 = DAT_8333b8ec + *pfVar20;
    *pfVar19 = *pfVar19 + DAT_8333b89c;
    *pfVar17 = *pfVar17 + DAT_8333b914;
    *pfVar16 = DAT_8333b8c4 + *pfVar16;
    pfVar9[9] = DAT_8333b93c + pfVar9[9];
    fVar2 = DAT_8333b964;
  }
  pfVar9[0x16] = fVar2 + pfVar9[0x16];
LAB_82cf51d4:
  fVar2 = DAT_8333b97c;
  lStack_110 = CONCAT44(DAT_8333b97c,lStack_110._4_4_);
  pfVar13 = (float *)&uStack_108;
  if (dVar31 <= (double)*pfVar18) {
    pfVar13 = pfVar18;
  }
  fVar4 = *pfVar13;
  *pfVar18 = fVar4;
  pfVar13 = (float *)&lStack_110;
  if (fVar4 <= fVar2) {
    pfVar13 = pfVar18;
  }
  *pfVar18 = *pfVar13;
  pfVar13 = (float *)&uStack_108;
  if (dVar31 <= (double)*pfVar14) {
    pfVar13 = pfVar14;
  }
  fVar4 = *pfVar13;
  *pfVar14 = fVar4;
  pfVar13 = (float *)&lStack_110;
  if (fVar4 <= fVar2) {
    pfVar13 = pfVar14;
  }
  *pfVar14 = *pfVar13;
  pfVar13 = (float *)&uStack_108;
  if (dVar31 <= (double)*pfVar21) {
    pfVar13 = pfVar21;
  }
  fVar2 = *pfVar13;
  *pfVar21 = fVar2;
  pfVar13 = (float *)&uStack_108;
  if ((double)fVar2 <= dVar29) {
    pfVar13 = pfVar21;
  }
  *pfVar21 = *pfVar13;
  pfVar13 = (float *)&uStack_108;
  if (dVar31 <= (double)*pfVar15) {
    pfVar13 = pfVar15;
  }
  fVar2 = *pfVar13;
  *pfVar15 = fVar2;
  pfVar13 = (float *)&uStack_108;
  if ((double)fVar2 <= dVar29) {
    pfVar13 = pfVar15;
  }
  *pfVar15 = *pfVar13;
  pfVar13 = (float *)&uStack_108;
  if (dVar31 <= (double)*pfVar20) {
    pfVar13 = pfVar20;
  }
  *pfVar20 = *pfVar13;
  pfVar13 = (float *)&uStack_108;
  if (dVar31 <= (double)*pfVar19) {
    pfVar13 = pfVar19;
  }
  *pfVar19 = *pfVar13;
  pfVar13 = (float *)&uStack_108;
  if (dVar31 <= (double)*pfVar17) {
    pfVar13 = pfVar17;
  }
  *pfVar17 = *pfVar13;
  pfVar13 = (float *)&uStack_108;
  if (dVar31 <= (double)*pfVar16) {
    pfVar13 = pfVar16;
  }
  *pfVar16 = *pfVar13;
  if (*pfVar14 <= *pfVar18) {
    pfVar14 = pfVar18;
  }
  *pfVar18 = *pfVar14;
  if (*pfVar15 <= *pfVar21) {
    pfVar15 = pfVar21;
  }
  *pfVar21 = *pfVar15;
  if (*pfVar19 <= *pfVar20) {
    pfVar19 = pfVar20;
  }
  *pfVar20 = *pfVar19;
  if (*pfVar16 <= *pfVar17) {
    pfVar16 = pfVar17;
  }
  *pfVar17 = *pfVar16;
  pfVar9[1] = *pfVar18;
  pfVar9[0x1a] = DAT_8333a454;
  pfVar9[0x1b] = DAT_8333a45c;
  DAT_8333a454 = (float)DAT_8333b824;
  DAT_8333a45c = (float)DAT_8333b824;
  pfVar9[0x1c] = (float)dVar31;
  uStack_108 = (ulonglong)DAT_8333b990;
  pfVar9[0x1d] = (float)(longlong)uStack_108;
  FUN_82efd1f0();
  return;
}

