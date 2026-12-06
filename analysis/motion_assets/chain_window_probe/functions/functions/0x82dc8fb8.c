// rea decompile_all
// name: FUN_82dc8fb8
// address: 0x82dc8fb8
// body: available
// range: 0x82dc8fb8-0x82dc967f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82dc967c to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82dc8fb8(undefined8 param_1,longlong param_2,undefined8 param_3)

{
  short sVar1;
  bool bVar2;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  undefined8 uVar3;
  ulonglong uVar4;
  int iVar9;
  undefined4 uVar10;
  char cVar13;
  longlong lVar5;
  int iVar11;
  int iVar12;
  int *piVar14;
  int *piVar15;
  uint uVar16;
  undefined4 *puVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  int local_1c0 [2];
  undefined8 local_1b8;
  undefined4 local_1b0;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  float local_190;
  undefined4 local_18c;
  undefined4 local_188;
  float local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  float local_140;
  undefined4 local_13c;
  undefined4 local_138;
  float local_134;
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
  undefined1 auStack_100 [80];
  undefined4 local_b0;
  int local_ac;
  undefined4 local_a8 [42];
  
  puVar6 = (undefined4 *)FUN_82efc8e8();
  puVar6[2] = 0;
  *puVar6 = 0xffffffff;
  dVar19 = 0.0;
  puVar6[4] = 0;
  puVar6[3] = 0xffffffff;
  puVar6[7] = 0;
  puVar6[1] = 2;
  puVar6[5] = 0;
  puVar6[6] = 0;
  puVar6[8] = 8;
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
  piVar15 = (int *)param_3;
  iVar7 = (**(code **)(*piVar15 + 0xbc))(param_3);
  if ((iVar7 < 0) || (9 < iVar7)) {
    iVar7 = 0;
  }
  else {
    iVar7 = *(int *)((iVar7 + 0x5f) * 4 + DAT_83574a08);
  }
  if (piVar15[0x1b0e] == 0) {
    func_0x82d82848(param_3);
    func_0x82d82848(iVar7);
  }
  iVar8 = func_0x82dc8e38(param_2);
  if (iVar8 == 0) goto LAB_82dc966c;
  iVar8 = piVar15[0x1cc9];
  bVar2 = true;
  piVar14 = (int *)param_2;
  if (iVar8 == 0) {
    iVar8 = func_0x82dc0e28(param_2,param_3,0);
    if (iVar8 == 0) {
      uVar3 = func_0x82d861c8(*(undefined4 *)(piVar14[1] + 0x552c),0xb);
      func_0x82b7fe00(auStack_100,puVar6,uVar3);
    }
    else {
      bVar2 = false;
      uVar3 = (**(code **)(*piVar14 + 0x184))(auStack_100,param_2,param_3);
      FUN_82efcac0(puVar6,uVar3,0x50);
    }
  }
  else if ((iVar8 == 1) || (iVar8 == 3)) {
    iVar8 = func_0x822c2840(param_3);
    if ((iVar8 == 0) ||
       ((((sVar1 = *(short *)(iVar8 + 2), sVar1 != 0x10 && (sVar1 != 0x11)) && (sVar1 != 7)) &&
        (sVar1 != 9)))) {
      iVar8 = func_0x82b9a478(param_3,0);
      if (iVar8 == 0) {
        iVar8 = piVar15[0x1cbc];
      }
      else {
        iVar8 = *(int *)(iVar7 + 0x72f0);
      }
      iVar12 = func_0x82b9a478(param_3,0);
      if (iVar12 == 0) {
        iVar12 = *(int *)(iVar7 + 0x72f0);
      }
      else {
        iVar12 = piVar15[0x1cbc];
      }
      iVar11 = func_0x82b9a478(param_3,0);
      if (iVar11 == 0) {
        iVar11 = piVar15[0x1cbd];
      }
      else {
        iVar11 = *(int *)(iVar7 + 0x72f4);
      }
      iVar9 = func_0x82b9a478(param_3,0);
      if (iVar9 == 0) {
        iVar9 = *(int *)(iVar7 + 0x72f4);
      }
      else {
        iVar9 = piVar15[0x1cbd];
      }
      if ((((iVar11 == 0) && (iVar8 == 0)) || ((iVar9 == 0 && (iVar12 == 0)))) ||
         (((iVar11 != 0 || (iVar8 != 2)) && ((iVar9 != 0 || (iVar12 != 2)))))) {
LAB_82dc9318:
        uVar3 = 0xc;
      }
      else {
        uVar3 = 0xd;
      }
LAB_82dc931c:
      uVar10 = *(undefined4 *)(piVar14[1] + 0x552c);
    }
    else {
      iVar8 = func_0x82dbfcf0(param_2,param_3);
      if (iVar8 != 0) {
        iVar8 = func_0x82b9a478(param_3);
        if (iVar8 == 0) {
          iVar8 = piVar15[0x1cbc];
        }
        else {
          iVar8 = *(int *)(iVar7 + 0x72f0);
        }
        iVar12 = func_0x82b9a478(param_3,0);
        if (iVar12 == 0) {
          iVar12 = *(int *)(iVar7 + 0x72f0);
        }
        else {
          iVar12 = piVar15[0x1cbc];
        }
        iVar11 = (**(code **)(*piVar14 + 0x1ec))(param_2);
        if (((iVar11 != 0) && (iVar8 == 1)) ||
           (((iVar11 = (**(code **)(*piVar14 + 0x1ec))(param_2), iVar11 == 0 || (iVar8 == -1)) &&
            (iVar12 == 3)))) goto LAB_82dc9318;
        uVar3 = 0xd;
        goto LAB_82dc931c;
      }
      uVar4 = func_0x82ecf7e8(0xd,0);
      uVar10 = *(undefined4 *)(piVar14[1] + 0x552c);
      if ((uVar4 & 1) == 0) {
        uVar3 = 0xd;
      }
      else {
        uVar3 = 0xc;
      }
    }
    uVar3 = func_0x82d861c8(uVar10,uVar3);
    func_0x82b7fe00(auStack_100,puVar6,uVar3);
    func_0x82b98eb0(param_3,700,0,0,0);
  }
  cVar13 = func_0x82904660(puVar6);
  if (cVar13 == '\0') {
    uVar3 = (**(code **)(*piVar14 + 0x184))(auStack_100,param_2,param_3);
    FUN_82efcac0(puVar6,uVar3,0x50);
    piVar15[0x1077] = (uint)LZCOUNT(piVar15[0x3dc] + -1) >> 5;
  }
  else if (bVar2) {
    lVar5 = (**(code **)(*piVar15 + 0x180))(param_3);
    local_1c0[0] = 0;
    iVar8 = piVar15[0x3dc];
    func_0x82b9cb50(&local_1b8,param_3,puVar6,local_1c0,0);
    if ((uint)LZCOUNT(iVar8 + -1) >> 5 == 0) {
      uVar16 = (uint)(lVar5 != 0);
    }
    else {
      uVar16 = (uint)LZCOUNT((int)lVar5) >> 5;
    }
    puVar6[6] = (int)lVar5;
    puVar6[2] = (local_1c0[0] / 10) * 10 + uVar16;
  }
  iVar8 = func_0x82ba4bd8(piVar14[1]);
  if ((iVar8 != 0) && (1 < *(int *)(iVar8 + 0xb64))) {
    local_1b0 = *(undefined4 *)(iVar8 + 0x2c);
    iVar12 = *(int *)(iVar8 + 0x24);
    local_1b8 = CONCAT44(local_1b8._0_4_,*(undefined4 *)(iVar8 + 0x28));
    if (iVar12 != 0) {
      iVar11 = 0;
      do {
        iVar11 = func_0x8223a410(iVar12,iVar11,0xec);
        if (iVar11 == 0) break;
      } while (*(int *)(iVar11 + 4) != 2);
      iVar12 = func_0x8223a410(iVar12,0,0xf4);
      dVar20 = (double)*(float *)(iVar8 + 0x30);
      dVar18 = (double)func_0x822427c0(iVar8);
      if (iVar11 != 0) {
        local_1b8 = (longlong)(int)(uint)*(ushort *)(iVar11 + 2);
        dVar20 = (double)local_1b8;
      }
      if (iVar12 != 0) {
        local_1b8 = (longlong)(int)(uint)*(ushort *)(iVar12 + 2);
        dVar18 = (double)local_1b8;
      }
      *(float *)(iVar8 + 0xbb0) = (float)(dVar18 - dVar20);
    }
  }
  local_140 = (float)dVar19;
  local_150 = 0;
  local_134 = (float)dVar19;
  local_14c = 0;
  local_148 = 0;
  local_144 = 0xffffffff;
  local_13c = 0;
  local_138 = 0;
  local_130 = 8;
  local_12c = 1;
  local_128 = 0;
  local_124 = 0xffffffff;
  local_120 = 0;
  local_11c = 0;
  local_118 = 0;
  local_114 = 0xffffffff;
  local_110 = 0xffffffff;
  local_10c = 0xffffffff;
  local_108 = 0;
  local_104 = 0;
  func_0x82c64728(param_3,1,&local_150);
  local_190 = (float)dVar19;
  local_184 = (float)dVar19;
  local_1a0 = 0;
  local_19c = 0;
  local_198 = 0;
  local_194 = 0xffffffff;
  local_18c = 0;
  local_188 = 0;
  local_180 = 8;
  local_17c = 1;
  local_178 = 0;
  local_174 = 0xffffffff;
  local_170 = 0;
  local_16c = 0;
  local_168 = 0;
  local_164 = 0xffffffff;
  local_160 = 0xffffffff;
  local_15c = 0xffffffff;
  local_158 = 0;
  local_154 = 0;
  func_0x82c64728(iVar7,1,&local_1a0);
  func_0x82d82848(param_3);
  func_0x82d82848(iVar7);
  func_0x82c00b38(piVar15[0x1bb3],1);
  func_0x82c00b38(*(undefined4 *)(iVar7 + 0x6ecc),1);
  func_0x82dc0030(param_3,0);
  iVar7 = DAT_835329a0;
  if ((piVar15[0x1cc9] != 0) && (DAT_835329a0 != 0)) {
    puVar17 = local_a8;
    local_a8[0] = 0;
    lVar5 = 8;
    do {
      puVar17 = puVar17 + 1;
      *puVar17 = 0;
      lVar5 = lVar5 + -1;
    } while (lVar5 != 0);
    local_ac = piVar15[0x199];
    local_b0 = 0x2c;
    func_0x82d53c70(iVar7,&local_b0);
  }
  piVar15[0x1cc9] = 5;
  FUN_82efcac0(&local_1a0,puVar6,0x50);
  FUN_82efcac0(param_2 + 0x1f0,&local_1a0,0x50);
LAB_82dc966c:
  FUN_82efc938(puVar6);
  return;
}

