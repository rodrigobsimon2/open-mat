// rea decompile_all
// name: FUN_82dc3888
// address: 0x82dc3888
// body: available
// range: 0x82dc3888-0x82dc3d5b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ebd6aa937fdd359da0966df0e2d0501091cae76db3549f63e4702db59174561
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82dc3cf8 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc3d58 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_partner_action_probe/seeds.tsv (sha256 6468b79e381d3e8d1365d1d5d5818579435c92401bec75ced0799f671d36bae5: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82dc3888(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  short sVar1;
  int *piVar2;
  undefined4 *puVar4;
  char cVar7;
  ulonglong uVar3;
  short sVar6;
  int iVar5;
  undefined8 uVar8;
  undefined8 uVar9;
  double dVar10;
  undefined8 in_stack_00000058;
  undefined1 auStack_190 [36];
  undefined4 *local_16c;
  undefined4 *local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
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
  undefined1 auStack_c0 [192];
  
  puVar4 = (undefined4 *)FUN_82efc8e8();
  dVar10 = 0.0;
  local_100 = 0;
  local_f4 = 0;
  local_150 = 0;
  local_144 = 0;
  local_164 = &local_160;
  local_110 = 0;
  local_16c = &local_110;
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
  local_160 = 0;
  local_15c = 0;
  local_158 = 0;
  local_154 = 0xffffffff;
  local_14c = 0;
  local_148 = 0;
  local_140 = 8;
  local_13c = 1;
  local_138 = 0;
  local_134 = 0xffffffff;
  local_130 = 0;
  local_12c = 0;
  local_128 = 0;
  local_124 = 0xffffffff;
  local_120 = 0xffffffff;
  local_11c = 0xffffffff;
  local_118 = 0;
  local_114 = 0;
  FUN_82efcac0(auStack_190,&stack0x00000060,0x20);
  FUN_82dc3758(param_2,param_3,param_4,param_5,param_6,param_7,param_8,in_stack_00000058);
  cVar7 = func_0x82904660(&local_160);
  if (cVar7 == '\0') goto LAB_82dc3cc8;
  iVar5 = *(int *)((int)param_3 + 0x2ee4);
  if ((iVar5 < 0) || (9 < iVar5)) goto LAB_82dc3cc8;
  piVar2 = *(int **)((iVar5 + 0x5f) * 4 + DAT_83574a08);
  if (piVar2 == (int *)0x0) goto LAB_82dc3cc8;
  uVar3 = FUN_82dbc6a8(piVar2[0x154a]);
  sVar6 = func_0x82c5d490(piVar2);
  iVar5 = func_0x822c2840(piVar2);
  if ((iVar5 == 0) ||
     ((((sVar1 = *(short *)(iVar5 + 2), sVar1 != 0x10 && (sVar1 != 0x11)) && (sVar1 != 7)) &&
      (sVar1 != 9)))) {
    if ((sVar6 < 0x82) && ((0x7f < sVar6 || ((0x6b < sVar6 && (sVar6 < 0x6e)))))) {
      iVar5 = (**(code **)(*piVar2 + 0x180))(piVar2);
      if (iVar5 != 0) {
        if ((piVar2[0x3dc] != 1) && (piVar2[0x3de] == 0)) goto LAB_82dc3b44;
        uVar9 = 1;
        goto LAB_82dc3c68;
      }
      if ((piVar2[0x3dc] == 1) && (piVar2[0x3de] == 0)) goto LAB_82dc3b0c;
      uVar9 = 1;
      uVar8 = 0;
    }
    else {
      iVar5 = (**(code **)(*piVar2 + 0x180))(piVar2);
      if (iVar5 == 0) {
        if ((piVar2[0x3dc] != 1) || (piVar2[0x3de] != 0)) {
LAB_82dc3b44:
          entry(auStack_c0,&local_160,5);
          goto LAB_82dc3c8c;
        }
        uVar9 = 0;
        uVar8 = 0;
      }
      else {
        if ((piVar2[0x3dc] == 1) || (piVar2[0x3de] != 0)) {
LAB_82dc3b0c:
          entry(auStack_c0,&local_160,5);
          local_148 = 1;
          goto LAB_82dc3c8c;
        }
        uVar9 = 0;
LAB_82dc3c68:
        uVar8 = 1;
      }
    }
LAB_82dc3c6c:
    uVar9 = FUN_82d84620(auStack_c0,*(undefined4 *)(*(int *)((int)param_2 + 4) + 0x552c),uVar8,uVar9
                        );
    FUN_82efcac0(&local_160,uVar9,0x50);
  }
  else {
    if ((sVar6 < 0x82) && ((0x7f < sVar6 || ((0x6b < sVar6 && (sVar6 < 0x6e)))))) {
      iVar5 = (**(code **)(*piVar2 + 0x180))(piVar2);
      if (iVar5 != 0) {
        if ((piVar2[0x3dc] != 1) && (piVar2[0x3de] == 0)) goto LAB_82dc3c4c;
        uVar9 = 3;
        goto LAB_82dc3c68;
      }
      if ((piVar2[0x3dc] == 1) && (piVar2[0x3de] == 0)) goto LAB_82dc3c10;
      uVar9 = 3;
      uVar8 = 0;
      goto LAB_82dc3c6c;
    }
    iVar5 = (**(code **)(*piVar2 + 0x180))(piVar2);
    if (iVar5 == 0) {
      if ((piVar2[0x3dc] == 1) && (piVar2[0x3de] == 0)) {
        uVar9 = 2;
        uVar8 = 0;
        goto LAB_82dc3c6c;
      }
LAB_82dc3c4c:
      entry(auStack_c0,&local_160,400000);
    }
    else {
      if ((piVar2[0x3dc] != 1) && (piVar2[0x3de] == 0)) {
        uVar9 = 2;
        goto LAB_82dc3c68;
      }
LAB_82dc3c10:
      entry(auStack_c0,&local_160,400000);
      local_148 = 1;
    }
  }
LAB_82dc3c8c:
  piVar2[0x1077] = -1;
  *(undefined1 *)(piVar2[0x1bb9] + 0x4d0) = 1;
  *(undefined1 *)(piVar2[0x1bb9] + 0x4d1) = 1;
  FUN_82efcac0(piVar2 + 0x1968,&local_160,0x50);
  if ((uVar3 & 0xffffffff) != 0) {
    FUN_82efcac0(uVar3 + 0x1f0,&local_160,0x50);
  }
LAB_82dc3cc8:
  cVar7 = func_0x82904660(&local_110);
  if (cVar7 != '\0') {
    FUN_82efcac0(puVar4,&local_110,0x50);
    FUN_82efc938(puVar4);
    return;
  }
  puVar4[4] = (float)dVar10;
  puVar4[7] = (float)dVar10;
  *puVar4 = 0xffffffff;
  puVar4[1] = 2;
  puVar4[2] = 0;
  puVar4[3] = 0xffffffff;
  puVar4[5] = 0;
  puVar4[6] = 0;
  puVar4[8] = 8;
  puVar4[9] = 1;
  puVar4[10] = 0;
  puVar4[0xb] = 0xffffffff;
  puVar4[0xc] = 0;
  puVar4[0xd] = 0;
  puVar4[0xe] = 0;
  puVar4[0xf] = 0xffffffff;
  puVar4[0x10] = 0xffffffff;
  puVar4[0x11] = 0xffffffff;
  puVar4[0x12] = 0;
  puVar4[0x13] = 0;
  FUN_82efc938(puVar4);
  return;
}

