// rea decompile_all
// name: FUN_82d52af8
// address: 0x82d52af8
// body: available
// range: 0x82d52af8-0x82d52faf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82d52af8(void)

{
  int *piVar1;
  uint uVar2;
  int *piVar3;
  float fVar4;
  float *pfVar5;
  undefined4 *puVar6;
  undefined8 in_r0;
  ulonglong uVar7;
  int iVar9;
  ulonglong uVar8;
  int iVar10;
  int iVar11;
  undefined8 *puVar12;
  int iVar13;
  undefined8 uVar14;
  int iVar15;
  int iVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar25 [16];
  float in_register_00010200;
  float in_register_00010204;
  float in_register_00010208;
  float in_vr32;
  undefined4 in_register_00010320;
  undefined4 in_register_00010324;
  undefined4 in_register_00010328;
  undefined4 in_vr50;
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_vr53;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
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
  undefined1 in_vr62 [16];
  float fVar26;
  float fVar27;
  float fVar28;
  undefined1 in_vr63 [16];
  float fVar29;
  undefined4 uVar30;
  undefined4 uVar31;
  undefined4 uVar32;
  undefined4 uVar33;
  undefined4 uVar34;
  undefined4 uVar35;
  undefined4 uVar36;
  undefined4 uVar37;
  undefined4 uVar38;
  undefined4 uVar39;
  undefined4 uVar40;
  undefined4 uVar41;
  undefined4 uVar42;
  undefined4 uVar43;
  undefined4 uVar44;
  undefined4 uVar45;
  float local_1c0 [2];
  undefined8 local_1b8;
  longlong local_1b0;
  undefined4 local_1a4;
  undefined1 local_1a0 [8];
  undefined8 local_198;
  undefined4 local_190 [3];
  undefined4 local_184;
  longlong local_180;
  undefined4 local_174;
  float local_168;
  float fStack_164;
  undefined1 auStack_160 [12];
  undefined4 local_154;
  undefined1 auStack_150 [16];
  undefined1 auStack_140 [16];
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [288];
  
  uVar7 = ZEXT48(&stack0x00000000);
  FUN_82efc8f0();
  FUN_82efd1b0();
  iVar9 = FUN_82efd6a4();
  piVar1 = *(int **)(iVar9 + 0x70);
  iVar15 = 0;
  dVar22 = 0.0;
  if (0 < *(int *)(iVar9 + 0x94)) {
    iVar16 = 0;
    iVar11 = 0;
    do {
      iVar10 = iVar16 + *(int *)(iVar9 + 0x90);
      piVar3 = *(int **)(iVar11 + *(int *)(iVar9 + 100));
      *(undefined4 *)(iVar10 + 0x24) = *(undefined4 *)(iVar10 + 0x20);
      *(undefined4 *)(iVar16 + *(int *)(iVar9 + 0x90) + 0x20) = 0;
      if ((piVar3[0x1d] & 0x8000U) == 0) {
        iVar10 = *(int *)(iVar9 + 0x90);
        in_vr63 = vectorSplatImmediateSignedWord128(1);
        in_vr62 = vectorSplatImmediateSignedWord128(0);
        altv207_13(in_vs43,in_vs62);
        auVar25 = vectorConvertFromSignedFixedPoint128(in_vr63,1);
        local_198 = *(undefined8 *)(*piVar3 * 0x40 + piVar1[0x2c] + 0x38);
        altv207_13(in_vs32,in_vs35);
        in_register_000103b0 = in_register_000103c0 - in_register_000103d0;
        in_register_000103b4 = in_register_000103c4 - in_register_000103d4;
        in_register_000103b8 = in_register_000103c8 - in_register_000103d8;
        in_vr59 = in_vr60 - in_vr61;
        iVar13 = (int)in_r0;
        pfVar5 = (float *)((int)local_1c0 + iVar13 & 0xfffffff0);
        *pfVar5 = in_register_000103b0;
        pfVar5[1] = in_register_000103b4;
        pfVar5[2] = in_register_000103b8;
        pfVar5[3] = in_vr59;
        local_1b8 = CONCAT44(local_1b8._0_4_,local_198._4_4_);
        altv207_13(in_vs32,in_vs59);
        fVar4 = in_vr63._0_4_ * in_vr63._0_4_ + in_vr63._4_4_ * in_vr63._4_4_ +
                in_vr63._8_4_ * in_vr63._8_4_;
        in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
        in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
        in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
        pfVar5 = (float *)((int)local_190 + iVar13 & 0xfffffff0);
        *pfVar5 = fVar4 * auVar25._0_4_;
        pfVar5[1] = fVar4 * auVar25._4_4_;
        pfVar5[2] = fVar4 * auVar25._8_4_;
        pfVar5[3] = fVar4 * auVar25._12_4_;
        *(undefined4 *)(iVar16 + iVar10 + 0x20) = local_190[0];
        if ((float)piVar3[0xe] < *(float *)(iVar16 + *(int *)(iVar9 + 0x90) + 0x20)) {
          altv300_21(in_vs32,in_vs40);
          local_174 = *(undefined4 *)(iVar16 + *(int *)(iVar9 + 0x90) + 0x1c);
          iVar10 = *piVar3 * 0x40 + piVar1[0x2c];
          altv207_13(in_vs32,in_vs39);
          local_1a4 = *(undefined4 *)(iVar10 + 0x3c);
          altv207_13(in_vs32,in_vs40);
          pfVar5 = (float *)((int)&local_180 + iVar13 & 0xfffffff0);
          *pfVar5 = in_register_00010370 * in_register_00010390;
          pfVar5[1] = in_register_00010374 * in_register_00010390;
          pfVar5[2] = in_register_00010378 * in_register_00010390;
          pfVar5[3] = in_vr55 * in_register_00010390;
          altv207_13(in_vs32,in_vs35);
          pfVar5 = (float *)((int)&local_1b0 + iVar13 & 0xfffffff0);
          *pfVar5 = in_register_00010350 + in_register_00010340;
          pfVar5[1] = in_register_00010354 + in_register_00010344;
          pfVar5[2] = in_register_00010358 + in_register_00010348;
          pfVar5[3] = in_vr53 + in_vr52;
          altv207_13(in_vs32,in_vs39);
          puVar6 = (undefined4 *)(iVar13 + iVar10 + 0x30 & 0xfffffff0);
          *puVar6 = in_register_00010320;
          puVar6[1] = in_register_00010324;
          puVar6[2] = in_register_00010328;
          puVar6[3] = in_vr50;
        }
      }
      iVar15 = iVar15 + 1;
      iVar11 = iVar11 + 4;
      iVar16 = iVar16 + 0x30;
    } while (iVar15 < *(int *)(iVar9 + 0x94));
  }
  uVar8 = func_0x82cfbf28(iVar9);
  iVar15 = 0;
  if (0 < *(int *)(iVar9 + 0x60)) {
    iVar11 = 0;
    do {
      iVar15 = iVar15 + 1;
      iVar16 = *(int *)(*(int *)(iVar9 + 100) + iVar11);
      iVar11 = iVar11 + 4;
      *(uint *)(iVar16 + 0x74) = *(uint *)(iVar16 + 0x74) & 0xffff7fff;
    } while (iVar15 < *(int *)(iVar9 + 0x60));
  }
  iVar15 = 0;
  if (0 < *(int *)(iVar9 + 0x94)) {
    auVar25 = vectorSplatImmediateSignedWord128(0);
    auVar25 = vectorUnpackD3D128(auVar25,4);
    dVar24 = 453.0;
    iVar16 = 0;
    dVar21 = 0.7853981852531433;
    iVar11 = 0;
    dVar19 = 6.675884574651718;
    dVar23 = 1.2732395093040454;
    uVar30 = auVar25._0_4_;
    uVar32 = auVar25._12_4_;
    dVar20 = 0.39269909262657166;
    uVar33 = auVar25._8_4_;
    uVar31 = uVar30;
    uVar34 = uVar30;
    uVar35 = uVar30;
    uVar36 = uVar32;
    uVar37 = uVar33;
    uVar38 = uVar30;
    uVar39 = uVar30;
    uVar40 = uVar32;
    uVar41 = uVar33;
    uVar42 = uVar30;
    uVar43 = uVar30;
    uVar44 = uVar32;
    uVar45 = uVar32;
    do {
      piVar3 = *(int **)(*(int *)(iVar9 + 100) + iVar11);
      iVar10 = (**(code **)(*piVar1 + 8))(piVar1,*piVar3);
      local_1c0[0] = (float)((ulonglong)*(undefined8 *)(iVar10 + 0x30) >> 0x20);
      local_1b8._0_4_ = (float)((ulonglong)*(undefined8 *)(iVar10 + 0x38) >> 0x20);
      dVar18 = (double)local_1b8._0_4_;
      local_1b8 = *(undefined8 *)(iVar10 + 0x38);
      dVar18 = (double)FUN_82efda48((double)local_1c0[0],dVar18);
      dVar17 = (double)func_0x827a47f8((double)(float)dVar18);
      dVar18 = dVar19;
      if (dVar22 < dVar17) {
        dVar18 = dVar20;
      }
      uVar2 = (uint)((dVar17 + dVar18) * dVar23);
      local_1b0 = (longlong)(int)uVar2;
      local_180 = (longlong)(int)(uVar2 & 7);
      iVar10 = (int)in_r0;
      puVar6 = (undefined4 *)((uint)(auStack_150 + iVar10) & 0xfffffff0);
      *puVar6 = uVar42;
      puVar6[1] = uVar43;
      puVar6[2] = uVar44;
      puVar6[3] = uVar45;
      puVar6 = (undefined4 *)((uint)(auStack_140 + iVar10) & 0xfffffff0);
      *puVar6 = uVar38;
      puVar6[1] = uVar39;
      puVar6[2] = uVar40;
      puVar6[3] = uVar41;
      puVar6 = (undefined4 *)((uint)(auStack_130 + iVar10) & 0xfffffff0);
      *puVar6 = uVar34;
      puVar6[1] = uVar35;
      puVar6[2] = uVar36;
      puVar6[3] = uVar37;
      puVar6 = (undefined4 *)((uint)(auStack_120 + iVar10) & 0xfffffff0);
      *puVar6 = uVar30;
      puVar6[1] = uVar31;
      puVar6[2] = uVar32;
      puVar6[3] = uVar33;
      func_0x827a47f8((double)(float)((double)local_180 * dVar21));
      func_0x8279e418(uVar7 - 0x150);
      func_0x8279e918(uVar7 - 0x110,uVar7 - 0x150);
      uVar8 = uVar7 - 0xf0;
      fVar4 = (float)piVar3[0x1f];
      altv207_13(in_vs32,in_vs36);
      altv207_13(in_vs32,in_vs35);
      altv207_13(in_vs32,in_vs43);
      altv207_13(in_vs32,in_vs41);
      fVar26 = in_vr63._0_4_;
      fVar27 = in_vr63._4_4_;
      fVar28 = in_vr63._8_4_;
      fVar29 = in_vr63._12_4_;
      local_168 = (float)((ulonglong)local_1b8 >> 0x20);
      _local_168 = CONCAT44(local_168,(float)dVar22);
      altv207_13(in_vs32,in_vs39);
      iVar10 = (int)in_r0;
      pfVar5 = (float *)((int)local_1c0 + iVar10 & 0xfffffff0);
      *pfVar5 = fVar26 * fVar26 + fVar27 * in_register_000103d0 + fVar28 * in_vr62._0_4_ +
                fVar29 * in_register_000103c0;
      pfVar5[1] = fVar26 * fVar27 + fVar27 * in_register_000103d4 + fVar28 * in_vr62._4_4_ +
                  fVar29 * in_register_000103c4;
      pfVar5[2] = fVar26 * fVar28 + fVar27 * in_register_000103d8 + fVar28 * in_vr62._8_4_ +
                  fVar29 * in_register_000103c8;
      pfVar5[3] = fVar26 * fVar29 + fVar27 * in_vr61 + fVar28 * in_vr62._12_4_ + fVar29 * in_vr60;
      if ((double)(float)(dVar24 - (double)fVar4) < (double)local_168) {
        puVar12 = (undefined8 *)(*(int *)(iVar9 + 0x90) + iVar16);
        uVar14 = *puVar12;
        local_198 = puVar12[1];
        local_154 = *(undefined4 *)((int)puVar12 + 0x1c);
        fVar4 = (float)((double)(float)((double)fVar4 + (double)local_168) - dVar24);
        local_1b0 = CONCAT44(fVar4,local_1b0._4_4_);
        in_vs32 = altv207_13(in_vs32,in_vs42);
        altv207_13(in_vs32,in_vs39);
        iVar13 = *piVar3 * 0x40 + piVar1[0x2c];
        altv300_21(in_vs32,in_vs36);
        in_register_000103c0 = in_register_00010200 * fVar26;
        in_register_000103c4 = in_register_00010204 * fVar26;
        in_register_000103c8 = in_register_00010208 * fVar26;
        in_vr60 = in_vr32 * fVar26;
        pfVar5 = (float *)((uint)(auStack_160 + iVar10) & 0xfffffff0);
        *pfVar5 = in_register_000103c0;
        pfVar5[1] = in_register_000103c4;
        pfVar5[2] = in_register_000103c8;
        pfVar5[3] = in_vr60;
        altv207_13(in_vs32,in_vs56);
        pfVar5 = (float *)((int)local_190 + iVar10 & 0xfffffff0);
        *pfVar5 = in_vr62._0_4_ - in_register_000103b0;
        pfVar5[1] = in_vr62._4_4_ - in_register_000103b4;
        pfVar5[2] = in_vr62._8_4_ - in_register_000103b8;
        pfVar5[3] = in_vr62._12_4_ - in_vr59;
        local_184 = local_198._4_4_;
        altv207_13(in_vs32,in_vs42);
        pfVar5 = (float *)((uint)(local_1a0 + iVar10) & 0xfffffff0);
        *pfVar5 = in_register_00010390;
        pfVar5[1] = in_register_00010394;
        pfVar5[2] = in_register_00010398;
        pfVar5[3] = in_vr57;
        *(undefined8 *)(iVar13 + 0x30) = uVar14;
        *(undefined8 *)(iVar13 + 0x38) = local_198;
        *(float *)(*(int *)(iVar9 + 0x90) + iVar16 + 0x20) = fVar4;
        uVar8 = (ulonglong)(uint)piVar3[0x1d];
        piVar3[0x1d] = piVar3[0x1d] | 0x8000;
        in_register_000103d0 = fVar26;
        in_register_000103d4 = fVar26;
        in_register_000103d8 = fVar26;
        in_vr61 = fVar26;
      }
      iVar15 = iVar15 + 1;
      iVar11 = iVar11 + 4;
      iVar16 = iVar16 + 0x30;
    } while (iVar15 < *(int *)(iVar9 + 0x94));
  }
  FUN_82efd93c(uVar8);
  FUN_82efd1fc();
  return;
}

