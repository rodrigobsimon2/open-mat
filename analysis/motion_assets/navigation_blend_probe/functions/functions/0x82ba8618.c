// rea decompile_all
// name: FUN_82ba8618
// address: 0x82ba8618
// body: available
// range: 0x82ba8618-0x82ba922b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b22f5b7901afb08f9fd5763ad0ebb14d5a7aeb2015094d4ab79f684aab17c108
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ba89ac to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ba8a00 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ba8a54 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ba8aa8 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ba8afc to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ba8b50 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ba8ba4 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ba9228 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_probe/seeds.tsv (sha256 65a5e2bafb7b731416bf1a1b77e82f05ae1ed14f36b9bfa30a9696cda2f113c2: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba8618(undefined8 param_1,longlong param_2,undefined8 param_3,int param_4,
                 undefined4 param_5,longlong param_6)

{
  bool bVar1;
  bool bVar2;
  int *piVar3;
  bool bVar4;
  int *piVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  undefined4 uVar10;
  uint uVar11;
  char cVar13;
  uint uVar12;
  int iVar14;
  int *piVar15;
  undefined8 extraout_f1;
  undefined8 uVar16;
  double dVar17;
  double dVar18;
  undefined1 auStack_158 [28];
  int local_13c;
  int local_134;
  undefined4 local_12c;
  undefined4 local_120;
  undefined4 local_11c;
  undefined1 auStack_118 [24];
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  float local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  float local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  
  piVar5 = (int *)FUN_82efc8d4();
  if (piVar5[0x1079] == 0) {
    piVar5[0x1079] = 1;
  }
  if ((DAT_8335645c & 1) == 0) {
    DAT_8335645c = DAT_8335645c | 1;
    DAT_83356458 = 0xffffffff;
  }
  uVar16 = extraout_f1;
  puVar6 = (undefined4 *)func_0x82b9cb50(&local_11c,piVar5,param_2,&local_120,0);
  local_11c = *puVar6;
  iVar7 = 0;
  if ((piVar5[0x1bb9] != 0) && (piVar15 = *(int **)(piVar5[0x1bb9] + 0x278), piVar15 != (int *)0x0))
  {
    iVar7 = (**(code **)(*piVar15 + 0x18))(piVar15,local_11c,local_120);
  }
  func_0x82b97ad0(&local_11c,auStack_118);
  if (iVar7 == 0) {
    func_0x8223a598(&local_11c,0xffffffff82135178);
    if (((piVar5[0x1bb9] == 0) ||
        (piVar15 = *(int **)(piVar5[0x1bb9] + 0x278), piVar15 == (int *)0x0)) ||
       (iVar7 = (**(code **)(*piVar15 + 0x18))(piVar15,local_11c,0), iVar7 == 0)) goto LAB_82ba9218;
  }
  if ((piVar5[0xb9f] != 0) && (iVar7 == 1)) {
    iVar7 = 2;
  }
  if (piVar5[0x1b0e] != 0) goto LAB_82ba9218;
  iVar8 = piVar5[0xbb9];
  if ((iVar8 < 0) || (9 < iVar8)) {
    piVar15 = (int *)0x0;
  }
  else {
    piVar15 = *(int **)((iVar8 + 0x5f) * 4 + DAT_83574a08);
  }
  if (((1 < iVar7) && (piVar15 != (int *)0x0)) && (piVar15[0x1b0e] != 0)) goto LAB_82ba9218;
  bVar1 = false;
  bVar4 = false;
  piVar9 = (int *)0x0;
  if (((2 < iVar7) && (iVar8 = func_0x82b48070(), iVar8 != 0)) &&
     (piVar9 = (int *)func_0x82b7baa8(DAT_83574a08,0), piVar9 != (int *)0x0)) {
    bVar4 = true;
  }
  if ((1 < iVar7) && (piVar15 != (int *)0x0)) {
    iVar8 = func_0x82ba1540(piVar15,param_2);
    if (iVar8 == 0) {
      piVar15[0xf4c] = 0;
    }
    else {
      bVar1 = true;
    }
  }
  func_0x82ba47a0(piVar5,param_2);
  func_0x82ba4970(piVar5,param_2);
  piVar5[0x1d15] = 0;
  piVar5[0x1d17] = -1;
  piVar5[0x1d29] = -1;
  piVar5[0x1d2a] = 0;
  dVar18 = 0.0;
  piVar5[0x1d2b] = 0;
  piVar5[0x1d28] = 0;
  dVar17 = 16.0;
  piVar5[0x1b19] = 0;
  piVar5[0x1b10] = 0x41800000;
  piVar5[0x1b0f] = -1;
  *(undefined1 *)(piVar5[0x1bb9] + 0x4d0) = 0;
  *(undefined1 *)(piVar5[0x1bb9] + 0x4d1) = 0;
  piVar5[0x1b1b] = piVar5[0x199];
  piVar5[0x1b24] = 0;
  piVar5[0x1b1d] = -1;
  piVar5[0x1ba0] = 0;
  piVar5[0x1ba1] = 0;
  piVar5[0x1ba2] = 0;
  func_0x82754e60(piVar5[0x2fd],1,*(undefined4 *)(piVar5[0x2fd] + 0x154));
  if (piVar5[0x180e] == 2) {
    iVar8 = piVar5[0x180d];
  }
  else {
    iVar8 = -1;
  }
  piVar3 = (int *)param_2;
  if (piVar3[1] == 2) {
    iVar14 = *piVar3;
  }
  else {
    iVar14 = -1;
  }
  if (iVar8 != iVar14) {
    piVar5[0x180e] = 0;
    piVar5[0x1810] = -1;
  }
  iVar8 = piVar5[0x1bb3];
  if (((*(int *)(iVar8 + 0x150) != 0) && (piVar3[0x13] == 0)) && (*(int *)(iVar8 + 8) == -1)) {
    func_0x82c00b38(iVar8,0);
  }
  local_12c = param_5;
  if (iVar7 == 1) {
    if (5 < (param_6 - 1U & 0xffffffff)) {
      local_13c = 0;
      FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
      FUN_82c238a8(uVar16,piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                   *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),
                   *(undefined8 *)(piVar3 + 8),*(undefined8 *)(piVar3 + 10),
                   *(undefined8 *)(piVar3 + 0xc));
      FUN_82efc924();
      return;
    }
    bVar1 = (int)(param_6 - 1U) != 0;
    if (param_6 != 2 || !bVar1) {
      if (param_6 == 3 && bVar1) {
        local_13c = 0;
        local_134 = param_4;
        FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
        func_0x82c23d78(piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                        *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),
                        *(undefined8 *)(piVar3 + 8),*(undefined8 *)(piVar3 + 10),
                        *(undefined8 *)(piVar3 + 0xc));
        FUN_82efc924();
        return;
      }
      if (param_6 == 4 && bVar1) {
        local_13c = 0;
        local_134 = param_4;
        FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
        func_0x82c23f28(piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                        *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),
                        *(undefined8 *)(piVar3 + 8),*(undefined8 *)(piVar3 + 10),
                        *(undefined8 *)(piVar3 + 0xc));
        FUN_82efc924();
        return;
      }
      if (param_6 == 5 && bVar1) {
        local_13c = 0;
        local_134 = param_4;
        FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
        func_0x82c240d8(piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                        *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),
                        *(undefined8 *)(piVar3 + 8),*(undefined8 *)(piVar3 + 10),
                        *(undefined8 *)(piVar3 + 0xc));
        FUN_82efc924();
        return;
      }
      if (bVar1) {
        local_13c = 0;
        FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
        func_0x82c24280(uVar16,piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                        *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),
                        *(undefined8 *)(piVar3 + 8),*(undefined8 *)(piVar3 + 10),
                        *(undefined8 *)(piVar3 + 0xc));
        FUN_82efc924();
        return;
      }
      if (param_4 != -1) {
        local_13c = 0;
        local_134 = param_4;
        FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
        func_0x82c23a38(piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                        *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),
                        *(undefined8 *)(piVar3 + 8),*(undefined8 *)(piVar3 + 10),
                        *(undefined8 *)(piVar3 + 0xc));
        FUN_82efc924();
        return;
      }
    }
    local_13c = 0;
    local_134 = param_4;
    FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
    func_0x82c23bd0(piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                    *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),
                    *(undefined8 *)(piVar3 + 8),*(undefined8 *)(piVar3 + 10),
                    *(undefined8 *)(piVar3 + 0xc));
    FUN_82efc924();
    return;
  }
  if (bVar1) {
    iVar8 = piVar5[0x199];
    piVar15[0x1b19] = 1;
    piVar15[0x1b18] = iVar8;
    iVar8 = piVar5[0x199];
    piVar15[0x1b10] = (int)(float)dVar17;
    piVar15[0x1b1b] = iVar8;
    piVar15[0x1b0e] = 1;
    piVar15[0x1b0f] = -1;
    piVar15[0xf72] = 0;
    piVar15[0x1b1d] = piVar5[0x199];
    *(undefined1 *)(piVar15[0x1bb9] + 0x4d0) = 0;
    *(undefined1 *)(piVar15[0x1bb9] + 0x4d1) = 0;
    piVar15[0xe23] = piVar5[0x199];
    piVar15[0x1b24] = 0;
    piVar15[0x1ba0] = 0;
    piVar15[0x1ba1] = 0;
    piVar15[0x1ba2] = 0;
    func_0x82754e60(piVar15[0x2fd],0,*(undefined4 *)(piVar5[0x2fd] + 0x154));
    piVar5[0xe23] = piVar5[0xbb9];
    if (*(int *)(piVar5[0x1bb9] + 0x56c) == 0) {
      uVar12 = (**(code **)(*piVar5 + 0x17c))(piVar5);
    }
    else {
      uVar10 = (**(code **)(*piVar5 + 0x17c))(piVar5);
      uVar12 = (uint)LZCOUNT(uVar10) >> 5;
    }
    uVar11 = (**(code **)(*piVar15 + 0x17c))(piVar15);
    if (uVar11 != uVar12) {
      *(undefined4 *)(piVar15[0x1bb9] + 0x56c) = 1;
    }
    cVar13 = func_0x82904660(piVar5 + 0xb75);
    if ((cVar13 != '\0') && (iVar8 = piVar5[0xbb5], iVar8 != -1)) {
      if ((DAT_83574a08 == 0) || ((iVar8 < 0 || (9 < iVar8)))) {
        iVar8 = 0;
      }
      else {
        iVar8 = *(int *)((iVar8 + 0x5f) * 4 + DAT_83574a08);
      }
      if (iVar8 != 0) {
        piVar15[0x14] = *(int *)(iVar8 + 0x50);
        piVar15[0x15] = *(int *)(iVar8 + 0x54);
        piVar15[0x16] = *(int *)(iVar8 + 0x58);
      }
      if ((iVar7 < 3) || (piVar9 == (int *)0x0)) {
        piVar5[0xbb5] = -1;
      }
    }
    local_f0 = (float)dVar18;
    local_100 = 0xffffffff;
    local_e4 = (float)dVar18;
    local_fc = 2;
    local_f8 = 0;
    local_f4 = 0xffffffff;
    local_ec = 0;
    local_e8 = 0;
    local_e0 = 8;
    local_dc = 1;
    local_d8 = 0;
    local_d4 = 0xffffffff;
    local_d0 = 0;
    local_cc = 0;
    local_c8 = 0;
    local_c4 = 0xffffffff;
    local_c0 = 0xffffffff;
    local_bc = 0xffffffff;
    local_b8 = 0;
    local_b4 = 0;
    func_0x82b961a8(piVar15,&local_100,0);
    if (piVar5[0xb9f] != 0) {
      FUN_82efcac0(piVar15 + 0xba0,piVar15 + 0xb75,0x50);
      piVar15[0xb76] = 0;
      piVar15[0xb78] = -1;
      piVar15[0xb9d] = 0;
      piVar15[0xb9e] = 0;
    }
  }
  if (bVar4) {
    piVar9[0x1b19] = 2;
    local_f0 = (float)dVar18;
    local_e4 = (float)dVar18;
    local_100 = 0xffffffff;
    local_fc = 2;
    local_f8 = 0;
    local_f4 = 0xffffffff;
    local_ec = 0;
    local_e8 = 0;
    local_e0 = 8;
    local_dc = 1;
    local_d8 = 0;
    local_d4 = 0xffffffff;
    local_d0 = 0;
    local_cc = 0;
    local_c8 = 0;
    local_c4 = 0xffffffff;
    local_c0 = 0xffffffff;
    local_bc = 0xffffffff;
    local_b8 = 0;
    local_b4 = 0;
    piVar9[0xbb9] = piVar5[0xbb9];
    piVar9[0x1b18] = piVar5[0x199];
    iVar7 = piVar5[0x199];
    piVar9[0x1b0e] = 1;
    piVar9[0x1b1b] = iVar7;
    iVar7 = piVar5[0xbb9];
    piVar9[0x1b10] = (int)(float)dVar17;
    piVar9[0x1b0f] = iVar7;
    piVar9[0xf72] = (int)piVar15;
    piVar9[0x1b1d] = piVar5[0xbb9];
    func_0x82b961a8(piVar9,&local_100,0);
    *(undefined1 *)(piVar9[0x1bb9] + 0x4d0) = 0;
    *(undefined1 *)(piVar9[0x1bb9] + 0x4d1) = 0;
    piVar9[0xe23] = piVar5[0xbb9];
    piVar9[0x1b24] = 0;
    piVar9[0x1ba1] = 0;
    piVar9[0x1ba2] = 0;
    piVar9[0x1ba0] = 0;
    func_0x82754e60(piVar9[0x2fd],0,*(undefined4 *)(piVar5[0x2fd] + 0x154));
    if (*(int *)(piVar5[0x1bb9] + 0x56c) == 0) {
      uVar12 = (**(code **)(*piVar5 + 0x17c))(piVar5);
    }
    else {
      uVar10 = (**(code **)(*piVar5 + 0x17c))(piVar5);
      uVar12 = (uint)LZCOUNT(uVar10) >> 5;
    }
    uVar11 = (**(code **)(*piVar9 + 0x17c))(piVar9);
    if (uVar11 != uVar12) {
      *(undefined4 *)(piVar9[0x1bb9] + 0x56c) = 1;
    }
    cVar13 = func_0x82904660(piVar5 + 0xb75);
    if ((cVar13 != '\0') && (iVar7 = piVar5[0xbb5], iVar7 != -1)) {
      if ((DAT_83574a08 == 0) || ((iVar7 < 0 || (9 < iVar7)))) {
        iVar7 = 0;
      }
      else {
        iVar7 = *(int *)((iVar7 + 0x5f) * 4 + DAT_83574a08);
      }
      if (iVar7 != 0) {
        piVar9[0x14] = *(int *)(iVar7 + 0x50);
        piVar9[0x15] = *(int *)(iVar7 + 0x54);
        piVar9[0x16] = *(int *)(iVar7 + 0x58);
      }
      piVar5[0xbb5] = -1;
    }
    local_f0 = (float)dVar18;
    local_100 = 0xffffffff;
    local_e4 = (float)dVar18;
    local_fc = 2;
    local_f8 = 0;
    local_f4 = 0xffffffff;
    local_ec = 0;
    local_e8 = 0;
    local_e0 = 8;
    local_dc = 1;
    local_d8 = 0;
    local_d4 = 0xffffffff;
    local_d0 = 0;
    local_cc = 0;
    local_c8 = 0;
    local_c4 = 0xffffffff;
    local_c0 = 0xffffffff;
    local_bc = 0xffffffff;
    local_b8 = 0;
    local_b4 = 0;
    func_0x82b961a8(piVar9,&local_100,0);
    if (piVar5[0xb9f] != 0) {
      FUN_82efcac0(piVar9 + 0xba0,piVar9 + 0xb75,0x50);
      piVar9[0xb76] = 0;
      piVar9[0xb78] = -1;
      piVar9[0xb9d] = 0;
      piVar9[0xb9e] = 0;
    }
  }
  func_0x82754e60(piVar5[0x2fd],0,*(undefined4 *)(piVar5[0x2fd] + 0x154));
  if ((param_6 - 1U & 0xffffffff) < 6) {
    bVar2 = (int)(param_6 - 1U) != 0;
    if (param_6 == 2 && bVar2) {
LAB_82ba9050:
      local_13c = piVar5[0x1b19];
      local_134 = param_4;
      FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
      func_0x82c23bd0(piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                      *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),
                      *(undefined8 *)(piVar3 + 8),*(undefined8 *)(piVar3 + 10),
                      *(undefined8 *)(piVar3 + 0xc));
    }
    else if (param_6 == 3 && bVar2) {
      local_13c = piVar5[0x1b19];
      local_134 = param_4;
      FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
      func_0x82c23d78(piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                      *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),
                      *(undefined8 *)(piVar3 + 8),*(undefined8 *)(piVar3 + 10),
                      *(undefined8 *)(piVar3 + 0xc));
    }
    else if (param_6 == 4 && bVar2) {
      local_13c = piVar5[0x1b19];
      local_134 = param_4;
      FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
      func_0x82c23f28(piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                      *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),
                      *(undefined8 *)(piVar3 + 8),*(undefined8 *)(piVar3 + 10),
                      *(undefined8 *)(piVar3 + 0xc));
    }
    else if (param_6 == 5 && bVar2) {
      local_13c = piVar5[0x1b19];
      local_134 = param_4;
      FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
      func_0x82c240d8(piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                      *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),
                      *(undefined8 *)(piVar3 + 8),*(undefined8 *)(piVar3 + 10),
                      *(undefined8 *)(piVar3 + 0xc));
    }
    else if (bVar2) {
      local_13c = piVar5[0x1b19];
      FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
      func_0x82c24280(uVar16,piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                      *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),
                      *(undefined8 *)(piVar3 + 8),*(undefined8 *)(piVar3 + 10),
                      *(undefined8 *)(piVar3 + 0xc));
    }
    else {
      if (param_4 == -1) goto LAB_82ba9050;
      local_13c = piVar5[0x1b19];
      local_134 = param_4;
      FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
      func_0x82c23a38(piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                      *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),
                      *(undefined8 *)(piVar3 + 8),*(undefined8 *)(piVar3 + 10),
                      *(undefined8 *)(piVar3 + 0xc));
    }
  }
  else {
    local_13c = piVar5[0x1b19];
    FUN_82efcac0(auStack_158,param_2 + 0x38,0x18);
    FUN_82c238a8(uVar16,piVar5[0x1bb9],*(undefined8 *)piVar3,*(undefined8 *)(piVar3 + 2),
                 *(undefined8 *)(piVar3 + 4),*(undefined8 *)(piVar3 + 6),*(undefined8 *)(piVar3 + 8)
                 ,*(undefined8 *)(piVar3 + 10),*(undefined8 *)(piVar3 + 0xc));
  }
  if ((bVar1) || (bVar4)) {
    func_0x82ba15d0(piVar5,param_2);
  }
LAB_82ba9218:
  FUN_82efc924();
  return;
}

