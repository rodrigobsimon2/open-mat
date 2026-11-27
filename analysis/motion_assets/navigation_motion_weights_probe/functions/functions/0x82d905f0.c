// rea decompile_all
// name: FUN_82d905f0
// address: 0x82d905f0
// body: available
// range: 0x82d905f0-0x82d90f33 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 51c90e607454e6e1c2aa41673657ca07efe5c92eeb320b030becc2fc75ceb184
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d907c0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82d90d3c to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82d90df4 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82d90f30 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_weights_probe/seeds.tsv (sha256 0d29c2fc7e4289891e26c675512f04299e241d195f247e1a57e9ab2560a363fa: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82d905f0(void)

{
  int *piVar1;
  float fVar2;
  float *pfVar3;
  bool bVar4;
  bool bVar5;
  float fVar6;
  int in_r0;
  int *piVar10;
  ulonglong uVar7;
  undefined4 *puVar11;
  int iVar12;
  int iVar13;
  undefined4 *puVar14;
  int iVar15;
  int iVar16;
  undefined8 uVar8;
  undefined8 uVar9;
  int iVar17;
  int iVar18;
  int iVar19;
  int *piVar20;
  ulonglong uVar21;
  uint uVar22;
  int iVar23;
  longlong lVar24;
  double dVar25;
  undefined8 uVar26;
  undefined8 uVar27;
  double dVar28;
  double dVar29;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar30 [16];
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  undefined1 auVar31 [16];
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  int local_150;
  uint local_14c;
  int local_148 [2];
  float local_140 [2];
  ulonglong local_138;
  undefined4 local_130;
  int local_12c;
  float local_120 [2];
  float local_118;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  float local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  float local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  
  FUN_82efc8d0();
  piVar10 = (int *)FUN_82efd1b8();
  local_12c = piVar10[0x1c8a];
  if ((local_12c == 0) || (piVar10[0x154a] == 0)) goto LAB_82d90f24;
  uVar7 = (**(code **)(*piVar10 + 0x128))();
  local_130 = (undefined4)uVar7;
  if (((uVar7 & 0xffffffff) == 0) ||
     ((((puVar11 = (undefined4 *)func_0x82d62e58(uVar7,0), puVar11 == (undefined4 *)0x0 ||
        (piVar1 = (int *)*puVar11, piVar1 == (int *)0x0)) ||
       (iVar12 = func_0x82ba4bd8(piVar1), iVar12 == 0)) ||
      ((*(int *)(piVar10[0x154a] + 0x1c) == *(int *)(piVar10[0x154a] + 0x18) ||
       (iVar13 = (**(code **)(*piVar10 + 0xb8))(piVar10), iVar13 != 0)))))) goto LAB_82d90f24;
  lVar24 = 0;
  iVar13 = puVar11[1];
  bVar5 = false;
  uVar7 = (**(code **)(*piVar1 + 0x128))(piVar1);
  if ((uVar7 & 0xffffffff) == 0) {
    puVar14 = (undefined4 *)0x0;
    iVar15 = 0;
  }
  else {
    puVar14 = (undefined4 *)func_0x82d62e58(uVar7,1);
    iVar15 = func_0x82d62e58(uVar7,0);
  }
  if (iVar13 == 2) {
    bVar4 = true;
    if ((piVar10[0xf45] != 0) ||
       ((piVar10[0xf41] != 0 && ((piVar10[0xf43] == 1 || (piVar10[0xf43] == 0x32)))))) {
      bVar4 = false;
    }
    iVar16 = func_0x82c8be68(piVar10);
    if ((((*(int *)(iVar16 + 0x130) == 0) ||
         (iVar16 = func_0x82c8be68(piVar10), 1 < *(uint *)(iVar16 + 300))) && (bVar4)) &&
       (((*(int *)(iVar12 + 0xc2c) != 0 && ((uVar7 & 0xffffffff) != 0)) &&
        ((puVar14 != (undefined4 *)0x0 && ((iVar15 != 0 && ((int *)*puVar14 == piVar10)))))))) {
      bVar5 = true;
      if (piVar1[0xc90] != 0) goto LAB_82d90f24;
      if (*(int *)(iVar12 + 0xc44) != 0) {
        FUN_82efd204();
        FUN_82efc920();
        return;
      }
    }
    else if (piVar1[0xc90] != 0) goto LAB_82d90f24;
  }
  iVar15 = func_0x82c629a0(piVar1);
  if (iVar15 == 0) goto LAB_82d90f24;
  piVar10[0xfc0] = 0;
  piVar10[0xc99] = 0;
  piVar10[0xe4b] = 0x41000000;
  if (iVar13 != 2) goto LAB_82d90f24;
  local_138 = *(ulonglong *)(puVar11 + 0xe);
  auVar31 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  dVar28 = (double)(float)piVar10[0xf70];
  altv207_13(in_vs32,in_vs40);
  fVar2 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  auVar30 = vectorConvertFromSignedFixedPoint128(auVar31,1);
  dVar29 = 0.0;
  auVar31 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
  auVar31 = vectorMultiplyAddFloatingPoint(in_vs32,auVar31,in_vs32);
  vectorConditionalSelect(auVar31,in_vs43,in_vs41);
  pfVar3 = (float *)((int)local_140 + in_r0 & 0xfffffff0);
  *pfVar3 = fVar2 * auVar30._0_4_;
  pfVar3[1] = fVar2 * auVar30._4_4_;
  pfVar3[2] = fVar2 * auVar30._8_4_;
  pfVar3[3] = fVar2 * auVar30._12_4_;
  local_138 = local_138 & 0xffffffff00000000;
  altv207_13(auVar31,in_vs37);
  puVar11 = (undefined4 *)((int)local_120 + in_r0 & 0xfffffff0);
  *puVar11 = in_register_000103b0;
  puVar11[1] = in_register_000103b4;
  puVar11[2] = in_register_000103b8;
  puVar11[3] = in_vr59;
  iVar13 = (**(code **)(*piVar1 + 8))(piVar1,0xffffffffffffffff,local_140);
  local_140[0] = (float)((ulonglong)*(undefined8 *)(piVar10 + 0x14) >> 0x20);
  fVar6 = local_140[0];
  local_138._0_4_ = (float)((ulonglong)*(undefined8 *)(piVar10 + 0x16) >> 0x20);
  fVar2 = local_138._0_4_;
  local_140[0] = (float)((ulonglong)*(undefined8 *)(iVar13 + 0x30) >> 0x20);
  local_138._0_4_ = (float)((ulonglong)*(undefined8 *)(iVar13 + 0x38) >> 0x20);
  fVar2 = local_138._0_4_ - fVar2;
  local_138 = *(undefined8 *)(iVar13 + 0x38);
  dVar25 = (double)FUN_82efda48((double)(local_140[0] - fVar6),-(double)fVar2);
  uVar26 = func_0x827a47f8((double)(float)(dVar28 - (double)(float)dVar25));
  dVar25 = (double)FUN_82efda48(-(double)local_120[0],(double)local_118);
  uVar27 = func_0x827a47f8((double)(float)((double)(float)dVar25 - dVar28));
  local_100 = (float)dVar29;
  local_f4 = (float)dVar29;
  local_110 = 0;
  local_10c = 0;
  local_108 = 0;
  local_104 = 0xffffffff;
  local_fc = 0;
  local_f8 = 0;
  local_f0 = 8;
  local_ec = 1;
  local_e8 = 0;
  local_e4 = 0xffffffff;
  local_e0 = 0;
  local_dc = 0;
  local_d8 = 0;
  local_d4 = 0xffffffff;
  local_d0 = 0xffffffff;
  local_cc = 0xffffffff;
  local_c8 = 0;
  local_c4 = 0;
  FUN_82efcac0(&local_110,iVar12 + 0x330,0x50);
  iVar15 = func_0x82b9c870(piVar1,&local_110);
  iVar13 = piVar1[0xc10];
  uVar8 = func_0x82efa298(iVar13);
  piVar1[0xc90] = 1;
  piVar1[0xc92] = 1;
  piVar10[0x1b23] = piVar1[0x1b1b];
  dVar25 = dVar29;
  if (piVar10[0x1b0e] != 0) {
    dVar25 = 45.0;
  }
  piVar10[0x1b21] = (int)(float)dVar25;
  piVar1[0xca3] = 0;
  piVar1[0xca4] = (int)(float)dVar29;
  local_148[0] = 0;
  uVar9 = func_0x82dbc430(piVar10[0x154a],piVar1,local_148);
  iVar16 = (int)uVar9;
  if (iVar16 == 2) {
    if (local_148[0] == 0) {
      piVar10[0x14e7] = 1;
    }
    else {
      piVar10[0x14e7] = 2;
    }
  }
  uVar7 = 0xffffffffffffffff;
  local_14c = 0xffffffff;
  local_150 = -1;
  if ((piVar1[0x1b32] == 0) && (piVar1[0x1b33] == 0)) {
    func_0x82d90458(piVar10,&local_14c,&local_150,uVar8,uVar9);
    uVar21 = (ulonglong)local_14c;
LAB_82d90a78:
    if (((int)uVar21 == -1) && (uVar7 = uVar21, local_150 == -1)) goto LAB_82d90a88;
    iVar23 = 1;
  }
  else {
    uVar21 = (ulonglong)(uint)piVar1[0x14ff];
    if ((piVar1[0x14ff] != 0xffffffff) ||
       (uVar21 = (ulonglong)(uint)piVar1[0x1531], piVar1[0x1531] != 0xffffffff)) goto LAB_82d90a78;
LAB_82d90a88:
    iVar23 = 0;
    uVar21 = uVar7;
  }
  uVar7 = func_0x82d89840(piVar10);
  piVar20 = piVar10;
  if (((((piVar10[0x1b0e] != 0) && (piVar10[0x1b18] != -1)) || (piVar1[0x1b32] != 0)) ||
      (piVar1[0x1b33] != 0)) && (DAT_83574a08 != 0)) {
    piVar20 = piVar1;
  }
  if (piVar20 != (int *)0x0) {
    if (piVar20[0x14e9] == 0) {
      if (piVar20[0x151b] != 0) {
        uVar7 = -(ulonglong)((ulonglong)(uint)piVar20[0x1531] != 0xffffffffffffffff) & uVar7;
      }
    }
    else if (((piVar20[0x14ff] == -1) && (1 < piVar20[0x14e8])) && (piVar20[0x14e8] < 4)) {
      uVar7 = 0;
    }
    piVar20[0xc62] = 1;
  }
  uVar8 = func_0x82d8b9f8(uVar27,piVar10,iVar15,local_120);
  func_0x82d89648(piVar10,uVar8,uVar7,iVar23);
  iVar17 = func_0x82d8bd10(piVar10,iVar23,uVar9);
  local_150 = 0;
  iVar18 = 0;
  if (iVar15 == 0) {
    uVar22 = 0;
    iVar19 = 0;
  }
  else {
    uVar22 = *(uint *)(iVar15 + 0x78) >> 4 & 0xf;
    iVar19 = (int)(*(uint *)(iVar15 + 0x48) << 0x10 | *(uint *)(iVar15 + 0x48) >> 0x10) >> 0x1c;
  }
  func_0x82d89930(piVar10,iVar19,uVar22,&local_150);
  if (local_150 != 0) {
    iVar18 = func_0x82d8af28(piVar10);
    if (iVar18 == 0) {
      piVar10[0xc96] = 0;
    }
    else {
      if (piVar10[0xc96] == 0) {
        func_0x82c9af98(piVar10);
      }
      piVar10[0xc96] = 1;
    }
  }
  iVar19 = func_0x82ba5228(piVar10);
  if (((iVar19 != 0) && (iVar17 == 0)) &&
     ((iVar15 != 0 && ((*(uint *)(iVar15 + 0x78) & 0xf0) != 0)))) {
    piVar10[0xca2] = 1;
  }
  if ((piVar10[0x1bb3] != 0) && (iVar18 == 0)) {
    func_0x82c00b38(piVar10[0x1bb3],0);
  }
  if (iVar23 == 0) {
    iVar12 = func_0x82b9c870(piVar1,iVar12 + 0x330);
    uVar22 = 0;
    if (iVar12 != 0) {
      uVar22 = (uint)LZCOUNT((*(byte *)(iVar12 + 0x24) & 0x1f) - 0x12) >> 5;
    }
    if ((int)uVar7 == 3) {
      iVar12 = 1;
    }
    else {
      if ((int)uVar7 != 4) goto LAB_82d90dc0;
      iVar12 = 2;
    }
    if (((uVar22 == 0) || (piVar10[0x2ed] == 0)) || (*(int *)(piVar10[0x2ed] + 0xbb78) == 0)) {
LAB_82d90d24:
      piVar10[0xe4b] = (int)(float)dVar29;
      piVar1[0xc90] = 0;
      piVar1[0xc92] = 0;
      FUN_82efd204();
      FUN_82efc920();
      return;
    }
    piVar20 = (int *)func_0x82ba4bd8(piVar10);
    if (piVar20 != (int *)0x0) {
      dVar28 = (double)(float)piVar20[0xc];
      dVar25 = (double)(**(code **)(*piVar20 + 0x30))(piVar20,0x21);
      if (dVar28 < dVar25) goto LAB_82d90d24;
    }
    if (*(float *)((iVar12 + 1) * 4 + *(int *)(piVar10[0x2ed] + 0xbb78)) < 100.0) goto LAB_82d90d24;
    uVar7 = 2;
  }
  else {
    if (piVar10[0xe7d] != 0) {
      func_0x82df8598(piVar10[0xe7d],0,0,2,0);
    }
    uVar22 = piVar10[0x199];
    if (((-1 < (int)uVar22) && ((int)uVar22 < 2)) &&
       (*(int *)((int)(((ulonglong)uVar22 + 1 & 0xffffffff) << 2) + DAT_83574a68) != 0)) {
      if (((int)uVar22 < 0) || (1 < (int)uVar22)) {
        iVar12 = 0;
      }
      else {
        iVar12 = *(int *)((int)(((ulonglong)uVar22 + 1 & 0xffffffff) << 2) + DAT_83574a68);
      }
      *(undefined4 *)(iVar12 + 0xdd0) = 1;
    }
  }
LAB_82d90dc0:
  if (-2 < iVar16) {
    if (iVar16 < 2) {
      iVar12 = func_0x82dbc458(piVar10[0x154a],piVar1);
      if (iVar12 != 0) goto LAB_82d90f24;
      if (bVar5) {
        iVar12 = func_0x82c62ab8(piVar1,puVar14,uVar21);
        if (iVar12 == 0) {
          piVar1[0xc90] = 0;
          piVar1[0xc92] = 0;
          if (piVar1[0xc8e] == 0) goto LAB_82d90f24;
        }
        else {
          uVar7 = -(ulonglong)(uVar7 == 0xffffffffffffffff) & uVar7;
        }
      }
    }
    else if (iVar16 == 2) {
      func_0x82b6f028(DAT_8344ac80,piVar10[0x199]);
      FUN_82efd204();
      FUN_82efc920();
      return;
    }
  }
  piVar10[0xc9d] = 1;
  if (piVar1[0xc68] != 0) {
    piVar1[0xc6a] = piVar1[0xc68];
    piVar1[0xc68] = 0;
  }
  piVar10[0xe27] = piVar10[0xe26];
  piVar10[0xe2a] = piVar10[0xbdd];
  if ((DAT_835769e0 != 0) && (puVar14 != (undefined4 *)0x0)) {
    func_0x82bc43c0(DAT_835769e0,puVar14 + 8,piVar10[0xbd9]);
  }
  do {
    func_0x82d77e28(piVar10,0,lVar24,0);
    lVar24 = lVar24 + 1;
  } while ((int)lVar24 < 6);
  (**(code **)(*piVar10 + 0x1a0))
            (uVar26,uVar27,piVar10,piVar1,uVar7,iVar15,&local_110,local_120,iVar13,uVar8);
LAB_82d90f24:
  FUN_82efd204();
  FUN_82efc920();
  return;
}

