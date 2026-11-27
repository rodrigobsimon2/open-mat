// rea decompile_all
// name: entry
// address: 0x82cb92b0
// body: available
// range: 0x82cb92b0-0x82cb97bf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ccf8853d90cae5ebd958ffe6c3463930b1e15c02fff87796222b68db1cc9680
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_gesture_probe/seeds.tsv (sha256 dbd0ce61646c9d40f719b9bc303ca92ea289161b9161aad27ac56e4ec6bb279e: 34 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 33 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined4 * entry(undefined8 param_1,undefined8 param_2,int param_3)

{
  float fVar1;
  int iVar2;
  int *piVar3;
  float *pfVar4;
  undefined4 *puVar5;
  int in_r0;
  ulonglong uVar6;
  undefined4 *puVar8;
  undefined8 uVar7;
  undefined8 *puVar9;
  int iVar10;
  longlong lVar11;
  undefined4 uVar12;
  longlong lVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  undefined1 in_vs32 [16];
  undefined1 auVar17 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 auVar18 [16];
  undefined1 auVar19 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar20 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs61 [16];
  float in_register_000100d0;
  float in_register_000100d4;
  float in_register_000100d8;
  float in_vr13;
  undefined4 in_register_00010330;
  undefined4 in_register_00010334;
  undefined4 in_register_00010338;
  undefined4 in_vr51;
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_vr53;
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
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
  undefined1 auVar21 [16];
  longlong lStack_140;
  undefined8 uStack_138;
  undefined1 auStack_130 [8];
  undefined8 uStack_128;
  undefined4 auStack_d0 [10];
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_78;
  
  uVar6 = ZEXT48(&stack0x00000000);
  puVar8 = (undefined4 *)FUN_82efc8fc();
  *puVar8 = 0;
  puVar8[1] = 0;
  dVar16 = 0.0;
  puVar8[2] = 0;
  puVar8[4] = 0;
  puVar8[3] = 0xffffffff;
  puVar8[7] = 0;
  puVar8[5] = 0;
  puVar8[6] = 0;
  puVar8[8] = 8;
  puVar8[9] = 1;
  puVar8[10] = 0;
  puVar8[0xb] = 0xffffffff;
  puVar8[0xc] = 0;
  puVar8[0xd] = 0;
  puVar8[0xe] = 0;
  puVar8[0xf] = 0xffffffff;
  puVar8[0x10] = 0xffffffff;
  puVar8[0x11] = 0xffffffff;
  puVar8[0x12] = 0;
  puVar8[0x13] = 0;
  piVar3 = (int *)param_2;
  if (piVar3[0x1da1] != 0) {
    return puVar8;
  }
  if (piVar3[0xbb9] < 0) {
    if (piVar3[0x1d59] == 0) {
      auVar21 = vectorSplatImmediateSignedWord128(0);
      iVar10 = piVar3[0x1d46];
      iVar2 = piVar3[0x1d47];
      vectorUnpackD3D128(auVar21,4);
      lStack_140 = *(longlong *)(iVar10 + 0x50);
      uVar7 = *(undefined8 *)(iVar10 + 0x58);
      auVar17 = vectorReciprocalEstimateFloatingPoint(in_vs43);
      uStack_128 = *(undefined8 *)(iVar2 + 0x58);
      altv207_13(auVar17,in_vs37);
      altv207_13(auVar17,in_vs38);
      auVar18 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar17,in_vs41);
      pfVar4 = (float *)((int)&lStack_140 + in_r0 & 0xfffffff0);
      *pfVar4 = in_register_000103c0 + in_register_000103b0;
      pfVar4[1] = in_register_000103c4 + in_register_000103b4;
      pfVar4[2] = in_register_000103c8 + in_register_000103b8;
      pfVar4[3] = in_vr60 + in_vr59;
      altv207_13(auVar17,in_vs36);
      altv207_13(in_vs61,auVar18);
      auVar18 = vectorMultiplyAddFloatingPoint(auVar17,auVar18,auVar17);
      auVar20 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar18,in_vs41);
      auVar19 = vectorCompareEqualToFloatingPoint(auVar18,auVar18);
      auVar18 = vectorMultiplyAddFloatingPoint(auVar18,auVar20,auVar18);
      vectorConditionalSelect(auVar17,auVar18,auVar19);
      auVar17._8_8_ = auVar21._8_8_;
      auVar17._4_4_ = in_register_00010394 * in_register_000100d4;
      auVar17._0_4_ = in_register_00010390 * in_register_000100d0;
      auVar19._0_8_ = auVar17._0_8_;
      auVar19._8_4_ = in_register_00010398 * in_register_000100d8;
      auVar19._12_4_ = in_vr57 * in_vr13;
      *(undefined1 (*) [16])(in_r0 + (int)(uVar6 - 0x130) & 0xfffffff0) = auVar19;
      pfVar4 = (float *)(in_r0 + (int)(uVar6 - 0x140) & 0xfffffff0);
      *pfVar4 = in_register_00010390 * in_register_000100d0 - in_register_000103d0;
      pfVar4[1] = in_register_00010394 * in_register_000100d4 - in_register_000103d4;
      pfVar4[2] = in_register_00010398 * in_register_000100d8 - in_register_000103d8;
      pfVar4[3] = in_vr57 * in_vr13 - in_vr61;
      uStack_138 = CONCAT44((int)((ulonglong)uVar7 >> 0x20),uStack_128._4_4_);
      altv207_13(auVar18,in_vs58);
      puVar5 = (undefined4 *)((int)&lStack_140 + in_r0 & 0xfffffff0);
      *puVar5 = in_register_00010370;
      puVar5[1] = in_register_00010374;
      puVar5[2] = in_register_00010378;
      puVar5[3] = in_vr55;
      puVar9 = (undefined8 *)
               func_0x82cb6c88(uVar6 - 0x70,uVar6 - 0x140,uVar6 - 0x140,uVar6 - 0x130,uVar6 - 0x140,
                               iVar2 + 0x50,uVar6 - 0x130,iVar10 + 0x50);
      lVar13 = uVar6 - 0x130;
      lVar11 = uVar6 - 0x130;
      *(undefined8 *)lVar13 = *puVar9;
      uStack_128 = puVar9[1];
    }
    else {
      lVar13 = *(longlong *)(piVar3 + 0x1d60);
      uStack_138 = *(undefined8 *)(piVar3 + 0x1d62);
      puVar9 = (undefined8 *)0x50;
      altv207_13(in_vs61,in_vs39);
      altv207_13(in_vs32,in_vs40);
      pfVar4 = (float *)((uint)(auStack_130 + in_r0) & 0xfffffff0);
      *pfVar4 = in_register_00010350 - in_register_00010360;
      pfVar4[1] = in_register_00010354 - in_register_00010364;
      pfVar4[2] = in_register_00010358 - in_register_00010368;
      pfVar4[3] = in_vr53 - in_vr54;
      uStack_128 = CONCAT44(uStack_128._0_4_,uStack_138._4_4_);
      lVar11 = uVar6 - 0x80;
      altv207_13(in_vs32,in_vs59);
      puVar5 = (undefined4 *)((int)&lStack_140 + in_r0 & 0xfffffff0);
      *puVar5 = in_register_00010330;
      puVar5[1] = in_register_00010334;
      puVar5[2] = in_register_00010338;
      puVar5[3] = in_vr51;
      lStack_140 = lVar13;
      uStack_78 = uStack_138;
    }
    dVar14 = (double)func_0x82c60a10(param_2,lVar11,0,lVar13,puVar9);
    dVar15 = (double)FUN_82efda48((double)lStack_140._0_4_,-(double)uStack_138._0_4_);
    fVar1 = (float)dVar15 - (float)piVar3[0xf6f];
  }
  else {
    dVar14 = (double)func_0x82c5e9d8(param_2,piVar3[0xbb9],0);
    dVar15 = (double)func_0x82c5e8f8(param_2,1);
    fVar1 = (float)(dVar15 - (double)(float)piVar3[0xf6f]);
  }
  dVar15 = (double)func_0x827a47f8((double)fVar1);
  iVar10 = (**(code **)(*piVar3 + 0x17c))(param_2);
  if (iVar10 != 0) {
    dVar15 = -dVar15;
  }
  if (ABS(dVar15) < 0.5235987901687622) {
    return puVar8;
  }
  if (param_3 == 0) {
    if (100.0 <= dVar14) {
      if (150.0 <= dVar14) goto LAB_82cb95b8;
      if (ABS(dVar15) < 1.0471975803375244) {
        return puVar8;
      }
      fVar1 = 0.666;
    }
    else {
      if (ABS(dVar15) < 1.5707963705062866) {
        return puVar8;
      }
      fVar1 = 0.5;
    }
    dVar15 = (double)(float)(dVar15 * (double)fVar1);
  }
LAB_82cb95b8:
  auStack_d0[0] = 0x7a219;
  auStack_d0[7] = 0x7a220;
  auStack_d0[1] = 0x7a21a;
  auStack_d0[2] = 0x7a21b;
  auStack_d0[3] = 0x7a21c;
  auStack_d0[4] = 0x7a21d;
  auStack_d0[5] = 0x7a21e;
  auStack_d0[6] = 0x7a21f;
  uStack_a8 = 0;
  uStack_a0 = 0;
  uStack_98 = 0;
  if (piVar3[0x1d5b] == 0) {
    if (dVar15 <= dVar16) {
      if (dVar15 <= -1.1780972480773926) {
        if (dVar15 <= -1.9634954929351807) {
          if (dVar15 <= -2.7488937377929688) {
            func_0x82b7fe00(uVar6 - 0x120,puVar8,auStack_d0[param_3 * 8 + 7]);
            if (piVar3[0x1d5a] < 1) {
              return puVar8;
            }
            uVar12 = auStack_d0[param_3 * 8 + 5];
            goto LAB_82cb979c;
          }
          func_0x82b7fe00(uVar6 - 0x120,puVar8,auStack_d0[param_3 * 8 + 6]);
          if (piVar3[0x1d5a] < 1) {
            return puVar8;
          }
        }
        uVar12 = auStack_d0[param_3 * 8 + 5];
      }
      else {
        uVar12 = auStack_d0[param_3 * 8 + 4];
      }
    }
    else {
      if (dVar15 < 1.1780972480773926) {
        uVar12 = auStack_d0[param_3 * 8];
        lVar11 = uVar6 - 0xd0;
        goto LAB_82cb97a4;
      }
      if (dVar15 < 1.9634954929351807) {
        uVar12 = auStack_d0[param_3 * 8 + 1];
        lVar11 = uVar6 - 0xd0;
        goto LAB_82cb97a4;
      }
      if (2.7488937377929688 <= dVar15) {
        func_0x82b7fe00(uVar6 - 0x120,puVar8,auStack_d0[param_3 * 8 + 3]);
        if (piVar3[0x1d5a] < 1) {
          return puVar8;
        }
        uVar12 = auStack_d0[param_3 * 8 + 1];
      }
      else {
        func_0x82b7fe00(uVar6 - 0x120,puVar8,auStack_d0[param_3 * 8 + 2]);
        if (piVar3[0x1d5a] < 1) {
          return puVar8;
        }
        uVar12 = auStack_d0[param_3 * 8 + 1];
      }
    }
  }
  else {
    if (dVar16 < dVar15) {
      lVar11 = uVar6 - 0x120;
      if (1.1780972480773926 <= dVar15) {
        uVar12 = 0x7a223;
      }
      else {
        uVar12 = 0x7a222;
      }
      goto LAB_82cb97a4;
    }
    if (dVar15 <= -1.1780972480773926) {
      uVar12 = 0x7a224;
    }
    else {
      uVar12 = 0x7a225;
    }
  }
LAB_82cb979c:
  lVar11 = uVar6 - 0x120;
LAB_82cb97a4:
  func_0x82b7fe00(lVar11,puVar8,uVar12);
  return puVar8;
}

