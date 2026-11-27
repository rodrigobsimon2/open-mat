// rea decompile_all
// name: FUN_82e95fa0
// address: 0x82e95fa0
// body: available
// range: 0x82e95fa0-0x82e96587 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ccf8853d90cae5ebd958ffe6c3463930b1e15c02fff87796222b68db1cc9680
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_gesture_probe/seeds.tsv (sha256 dbd0ce61646c9d40f719b9bc303ca92ea289161b9161aad27ac56e4ec6bb279e: 34 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 33 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e95fa0(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  float fVar6;
  float *pfVar7;
  int in_r0;
  undefined4 *puVar10;
  char cVar13;
  int iVar11;
  undefined4 uVar12;
  longlong lVar8;
  undefined8 uVar9;
  uint uVar14;
  uint uVar15;
  double dVar16;
  double dVar17;
  undefined1 in_vs32 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar18 [16];
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  undefined1 auVar19 [16];
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  float local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  float local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  longlong local_a0 [2];
  undefined1 auStack_90 [144];
  
  puVar10 = (undefined4 *)FUN_82efc900();
  FUN_82e95978(&local_f0);
  cVar13 = func_0x82904660(&local_f0);
  if (cVar13 != '\0') {
LAB_82e9634c:
    FUN_82efcac0(puVar10,&local_f0,0x50);
    return puVar10;
  }
  iVar4 = (int)param_2;
  auVar19 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  auVar18 = vectorConvertFromSignedFixedPoint128(auVar19,1);
  altv207_13(in_vs32,in_vs43);
  fVar6 = in_register_000103d0 * in_register_000103d0 + in_register_000103d4 * in_register_000103d4
          + in_register_000103d8 * in_register_000103d8;
  dVar16 = 0.0;
  auVar19 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
  auVar19 = vectorMultiplyAddFloatingPoint(in_vs32,auVar19,in_vs32);
  vectorConditionalSelect(auVar19,in_vs43,in_vs41);
  pfVar7 = (float *)((int)local_a0 + in_r0 & 0xfffffff0);
  *pfVar7 = fVar6 * auVar18._0_4_;
  pfVar7[1] = fVar6 * auVar18._4_4_;
  pfVar7[2] = fVar6 * auVar18._8_4_;
  pfVar7[3] = fVar6 * auVar18._12_4_;
  dVar17 = dVar16;
  if (0.0 < local_a0[0]._0_4_) {
    dVar16 = (double)FUN_82efda48((double)*(float *)(iVar4 + 0x70),(double)*(float *)(iVar4 + 0x74))
    ;
    dVar16 = (double)(float)dVar16;
    if (dVar16 < -9.999999747378752e-05) {
      dVar16 = (double)(float)(dVar16 + 6.2831854820251465);
    }
  }
  iVar11 = *(int *)(iVar4 + 0x5c);
  iVar2 = *(int *)(iVar11 + 0x6ee4);
  local_a0[0] = (longlong)(int)(dVar16 * 1.2732394933700562);
  uVar14 = (int)(dVar16 * 1.2732394933700562) & 7;
  FUN_82efcac0(auStack_90,iVar2 + 0x330,0x50);
  iVar11 = func_0x822c1278(iVar11,auStack_90);
  if (iVar11 == 0) {
LAB_82e96518:
    puVar10[7] = (float)dVar17;
    puVar10[4] = (float)dVar17;
    puVar10[0x13] = 0;
    puVar10[0x12] = 0;
    puVar10[0x11] = 0xffffffff;
    puVar10[0x10] = 0xffffffff;
    puVar10[0xf] = 0xffffffff;
    puVar10[0xe] = 0;
    puVar10[0xd] = 0;
    puVar10[0xc] = 0;
    puVar10[0xb] = 0xffffffff;
    puVar10[10] = 0;
    puVar10[9] = 1;
    puVar10[8] = 8;
    puVar10[6] = 0;
    puVar10[5] = 0;
    puVar10[3] = 0xffffffff;
    puVar10[2] = 0;
    puVar10[1] = 0;
    *puVar10 = 0;
    return puVar10;
  }
  sVar1 = *(short *)(iVar11 + 4);
  if ((((sVar1 == 100) || (sVar1 == 0x68)) || (sVar1 == 0x65)) ||
     ((sVar1 == 0x6b || (sVar1 == 0x6c)))) {
    if (*(int *)(iVar4 + 0x90) != 0) {
      iVar11 = *(int *)(iVar4 + 0x5c);
      *(float *)(iVar11 + 0x2c78) = (float)dVar17;
      *(undefined4 *)(iVar11 + 0x2c7c) = 0x3f800000;
      *(float *)(iVar11 + 0x2c74) = (float)dVar17;
      *(float *)(iVar11 + 0x2c70) = (float)dVar17;
      iVar11 = *(int *)(iVar4 + 0x5c);
      *(float *)(iVar11 + 0x2c68) = (float)dVar17;
      *(float *)(iVar11 + 0x2c64) = (float)dVar17;
      *(float *)(iVar11 + 0x2c60) = (float)dVar17;
      *(undefined4 *)(iVar11 + 0x2c6c) = 0x3f800000;
      (**(code **)(**(int **)(iVar4 + 0x5c) + 0x17c))();
      local_e0 = (float)dVar17;
      local_d4 = (float)dVar17;
      local_e8 = 0;
      local_e4 = 0xffffffff;
      local_f0 = 500000;
      local_ec = 2;
      local_dc = 0;
      local_d8 = 0;
      local_c8 = 0;
      local_c4 = 0xffffffff;
      local_c0 = 0;
      local_bc = 0;
      local_b8 = 0;
      local_b4 = 0xffffffff;
      local_b0 = 0xffffffff;
      local_ac = 0xffffffff;
      local_a8 = 0;
      local_a4 = 0;
      local_d0 = 10;
      local_cc = 1;
      FUN_82efcac0(puVar10,&local_f0,0x50);
      return puVar10;
    }
    if (*(int *)(iVar4 + 0x8c) != 0) {
      if (*(short *)(iVar11 + 10) != 3) {
        func_0x82b975c8(*(undefined4 *)(iVar4 + 0x5c));
        FUN_82e93bc0(&local_f0,param_2);
        FUN_82efcac0(puVar10,&local_f0,0x50);
        return puVar10;
      }
      iVar5 = *(int *)(*(int *)(iVar4 + 0x5c) + 0x6ee4);
      if (((*(int *)(iVar5 + 0x88) != 0) || (*(int *)(iVar5 + 0x580) != 0)) ||
         (*(int *)(iVar5 + 0x57c) != 0)) {
        FUN_82efcac0(&local_f0,*(int *)(iVar4 + 0x5c) + 0x6130,0x50);
        goto LAB_82e9634c;
      }
    }
    if (((*(int *)(iVar4 + 0x80) == 1) && (*(short *)(iVar11 + 10) != 3)) &&
       (*(short *)(iVar11 + 10) != 4)) {
      func_0x82b975c8(*(undefined4 *)(iVar4 + 0x5c));
      *(undefined4 *)(iVar4 + 0x80) = 0;
      if ((2 < uVar14) && (uVar14 < 7)) {
        iVar11 = *(int *)(iVar4 + 0x5c);
        func_0x82e91a48(&local_f0,*(undefined4 *)(iVar11 + 0x395c),uVar14);
        local_d4 = *(float *)(iVar4 + 0x84);
        local_c8 = 0;
        local_d0 = 0xe;
        local_cc = 1;
        *(undefined4 *)(iVar11 + 0x3f4c) = 1;
        *(undefined4 *)(iVar2 + 0x1f0) = 0;
        FUN_82efcac0(puVar10,&local_f0,0x50);
        return puVar10;
      }
      iVar11 = *(int *)(iVar4 + 0x5c);
      func_0x82e91a48(&local_f0,*(undefined4 *)(iVar11 + 0x395c),uVar14);
      local_d4 = *(float *)(iVar4 + 0x84);
      local_c8 = 0;
      local_d0 = 0xc;
      local_cc = 1;
      *(undefined4 *)(iVar11 + 0x3f4c) = 1;
      *(undefined4 *)(iVar2 + 0x1f0) = 0;
      FUN_82efcac0(puVar10,&local_f0,0x50);
      return puVar10;
    }
    if ((((sVar1 == 0x65) || (sVar1 == 0x6b)) || (sVar1 == 0x6c)) && (*(int *)(iVar2 + 0x88) != 0))
    {
      *(undefined4 *)(*(int *)(iVar4 + 0x5c) + 0x3f4c) = 1;
      *(undefined4 *)(iVar2 + 0x1f0) = 0;
      piVar3 = *(int **)(iVar4 + 0x5c);
      iVar4 = piVar3[0xe57];
      uVar12 = *(undefined4 *)(piVar3[0x109b] + 0x2b8);
      uVar9 = (**(code **)(*piVar3 + 0x17c))();
      FUN_82e900d8(puVar10,uVar9,iVar4,uVar12);
      return puVar10;
    }
    goto LAB_82e96518;
  }
  if (sVar1 != 0x69) goto LAB_82e96518;
  piVar3 = *(int **)(iVar4 + 0x5c);
  if ((*(int *)(piVar3[0x109b] + 0xb0) != 0) ||
     (uVar15 = *(uint *)(iVar2 + 0x564), uVar15 == 0xffffffff)) {
    if (*(int *)(iVar2 + 0x88) != 0) {
      uVar12 = *(undefined4 *)(piVar3[0x109b] + 0x2b8);
      iVar4 = piVar3[0xe57];
      uVar9 = (**(code **)(*piVar3 + 0x17c))();
      FUN_82e900d8(puVar10,uVar9,iVar4,uVar12);
      return puVar10;
    }
    goto LAB_82e96518;
  }
  iVar11 = (**(code **)(*piVar3 + 0x17c))();
  if (iVar11 != 0) {
    uVar15 = (uint)LZCOUNT(uVar15) >> 5;
  }
  if (uVar15 == 0) {
    if ((2 < uVar14) && (uVar14 < 7)) goto LAB_82e96190;
    uVar12 = (**(code **)(**(int **)(iVar4 + 0x5c) + 0x17c))();
    uVar14 = (uint)LZCOUNT(uVar12) >> 5;
  }
  else {
    if (((uVar15 != 1) || (uVar14 < 3)) || (6 < uVar14)) goto LAB_82e96190;
    lVar8 = (**(code **)(**(int **)(iVar4 + 0x5c) + 0x17c))();
    uVar14 = (uint)(lVar8 != 0);
  }
  *(uint *)(iVar2 + 0x564) = uVar14;
LAB_82e96190:
  FUN_82efcac0(&local_f0,(ulonglong)*(uint *)(iVar4 + 0x5c) + 0x6130,0x50);
  local_d0 = 0x1e;
  local_cc = 1;
  FUN_82efcac0(puVar10,&local_f0,0x50);
  return puVar10;
}

