// rea decompile_all
// name: FUN_82e60470
// address: 0x82e60470
// body: available
// range: 0x82e60470-0x82e60d9f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 3d2a0d7233e677dc49d9cf982aa48c59eaeeabaace37fbebddfada22e50a90af
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_runtime_probe/seeds.tsv (sha256 564a442fc0a35df905c68bcee2c9b85110b43ca8b2c23f5d263658d80300ba49: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e60470(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  int iVar2;
  float fVar3;
  int iVar4;
  float *pfVar5;
  bool bVar6;
  bool bVar7;
  int in_r0;
  undefined4 *puVar10;
  char cVar14;
  int iVar11;
  undefined4 uVar12;
  longlong lVar8;
  int iVar13;
  undefined8 uVar9;
  int *piVar15;
  undefined4 *puVar16;
  uint uVar17;
  int iVar18;
  ulonglong uVar19;
  uint uVar20;
  double dVar21;
  double dVar22;
  undefined1 in_vs32 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar23 [16];
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  undefined1 auVar24 [16];
  undefined1 auStack_1e8 [24];
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  float local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  float local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  longlong local_180 [2];
  undefined1 auStack_170 [80];
  undefined4 auStack_120 [20];
  undefined1 auStack_d0 [208];
  
  puVar10 = (undefined4 *)FUN_82efc8e0();
  func_0x82e5d7f8(auStack_120);
  cVar14 = func_0x82904660(auStack_120);
  if (cVar14 != '\0') {
    puVar16 = auStack_120;
    goto LAB_82e60d84;
  }
  iVar4 = (int)param_2;
  bVar6 = false;
  iVar11 = *(int *)(*(int *)(iVar4 + 4) + 0x426c);
  iVar13 = *(int *)(iVar11 + 0x2ac);
  uVar19 = (ulonglong)*(uint *)(iVar11 + 0x2b8);
  if ((iVar13 == 0) &&
     (local_180[0] = (longlong)*(int *)(*(int *)(iVar4 + 4) + 0x3e60),
     (float)local_180[0] < DAT_833c80f0 * DAT_8333a044 * 15.0)) {
    iVar13 = 1;
    dVar21 = (double)FUN_82efda48((double)*(float *)(*(int *)(iVar4 + 4) + 0x3e50),
                                  -(double)*(float *)(*(int *)(iVar4 + 4) + 0x3e58));
    func_0x827a47f8((double)((float)dVar21 - *(float *)(*(int *)(iVar4 + 4) + 0x3dbc)));
    uVar19 = func_0x82bc3fb0();
    bVar6 = true;
  }
  auVar24 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  auVar23 = vectorConvertFromSignedFixedPoint128(auVar24,1);
  altv207_13(in_vs32,in_vs43);
  fVar3 = in_register_000103d0 * in_register_000103d0 + in_register_000103d4 * in_register_000103d4
          + in_register_000103d8 * in_register_000103d8;
  dVar22 = 0.0;
  auVar24 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
  auVar24 = vectorMultiplyAddFloatingPoint(in_vs32,auVar24,in_vs32);
  vectorConditionalSelect(auVar24,in_vs43,in_vs41);
  pfVar5 = (float *)((int)local_180 + in_r0 & 0xfffffff0);
  *pfVar5 = fVar3 * auVar23._0_4_;
  pfVar5[1] = fVar3 * auVar23._4_4_;
  pfVar5[2] = fVar3 * auVar23._8_4_;
  pfVar5[3] = fVar3 * auVar23._12_4_;
  dVar21 = dVar22;
  if (0.0 < local_180[0]._0_4_) {
    dVar22 = (double)FUN_82efda48((double)*(float *)(iVar4 + 0x140),
                                  (double)*(float *)(iVar4 + 0x144));
    dVar22 = (double)(float)dVar22;
    if (dVar22 < -9.999999747378752e-05) {
      dVar22 = (double)(float)(dVar22 + 6.2831854820251465);
    }
  }
  iVar11 = *(int *)(iVar4 + 4);
  local_1c0 = (float)dVar21;
  local_1b4 = (float)dVar21;
  local_1d0 = 0;
  local_1cc = 0;
  iVar2 = *(int *)(iVar11 + 0x6ee4);
  local_1c8 = 0;
  local_1c4 = 0xffffffff;
  local_1bc = 0;
  local_1b8 = 0;
  local_1b0 = 8;
  local_1ac = 1;
  local_1a8 = 0;
  local_1a4 = 0xffffffff;
  local_1a0 = 0;
  local_19c = 0;
  local_180[0] = (longlong)(int)(dVar22 * 1.2732394933700562);
  uVar17 = (int)(dVar22 * 1.2732394933700562) & 7;
  local_198 = 0;
  local_194 = 0xffffffff;
  local_190 = 0xffffffff;
  local_18c = 0xffffffff;
  local_188 = 0;
  local_184 = 0;
  FUN_82efcac0(auStack_d0,iVar2 + 0x330,0x50);
  iVar11 = func_0x822c1278(iVar11,auStack_d0);
  if (iVar11 == 0) {
LAB_82e60b88:
    if (!bVar6) {
      uVar19 = (ulonglong)*(uint *)(*(int *)(iVar4 + 4) + 0x2c80);
    }
    cVar14 = func_0x82b6f5d8(&local_1d0);
    if (cVar14 != '\0') {
      uVar9 = func_0x82e4d6d0(auStack_170,*(undefined4 *)(iVar4 + 4),uVar19);
      FUN_82efcac0(&local_1d0,uVar9,0x50);
    }
    local_1b8 = (**(code **)(**(int **)(iVar4 + 4) + 0x180))();
    iVar13 = *(int *)(iVar4 + 4);
    iVar2 = *(int *)(iVar13 + 0x6ee4);
    FUN_82efcac0(auStack_1e8,iVar2 + 0x368,0x18);
    cVar14 = func_0x82b97cc0(&local_1d0,*(undefined8 *)(iVar2 + 0x330),
                             *(undefined8 *)(iVar2 + 0x338),*(undefined8 *)(iVar2 + 0x340),
                             *(undefined8 *)(iVar2 + 0x348),*(undefined8 *)(iVar2 + 0x350),
                             *(undefined8 *)(iVar2 + 0x358),*(undefined8 *)(iVar2 + 0x360));
    if (cVar14 != '\0') {
      if (dVar21 < (double)*(float *)(iVar13 + 0x3f5c)) {
        func_0x82b975c8(iVar13);
        *(float *)(*(int *)(iVar4 + 4) + 0x3f5c) =
             -(DAT_833c80f0 * DAT_8333a044 - *(float *)(*(int *)(iVar4 + 4) + 0x3f5c));
        if ((double)*(float *)(*(int *)(iVar4 + 4) + 0x3f5c) < dVar21) {
          *(float *)(*(int *)(iVar4 + 4) + 0x3f5c) = (float)dVar21;
        }
      }
      puVar10[4] = (float)dVar21;
      *puVar10 = 0;
      puVar10[7] = (float)dVar21;
      puVar10[1] = 0;
      puVar10[2] = 0;
      puVar10[3] = 0xffffffff;
      puVar10[5] = 0;
      puVar10[6] = 0;
      puVar10[8] = 8;
      puVar10[9] = 1;
      puVar10[10] = 0;
      puVar10[0xb] = 0xffffffff;
      puVar10[0xc] = 0;
      puVar10[0xd] = 0;
      puVar10[0xe] = 0;
      puVar10[0xf] = 0xffffffff;
      puVar10[0x10] = 0xffffffff;
      puVar10[0x11] = 0xffffffff;
      puVar10[0x12] = 0;
      puVar10[0x13] = 0;
      return puVar10;
    }
    cVar14 = func_0x82904660(&local_1d0);
    if (((cVar14 != '\0') && (iVar11 != 0)) &&
       (((sVar1 = *(short *)(iVar11 + 4), sVar1 == 100 ||
         (((sVar1 == 0x68 || (sVar1 == 0x65)) || (sVar1 == 0x6b)))) || (sVar1 == 0x6c)))) {
      func_0x82ba28a0(0x403e000000000000,*(undefined4 *)(iVar4 + 4),0x15);
    }
    if (DAT_8333a0f8 != 0) {
      if (DAT_8333a0f8 != 1) {
        if (DAT_8333a0f8 != 2) goto LAB_82e60d80;
        local_180[0] = (longlong)DAT_8333a0fc;
        *(float *)(*(int *)(iVar4 + 4) + 0x3f5c) = (float)local_180[0];
      }
      func_0x82b975c8(*(undefined4 *)(iVar4 + 4));
    }
  }
  else {
    sVar1 = *(short *)(iVar11 + 4);
    if ((((sVar1 != 100) && (sVar1 != 0x68)) && (sVar1 != 0x65)) &&
       ((sVar1 != 0x6b && (sVar1 != 0x6c)))) {
      if (sVar1 == 0x69) {
        if (iVar13 == 0) {
          uVar20 = *(uint *)(iVar2 + 0x564);
          if (uVar20 != 0xffffffff) {
            iVar11 = (**(code **)(**(int **)(iVar4 + 4) + 0x17c))();
            if (iVar11 != 0) {
              uVar20 = (uint)LZCOUNT(uVar20) >> 5;
            }
            if (uVar20 == 0) {
              if ((uVar17 < 3) || (uVar17 == 7)) {
                uVar12 = (**(code **)(**(int **)(iVar4 + 4) + 0x17c))();
                uVar17 = (uint)LZCOUNT(uVar12) >> 5;
LAB_82e60760:
                *(uint *)(iVar2 + 0x564) = uVar17;
              }
            }
            else if (((uVar20 == 1) && (2 < uVar17)) && (uVar17 != 7)) {
              lVar8 = (**(code **)(**(int **)(iVar4 + 4) + 0x17c))();
              uVar17 = (uint)(lVar8 != 0);
              goto LAB_82e60760;
            }
            FUN_82efcac0(&local_1d0,(ulonglong)*(uint *)(iVar4 + 4) + 0x6130,0x50);
            local_1ac = 1;
            local_1b0 = 0x1e;
            local_1b8 = (**(code **)(**(int **)(iVar4 + 4) + 0x180))();
            goto LAB_82e60d80;
          }
        }
        else {
          if (*(int *)(iVar2 + 0x88) == 0) {
LAB_82e60a54:
            puVar10[4] = (float)dVar21;
            *puVar10 = 0;
            puVar10[7] = (float)dVar21;
            puVar10[1] = 0;
            puVar10[2] = 0;
            puVar10[3] = 0xffffffff;
            puVar10[5] = 0;
            puVar10[6] = 0;
            puVar10[8] = 8;
            puVar10[9] = 1;
            puVar10[10] = 0;
            puVar10[0xb] = 0xffffffff;
            puVar10[0xc] = 0;
            puVar10[0xd] = 0;
            puVar10[0xe] = 0;
            puVar10[0xf] = 0xffffffff;
            puVar10[0x10] = 0xffffffff;
            puVar10[0x11] = 0xffffffff;
            puVar10[0x12] = 0;
            puVar10[0x13] = 0;
            return puVar10;
          }
          uVar9 = FUN_82e48918(auStack_170,*(undefined4 *)(iVar4 + 4),uVar19);
          FUN_82efcac0(&local_1d0,uVar9,0x50);
        }
      }
      goto LAB_82e60b88;
    }
    if (*(int *)(iVar4 + 0x15c) == 0) {
      if (*(int *)(iVar4 + 0x158) == 0) {
        iVar13 = *(int *)(*(int *)(iVar4 + 4) + 0x3974);
        iVar18 = *(int *)(*(int *)(iVar4 + 4) + 0x3970);
        if (iVar13 == 2) {
          iVar13 = 1;
        }
        if (iVar18 == 2) {
          iVar18 = 1;
        }
        if (iVar13 != iVar18) {
          *(undefined4 *)(*(int *)(iVar4 + 4) + 0x3f4c) = 1;
          *(undefined4 *)(iVar2 + 0x1f0) = 0;
        }
        goto LAB_82e60b88;
      }
      bVar7 = false;
      bVar6 = false;
      if (((DAT_83574a08 == 0) ||
          (iVar11 = (**(code **)(**(int **)(iVar4 + 4) + 0xbc))(), iVar11 < 0)) || (9 < iVar11)) {
        iVar11 = 0;
      }
      else {
        iVar11 = *(int *)((iVar11 + 0x5f) * 4 + DAT_83574a08);
      }
      if ((iVar11 == 0) || (iVar11 = func_0x823d7f70(), iVar11 == 0)) {
        if (*(int *)(*(int *)(iVar4 + 4) + 0x398c) != 0) goto LAB_82e60910;
        iVar13 = func_0x82e3b498(param_2);
        iVar11 = *(int *)(iVar4 + 4);
        if (iVar13 != 0) goto LAB_82e60914;
        if ((*(int *)(iVar11 + 0x3994) != 0) &&
           (((*(int *)(iVar11 + 0x39a8) != 0 || (*(int *)(iVar11 + 0x39b8) != 0)) ||
            ((*(int *)(iVar11 + 0x3994) != 0 && (*(int *)(iVar11 + 0x39a4) != 0))))))
        goto LAB_82e60910;
        iVar13 = func_0x82e38f80(param_2);
        iVar11 = *(int *)(iVar4 + 4);
        if (iVar13 != 0) goto LAB_82e60914;
        altv207_13(auVar24,in_vs43);
        fVar3 = in_register_000103b0 * in_register_000103b0 +
                in_register_000103b4 * in_register_000103b4 +
                in_register_000103b8 * in_register_000103b8;
        pfVar5 = (float *)((int)local_180 + in_r0 & 0xfffffff0);
        *pfVar5 = fVar3;
        pfVar5[1] = fVar3;
        pfVar5[2] = fVar3;
        pfVar5[3] = fVar3;
        if (0.16000001 < local_180[0]._0_4_) goto LAB_82e60a54;
      }
      else {
        bVar7 = true;
LAB_82e60910:
        iVar11 = *(int *)(iVar4 + 4);
LAB_82e60914:
        bVar6 = bVar7;
        *(float *)(iVar11 + 0x2c78) = (float)dVar21;
        *(float *)(iVar11 + 0x2c74) = (float)dVar21;
        *(float *)(iVar11 + 0x2c70) = (float)dVar21;
        *(undefined4 *)(iVar11 + 0x2c7c) = 0x3f800000;
        iVar11 = *(int *)(iVar4 + 4);
        *(float *)(iVar11 + 0x2c68) = (float)dVar21;
        *(float *)(iVar11 + 0x2c64) = (float)dVar21;
        *(float *)(iVar11 + 0x2c60) = (float)dVar21;
        *(undefined4 *)(iVar11 + 0x2c6c) = 0x3f800000;
      }
      local_1c0 = (float)dVar21;
      local_1d0 = 0;
      local_1b4 = (float)dVar21;
      local_1cc = 0;
      local_1c8 = 0;
      local_1c4 = 0xffffffff;
      local_1bc = 0;
      local_1b8 = 0;
      local_1b0 = 8;
      local_1ac = 1;
      local_1a8 = 0;
      local_1a4 = 0xffffffff;
      local_1a0 = 0;
      local_19c = 0;
      local_198 = 0;
      local_194 = 0xffffffff;
      local_190 = 0xffffffff;
      local_18c = 0xffffffff;
      local_188 = 0;
      local_184 = 0;
      if (bVar6) {
        iVar11 = func_0x823d7f70(*(undefined4 *)(iVar4 + 4));
        if (iVar11 == 0) {
          func_0x82b7fe00(auStack_170,&local_1d0,0x30);
        }
        else {
          func_0x82b7fe00(auStack_170,&local_1d0,0x2f);
        }
      }
      else {
        if ((*(int *)(*(int *)(iVar4 + 4) + 0x39b8) == 0) &&
           (iVar11 = (**(code **)(**(int **)(iVar4 + 4) + 0x1ac))(), iVar11 == 0)) {
          iVar11 = func_0x82e38f80(param_2);
          piVar15 = *(int **)(iVar4 + 4);
          if (iVar11 != 0) goto LAB_82e60ad8;
          uVar9 = func_0x82e4f690(auStack_170);
        }
        else {
          piVar15 = *(int **)(iVar4 + 4);
LAB_82e60ad8:
          uVar9 = (**(code **)(*piVar15 + 0x20c))(auStack_170);
        }
        FUN_82efcac0(&local_1d0,uVar9,0x50);
      }
      local_1b8 = (**(code **)(**(int **)(iVar4 + 4) + 0x180))();
    }
    else {
      iVar11 = *(int *)(iVar4 + 4);
      *(float *)(iVar11 + 0x2c78) = (float)dVar21;
      *(float *)(iVar11 + 0x2c74) = (float)dVar21;
      *(float *)(iVar11 + 0x2c70) = (float)dVar21;
      *(undefined4 *)(iVar11 + 0x2c7c) = 0x3f800000;
      iVar11 = *(int *)(iVar4 + 4);
      *(float *)(iVar11 + 0x2c68) = (float)dVar21;
      *(float *)(iVar11 + 0x2c64) = (float)dVar21;
      *(float *)(iVar11 + 0x2c60) = (float)dVar21;
      *(undefined4 *)(iVar11 + 0x2c6c) = 0x3f800000;
      uVar9 = (**(code **)(**(int **)(iVar4 + 4) + 0x17c))();
      uVar9 = FUN_82e3c7c0(auStack_170,uVar9,uVar19);
      FUN_82efcac0(&local_1d0,uVar9,0x50);
      local_1ac = 1;
      local_1b0 = 10;
      local_1b8 = (**(code **)(**(int **)(iVar4 + 4) + 0x180))();
      iVar11 = *(int *)(*(int *)(iVar4 + 4) + 0x39f4);
      if (iVar11 != 0) {
        func_0x82df8598(iVar11,0,0,0x10,0);
      }
      func_0x82baa568(*(undefined4 *)(iVar4 + 4),10,0);
    }
  }
LAB_82e60d80:
  puVar16 = &local_1d0;
LAB_82e60d84:
  FUN_82efcac0(puVar10,puVar16,0x50);
  return puVar10;
}

