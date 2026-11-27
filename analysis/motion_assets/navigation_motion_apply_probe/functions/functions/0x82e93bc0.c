// rea decompile_all
// name: FUN_82e93bc0
// address: 0x82e93bc0
// body: available
// range: 0x82e93bc0-0x82e93fb3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6041fffc720adb15164f4c06e95040eccbe7c78c30f55815ae2bf586cb3eecee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_apply_probe/seeds.tsv (sha256 b81624424f6bb48997430e272ad954626a445873566fb8a2cca64b7b1b1e5a36: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e93bc0(undefined8 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  float fVar3;
  float *pfVar4;
  bool bVar5;
  int in_r0;
  undefined4 *puVar6;
  char cVar8;
  int iVar7;
  int *piVar9;
  double dVar10;
  undefined1 in_vs32 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs61 [16];
  undefined1 auVar11 [16];
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  undefined1 auVar12 [16];
  undefined1 auStack_d8 [24];
  longlong local_c0 [2];
  int local_b0 [44];
  
  puVar6 = (undefined4 *)FUN_82efc8f4();
  iVar7 = *(int *)(*(int *)(param_2 + 0x5c) + 0x775c);
  if (iVar7 - 1U < 8) {
    if ((iVar7 != 2) && (iVar7 != 3)) {
      if ((iVar7 == 4) || (iVar7 == 5)) goto LAB_82e93c2c;
      if ((iVar7 == 6) || ((iVar7 != 7 && (iVar7 == 1)))) {
        iVar7 = 1;
        goto LAB_82e93c30;
      }
    }
    iVar7 = 2;
  }
  else {
LAB_82e93c2c:
    iVar7 = 0;
  }
LAB_82e93c30:
  piVar9 = (int *)(*(int *)(*(int *)(param_2 + 0x5c) + 0x6ee4) + 0x330);
  FUN_82efcac0(local_b0,piVar9,0x50);
  if ((*piVar9 == 0x7a132) || (bVar5 = false, *piVar9 == 0x7a133)) {
    bVar5 = true;
  }
  auVar12 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  auVar11 = vectorConvertFromSignedFixedPoint128(auVar12,1);
  altv207_13(in_vs61,in_vs43);
  fVar3 = in_register_000103d0 * in_register_000103d0 + in_register_000103d4 * in_register_000103d4
          + in_register_000103d8 * in_register_000103d8;
  auVar12 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
  auVar12 = vectorMultiplyAddFloatingPoint(in_vs32,auVar12,in_vs32);
  vectorConditionalSelect(auVar12,in_vs43,in_vs41);
  pfVar4 = (float *)((int)local_c0 + in_r0 & 0xfffffff0);
  *pfVar4 = fVar3 * auVar11._0_4_;
  pfVar4[1] = fVar3 * auVar11._4_4_;
  pfVar4[2] = fVar3 * auVar11._8_4_;
  pfVar4[3] = fVar3 * auVar11._12_4_;
  if (local_c0[0]._0_4_ <= 0.001) {
    if (bVar5) {
      puVar6[1] = 2;
      puVar6[2] = 0;
      puVar6[5] = 0;
      puVar6[6] = 0;
      puVar6[3] = 0xffffffff;
      *puVar6 = 500000;
      puVar6[4] = 0;
      puVar6[8] = 8;
      puVar6[7] = 0;
      puVar6[9] = 1;
      puVar6[10] = 0;
      puVar6[0xb] = 0xffffffff;
      puVar6[0xc] = 0;
      puVar6[0xd] = 0;
      puVar6[0xe] = 0;
      puVar6[0xf] = 0xffffffff;
      puVar6[0x10] = 0xffffffff;
      puVar6[0x11] = 0xffffffff;
      puVar6[0x12] = 0;
      puVar6[0x13] = 0;
      return puVar6;
    }
  }
  else {
    dVar10 = (double)FUN_82efda48((double)*(float *)(*(int *)(param_2 + 0x5c) + 0x2c60),
                                  (double)*(float *)(*(int *)(param_2 + 0x5c) + 0x2c64));
    fVar3 = (float)dVar10 + 0.3926991;
    if (fVar3 < -0.0001) {
      fVar3 = fVar3 + 6.2831855;
    }
    iVar1 = *(int *)(param_2 + 0x5c);
    iVar2 = *(int *)(iVar1 + 0x6ee4);
    if (*(int *)(iVar2 + 0x55c) == -1) {
      if (bVar5) {
        puVar6[1] = 2;
        puVar6[2] = 0;
        puVar6[5] = 0;
        puVar6[6] = 0;
        puVar6[3] = 0xffffffff;
        *puVar6 = 500000;
        puVar6[4] = 0;
        puVar6[8] = 8;
        puVar6[7] = 0;
        puVar6[9] = 1;
        puVar6[10] = 0;
        puVar6[0xb] = 0xffffffff;
        puVar6[0xc] = 0;
        puVar6[0xd] = 0;
        puVar6[0xe] = 0;
        puVar6[0xf] = 0xffffffff;
        puVar6[0x10] = 0xffffffff;
        puVar6[0x11] = 0xffffffff;
        puVar6[0x12] = 0;
        puVar6[0x13] = 0;
        return puVar6;
      }
      piVar9 = local_b0;
    }
    else {
      local_b0[1] = 2;
      local_b0[2] = 0;
      local_b0[5] = 0;
      local_b0[6] = 0;
      local_b0[9] = 1;
      local_b0[10] = 0;
      local_b0[3] = 0xffffffff;
      local_b0[0xb] = 0xffffffff;
      local_b0[0xf] = 0xffffffff;
      local_b0[0x10] = 0xffffffff;
      local_b0[0x11] = 0xffffffff;
      local_b0[0xc] = 0;
      local_b0[0xd] = 0;
      dVar10 = 0.0;
      local_c0[0] = (longlong)(int)(fVar3 * 1.2732395);
      local_b0[4] = 0;
      local_b0[7] = 0;
      local_b0[0xe] = 0;
      local_b0[0x12] = 0;
      local_b0[0x13] = 0;
      local_b0[8] = 8;
      local_b0[0] = *(int *)(&DAT_821599e0 +
                            ((((uint)(*(int *)(iVar1 + 0x7570) == 1) * 3 + iVar7) * 2 +
                             (uint)(*(int *)(iVar2 + 0x55c) != 0)) * 8 +
                            ((int)(fVar3 * 1.2732395) & 7U)) * 4);
      FUN_82efcac0(auStack_d8,iVar2 + 0x368,0x18);
      cVar8 = func_0x82b7be60(local_b0,*(undefined8 *)(iVar2 + 0x330),*(undefined8 *)(iVar2 + 0x338)
                              ,*(undefined8 *)(iVar2 + 0x340),*(undefined8 *)(iVar2 + 0x348),
                              *(undefined8 *)(iVar2 + 0x350),*(undefined8 *)(iVar2 + 0x358),
                              *(undefined8 *)(iVar2 + 0x360));
      if (cVar8 != '\0') {
        iVar7 = func_0x822c2840(iVar1);
        if ((iVar7 != 0) && (*(short *)(iVar7 + 10) == 4)) {
          local_b0[10] = 0;
          local_b0[7] = *(undefined4 *)(*(int *)(*(int *)(param_2 + 0x5c) + 0x6ee4) + 0x30);
        }
        func_0x82b975c8(*(undefined4 *)(param_2 + 0x5c));
        iVar7 = *(int *)(param_2 + 0x5c);
        *(float *)(iVar7 + 0x2c78) = (float)dVar10;
        *(float *)(iVar7 + 0x2c74) = (float)dVar10;
        *(float *)(iVar7 + 0x2c70) = (float)dVar10;
        *(undefined4 *)(iVar7 + 0x2c7c) = 0x3f800000;
        *(float *)(iVar7 + 0x2c68) = (float)dVar10;
        *(float *)(iVar7 + 0x2c64) = (float)dVar10;
        *(float *)(iVar7 + 0x2c60) = (float)dVar10;
        *(undefined4 *)(iVar7 + 0x2c6c) = 0x3f800000;
      }
      piVar9 = local_b0;
    }
  }
  FUN_82efcac0(puVar6,piVar9,0x50);
  return puVar6;
}

