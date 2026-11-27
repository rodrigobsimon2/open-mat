// rea decompile_all
// name: FUN_82b82e08
// address: 0x82b82e08
// body: available
// range: 0x82b82e08-0x82b83af3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d432542687c9a4e352db95efd92f608551191b01ba67b1e37db9de9b5d335462
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82b82e60 to 0x82efc928 FUN_82efc928 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82b82e7c to 0x82efc928 FUN_82efc928 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82b82ea8 to 0x82efc928 FUN_82efc928 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82b83af0 to 0x82efc928 FUN_82efc928 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_player_probe/seeds.tsv (sha256 f741489211662300ff031e53017eaf98847df97bd6658155bc62d01adda65390: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b82e08(void)

{
  bool bVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  bool bVar5;
  bool bVar6;
  int *piVar8;
  int iVar9;
  int *piVar10;
  undefined8 uVar7;
  int *piVar11;
  bool bVar12;
  undefined4 uVar13;
  int *piVar14;
  ulonglong uVar15;
  longlong lVar16;
  uint *puVar17;
  longlong lVar18;
  longlong lVar19;
  double dVar20;
  double dVar21;
  uint local_210 [8];
  undefined4 local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  undefined4 local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined4 local_1d4;
  undefined4 local_1d0;
  undefined4 local_1cc;
  float local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  float local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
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
  undefined4 local_180;
  undefined4 local_17c;
  undefined8 local_178;
  int local_170 [20];
  undefined8 local_120;
  undefined8 local_118;
  undefined8 local_110;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined8 local_b0;
  undefined8 local_a8;
  undefined8 local_a0;
  undefined4 local_98;
  undefined4 local_94;
  
  piVar8 = (int *)FUN_82efc8d8();
  iVar9 = piVar8[0xf44];
  if (iVar9 < 0x1f8) {
    if (iVar9 < 500) {
      if (iVar9 < 0xcc) {
        if ((iVar9 < 200) && (iVar9 != -1)) {
          if (iVar9 < 100) goto LAB_82b83ae8;
          if (0x67 < iVar9) {
            FUN_82efc928();
            return;
          }
        }
      }
      else {
        if (iVar9 < 300) goto LAB_82b83ae8;
        if (0x12f < iVar9) {
          FUN_82efc928();
          return;
        }
      }
    }
  }
  else if (iVar9 < 0x2714) {
    if (iVar9 < 10000) {
      if (iVar9 < 1000) goto LAB_82b83ae8;
      if (0x3ee < iVar9) {
        FUN_82efc928();
        return;
      }
    }
  }
  else if ((iVar9 < 0x2774) || (0x2777 < iVar9)) goto LAB_82b83ae8;
  piVar14 = piVar8 + 0x5f;
  lVar18 = 10;
  piVar11 = piVar14;
  do {
    if (*piVar11 != 0) {
      func_0x82c5ccc0();
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  lVar18 = 10;
  piVar11 = piVar14;
  do {
    if (((int *)*piVar11 != (int *)0x0) &&
       (iVar9 = (**(code **)(*(int *)*piVar11 + 0x128))(), iVar9 != 0)) {
      piVar10 = (int *)(**(code **)(*(int *)*piVar11 + 0x128))();
      (**(code **)(*piVar10 + 0x20))();
      uVar7 = (**(code **)(*(int *)*piVar11 + 0x128))();
      func_0x82d629d0(uVar7,0,0);
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  lVar18 = 10;
  piVar11 = piVar14;
  do {
    if (*piVar11 != 0) {
      func_0x82d673a8();
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  lVar18 = 2;
  piVar11 = piVar14;
  do {
    if (*piVar11 != 0) {
      func_0x82b63f48();
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  lVar18 = 2;
  piVar11 = piVar14;
  do {
    if ((*piVar11 != 0) && (iVar9 = func_0x82d76990(), iVar9 != 0)) {
      *(undefined4 *)(*piVar11 + 0x6f40) = 1;
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  lVar18 = 2;
  piVar11 = piVar14;
  do {
    if (*piVar11 != 0) {
      func_0x82c9ecf8();
      func_0x82c9f6c8(*piVar11);
      func_0x82c9a748(*piVar11);
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  lVar18 = 2;
  piVar11 = piVar14;
  do {
    if (*piVar11 != 0) {
      func_0x82d77ef8();
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  lVar18 = 10;
  piVar11 = piVar14;
  do {
    if (*piVar11 != 0) {
      func_0x82ba9cd8();
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  if (DAT_833deea8 == 0) {
    lVar18 = 10;
    piVar11 = piVar14;
    do {
      if (*piVar11 != 0) {
        func_0x82b9bb50();
      }
      lVar18 = lVar18 + -1;
      piVar11 = piVar11 + 1;
    } while (lVar18 != 0);
  }
  else {
    func_0x827a4d98();
    lVar18 = 10;
    piVar11 = piVar14;
    do {
      if (*piVar11 != 0) {
        func_0x82b9bb50();
      }
      lVar18 = lVar18 + -1;
      piVar11 = piVar11 + 1;
    } while (lVar18 != 0);
    func_0x827a4e18(DAT_833deea8);
  }
  lVar18 = 10;
  piVar11 = piVar14;
  do {
    if ((int *)*piVar11 != (int *)0x0) {
      (**(code **)(*(int *)*piVar11 + 0x144))();
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  lVar18 = 10;
  piVar11 = piVar14;
  do {
    if ((*piVar11 != 0) && (*(int *)(*piVar11 + 0x6f3c) != 0)) {
      iVar9 = (**(code **)(*(int *)*piVar11 + 0xbc))();
      if ((iVar9 < 0) || (9 < iVar9)) {
        iVar9 = 0;
      }
      else {
        iVar9 = piVar8[iVar9 + 0x5f];
      }
      func_0x82d73438(*(undefined4 *)(*piVar11 + 0x6f3c),iVar9);
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  piVar11 = piVar8 + 0x69;
  lVar18 = 10;
  do {
    if ((int *)*piVar11 != (int *)0x0) {
      (**(code **)(*(int *)*piVar11 + 0x144))();
      func_0x82b5cd98(*piVar11,1);
      (**(code **)(*(int *)*piVar11 + 0x10))();
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  piVar11 = piVar8 + 0x73;
  lVar18 = 10;
  do {
    if ((int *)*piVar11 != (int *)0x0) {
      (**(code **)(*(int *)*piVar11 + 0x144))();
      func_0x82b5cd98(*piVar11,1);
      (**(code **)(*(int *)*piVar11 + 0x10))();
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  if (piVar8[0xf42] != 0) {
    func_0x82d027f8();
  }
  if (piVar8[0xa4] != 0) {
    if (piVar8[0xa2] != 0) {
      func_0x82cf9db8();
    }
    func_0x82cffaa8(piVar8[0xa4]);
  }
  (**(code **)(*piVar8 + 0x48))(piVar8);
  if (DAT_83532804 != 0) {
    func_0x82ce51f8();
  }
  piVar10 = piVar8 + 0x8a;
  lVar18 = 10;
  piVar11 = piVar10;
  do {
    if ((int *)piVar8[*piVar11 + 0x5f] != (int *)0x0) {
      (**(code **)(*(int *)piVar8[*piVar11 + 0x5f] + 0x200))();
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  dVar21 = 0.0;
  if (DAT_83532804 != 0) {
    lVar18 = 10;
    piVar11 = piVar14;
    do {
      if ((*piVar11 != 0) && (*(int *)(*piVar11 + 0xbb4) != 0)) {
        func_0x82be1ad8();
      }
      lVar18 = lVar18 + -1;
      piVar11 = piVar11 + 1;
    } while (lVar18 != 0);
    dVar20 = dVar21;
    if (dVar21 < (double)DAT_8333a044) {
      dVar20 = (double)(float)((double)DAT_8333a044 / (double)DAT_833c80d4);
    }
    func_0x82ce52d8(dVar20,DAT_83532804,2);
    piVar8[0xf43] = 1;
  }
  lVar18 = 10;
  do {
    if (piVar8[*piVar10 + 0x5f] != 0) {
      func_0x82ca0628();
    }
    lVar18 = lVar18 + -1;
    piVar10 = piVar10 + 1;
  } while (lVar18 != 0);
  lVar18 = 10;
  piVar11 = piVar14;
  do {
    if (*piVar11 != 0) {
      func_0x82ca0978();
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  lVar18 = 10;
  piVar11 = piVar14;
  do {
    if (*piVar11 != 0) {
      func_0x828d5820();
    }
    lVar18 = lVar18 + -1;
    piVar11 = piVar11 + 1;
  } while (lVar18 != 0);
  bVar12 = false;
  iVar9 = 0;
  piVar11 = piVar8 + 0x60;
  lVar18 = 2;
  do {
    if ((piVar11[-1] != 0) && (iVar3 = *(int *)(piVar11[-1] + 0x31a8), iVar3 != 0)) {
      if (iVar3 == 1) {
        if (piVar8[0xd3] == 0) {
          bVar12 = true;
          iVar9 = 1;
        }
      }
      else {
        bVar12 = true;
      }
    }
    if ((*piVar11 != 0) && (iVar3 = *(int *)(*piVar11 + 0x31a8), iVar3 != 0)) {
      if (iVar3 == 1) {
        if (piVar8[0xd3] == 0) {
          bVar12 = true;
          iVar9 = 1;
        }
      }
      else {
        bVar12 = true;
      }
    }
    if ((piVar11[1] != 0) && (iVar3 = *(int *)(piVar11[1] + 0x31a8), iVar3 != 0)) {
      if (iVar3 == 1) {
        if (piVar8[0xd3] == 0) {
          bVar12 = true;
          iVar9 = 1;
        }
      }
      else {
        bVar12 = true;
      }
    }
    if ((piVar11[2] != 0) && (iVar3 = *(int *)(piVar11[2] + 0x31a8), iVar3 != 0)) {
      if (iVar3 == 1) {
        if (piVar8[0xd3] == 0) {
          bVar12 = true;
          iVar9 = 1;
        }
      }
      else {
        bVar12 = true;
      }
    }
    if ((piVar11[3] != 0) && (iVar3 = *(int *)(piVar11[3] + 0x31a8), iVar3 != 0)) {
      if (iVar3 == 1) {
        if (piVar8[0xd3] == 0) {
          bVar12 = true;
          iVar9 = 1;
        }
      }
      else {
        bVar12 = true;
      }
    }
    piVar11 = piVar11 + 5;
    lVar18 = lVar18 + -1;
  } while (lVar18 != 0);
  if (bVar12) {
    func_0x827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffe55b7cf6,3);
    func_0x82b33760();
    func_0x82b39510();
    piVar8[0xd3] = iVar9;
  }
  local_170[2] = 0;
  local_170[3] = 0;
  local_170[0] = 5;
  local_170[1] = 5;
  local_170[6] = 0;
  local_170[7] = 0;
  local_170[8] = 0;
  local_170[9] = 0;
  lVar18 = 0;
  local_170[10] = 0;
  local_170[0xb] = 0;
  local_170[0xc] = 0;
  lVar16 = 0;
  local_170[0xd] = 0;
  uVar15 = 0xf8d;
  local_170[0xe] = 5;
  local_170[0xf] = 5;
  local_170[0x10] = 0;
  local_170[0x11] = 0;
  local_120 = 0;
  local_118 = 0;
  local_110 = 0;
  local_108 = 0;
  local_104 = 0;
  local_100 = 3;
  local_fc = 3;
  local_f8 = 1;
  local_f4 = 0;
  local_e8 = 0;
  local_e0 = 0;
  local_d8 = 0;
  local_d0 = 0;
  local_cc = 0;
  local_c8 = 4;
  local_c4 = 3;
  local_c0 = 1;
  local_bc = 0;
  local_b0 = 0;
  local_a8 = 0;
  local_a0 = 0;
  local_98 = 0;
  local_94 = 0;
  do {
    lVar19 = 0;
    piVar11 = piVar14;
    do {
      iVar9 = *piVar11;
      if (iVar9 == 0) {
        iVar9 = 0;
LAB_82b8366c:
        bVar12 = false;
      }
      else {
        if (*(int *)(*(int *)(iVar9 + 0x6ee4) + 0x334) == 3) {
          uVar7 = func_0x82b9c7e8(iVar9,*(int *)(iVar9 + 0x6ee4) + 0x330);
          iVar9 = func_0x82b97330(iVar9,uVar7);
        }
        else {
          uVar7 = FUN_82b994e8();
          iVar9 = FUN_82b99578(iVar9,uVar7);
        }
        if ((iVar9 == 0) || ((*(short *)(iVar9 + 2) != 8 && (*(short *)(iVar9 + 2) != 9))))
        goto LAB_82b8366c;
        bVar12 = true;
      }
      if (((((iVar9 == 0) || (sVar2 = *(short *)(iVar9 + 2), sVar2 == 6)) || (sVar2 == 7)) ||
          ((sVar2 == 8 || (sVar2 == 9)))) ||
         ((sVar2 == 5 || ((sVar2 == 0xe || (bVar5 = true, sVar2 == 0xf)))))) {
        bVar5 = false;
      }
      bVar6 = false;
      if ((uVar15 & 0xffffffff) < 0xfac) {
        bVar1 = (int)lVar18 != 0;
        if ((lVar18 == 1 && bVar1) || ((lVar18 != 2 || !bVar1 && (bVar1)))) {
          if (!bVar12) goto LAB_82b83734;
          if (*piVar11 == 0) goto LAB_82b83718;
          uVar13 = *(undefined4 *)(*piVar11 + 0x38dc);
        }
        else {
          if (!bVar5) {
LAB_82b83734:
            *(undefined4 *)((int)local_170 + (int)((lVar16 + lVar19 & 0xffffffffU) << 2) + 0xc) = 0;
            goto LAB_82b83744;
          }
          if (*piVar11 == 0) {
LAB_82b83718:
            uVar13 = 0;
          }
          else {
            uVar13 = *(undefined4 *)(*piVar11 + 0x38dc);
          }
        }
        bVar6 = true;
        *(undefined4 *)((int)local_170 + (int)((lVar16 + lVar19 & 0xffffffffU) << 2) + 0xc) = uVar13
        ;
      }
LAB_82b83744:
      if ((((int)lVar19 < 2) && (bVar6)) && (DAT_8344ac98 != 0)) {
        func_0x82b89230(DAT_8344ac98,lVar19,
                        *(undefined4 *)
                         ((int)local_170 + (int)((lVar16 + lVar19 & 0xffffffffU) << 2) + 0xc));
      }
      iVar3 = (int)((uVar15 + lVar19 & 0xffffffff) << 2);
      iVar9 = *(int *)(iVar3 + (int)piVar8);
      if (iVar9 < 0) {
        iVar9 = 0;
      }
      else {
        iVar9 = iVar9 + -1;
      }
      lVar19 = lVar19 + 1;
      *(int *)(iVar3 + (int)piVar8) = iVar9;
      piVar11 = piVar11 + 1;
    } while ((int)lVar19 < 10);
    uVar15 = uVar15 + 10;
    lVar18 = lVar18 + 1;
    lVar16 = lVar16 + 0xe;
  } while ((int)uVar15 < 0xfb5);
  local_210[0] = 0x17;
  local_210[1] = 0x1a;
  local_210[2] = 0x34;
  lVar18 = 0;
  local_210[3] = 0x35;
  lVar16 = 0;
  iVar9 = 0;
  uVar15 = 0xf8d;
  puVar17 = local_210;
  do {
    lVar19 = 0;
    *(undefined4 *)((int)local_170 + iVar9 + 0x34) = 0;
    do {
      if ((uVar15 & 0xffffffff) < 0xfac) {
        bVar12 = (int)lVar18 != 0;
        if ((lVar18 == 1 && bVar12) || ((lVar18 != 2 || !bVar12 && (!bVar12)))) {
          iVar3 = *(int *)((int)local_170 + (int)((lVar19 + lVar16 & 0xffffffffU) << 2) + 0xc);
          if (0 < iVar3) {
            *(int *)((int)local_170 + iVar9 + 0x34) =
                 iVar3 + *(int *)((int)local_170 + iVar9 + 0x34);
          }
        }
        else if (*(int *)((int)local_170 + iVar9 + 4) <=
                 *(int *)((int)local_170 + (int)((lVar19 + lVar16 & 0xffffffffU) << 2) + 0xc)) {
          if ((DAT_8335645c & 1) == 0) {
            DAT_8335645c = DAT_8335645c | 1;
            DAT_83356458 = 0xffffffff;
          }
          local_1c8 = (float)dVar21;
          local_1bc = (float)dVar21;
          local_1d8 = 0;
          local_1d0 = 0;
          local_1c4 = 0;
          local_1c0 = 0;
          local_1b8 = 8;
          local_1b4 = 1;
          local_1b0 = 0;
          local_1ac = 0xffffffff;
          local_1a8 = 0;
          local_1a4 = 0;
          local_1a0 = 0;
          local_19c = 0xffffffff;
          local_198 = 0xffffffff;
          local_194 = 0xffffffff;
          local_190 = 0;
          local_18c = 0;
          local_1f0 = 0xffffffff;
          local_1e8 = 0;
          local_1e4 = 0xffffffff;
          local_1dc = 0;
          local_188 = 0xffffffff;
          local_184 = 0xffffffff;
          local_180 = 0xffffffff;
          local_17c = 0;
          local_178 = 0;
          if ((DAT_8335645c & 1) == 0) {
            DAT_8335645c = DAT_8335645c | 1;
            DAT_83356458 = 0xffffffff;
          }
          local_1ec = (undefined4)lVar19;
          local_1d4 = 0;
          local_1cc = 0xffffffff;
          local_1e0 = DAT_83356458;
          func_0x82b80278(piVar8,*puVar17,&local_1f0,1,0);
          *(int *)((int)((lVar19 + uVar15 & 0xffffffff) << 2) + (int)piVar8) =
               *(int *)((int)local_170 + iVar9) * DAT_833c80c0;
        }
      }
      lVar19 = lVar19 + 1;
    } while ((int)lVar19 < 10);
    uVar15 = uVar15 + 10;
    lVar18 = lVar18 + 1;
    iVar9 = iVar9 + 0x38;
    lVar16 = lVar16 + 0xe;
    puVar17 = puVar17 + 1;
  } while ((int)uVar15 < 0xfb5);
  puVar17 = local_210 + 4;
  local_210[4] = 0;
  lVar18 = 2;
  local_210[5] = 1;
  iVar9 = DAT_8344ac98;
  do {
    uVar4 = *puVar17;
    if (((0 < local_170[uVar4 * 0xe + 0xd]) && (iVar9 != 0)) && (*(int *)(iVar9 + 0x3864) != 0)) {
      func_0x82b80278(piVar8,local_210[uVar4],0,1,0);
      uVar15 = (ulonglong)uVar4 + 399;
      lVar16 = ((ulonglong)uVar4 + ((ulonglong)uVar4 & 0x3fffffff) * 4 & 0x7fffffff) * 2;
      iVar9 = local_170[uVar4 * 0xe];
      *(int *)((int)((lVar16 + 0xf8dU & 0xffffffff) << 2) + (int)piVar8) = iVar9 * DAT_833c80c0;
      *(int *)((int)((lVar16 + 0xf8eU & 0xffffffff) << 2) + (int)piVar8) = iVar9 * DAT_833c80c0;
      *(int *)((int)((lVar16 + 0xf8fU & 0xffffffff) << 2) + (int)piVar8) = iVar9 * DAT_833c80c0;
      *(int *)((int)((lVar16 + 0xf90U & 0xffffffff) << 2) + (int)piVar8) = iVar9 * DAT_833c80c0;
      *(int *)((int)((lVar16 + 0xf91U & 0xffffffff) << 2) + (int)piVar8) = iVar9 * DAT_833c80c0;
      *(int *)((int)((lVar16 + 0xf92U & 0xffffffff) << 2) + (int)piVar8) = iVar9 * DAT_833c80c0;
      *(int *)((int)((lVar16 + 0xf93U & 0xffffffff) << 2) + (int)piVar8) = iVar9 * DAT_833c80c0;
      *(int *)((int)((lVar16 + 0xf94U & 0xffffffff) << 2) + (int)piVar8) = iVar9 * DAT_833c80c0;
      *(int *)((int)((lVar16 + 0xf95U & 0xffffffff) << 2) + (int)piVar8) = iVar9 * DAT_833c80c0;
      *(int *)((int)((uVar15 + (uVar15 & 0x3fffffff) * 4 & 0xffffffff) << 3) + (int)piVar8) =
           iVar9 * DAT_833c80c0;
      iVar9 = DAT_8344ac98;
    }
    lVar18 = lVar18 + -1;
    puVar17 = puVar17 + 1;
  } while (lVar18 != 0);
LAB_82b83ae8:
  FUN_82efc928();
  return;
}

