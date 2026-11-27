// rea decompile_all
// name: FUN_82c7a2c8
// address: 0x82c7a2c8
// body: available
// range: 0x82c7a2c8-0x82c7ab63 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af3a26b0031e67cbfffdd72a0498c6ef40c9fe47257d062346913ec4935d6fab
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c7ab60 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_executor_probe/seeds.tsv (sha256 b6a16685feb7c429ddca7a8535072c46a9d63aef5a0af432f7e3b3f81987e43d: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c7a2c8(undefined8 param_1,ulonglong param_2,int param_3,undefined8 param_4,int param_5,
                 undefined8 param_6,undefined8 param_7)

{
  uint uVar1;
  bool bVar2;
  undefined4 uVar3;
  longlong lVar4;
  int *piVar7;
  int iVar8;
  undefined8 uVar5;
  int iVar9;
  longlong lVar6;
  int iVar10;
  int iVar11;
  ulonglong uVar12;
  float *pfVar13;
  int iVar14;
  undefined8 uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  int iVar18;
  double dVar19;
  undefined8 uVar20;
  double dVar21;
  undefined8 uVar22;
  undefined8 uVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  double dVar29;
  int local_230;
  int local_22c;
  float local_220;
  int local_21c;
  undefined4 local_218;
  int local_214;
  undefined4 local_210;
  undefined4 local_20c;
  float local_200;
  int local_1fc;
  undefined4 local_1f8;
  int local_1f4;
  undefined4 local_1f0;
  undefined4 local_1ec;
  uint local_1e0 [17];
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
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
  longlong local_150;
  longlong local_148;
  ulonglong local_140;
  longlong local_138;
  longlong local_130;
  float local_120 [4];
  float local_110;
  float local_100 [64];
  
  FUN_82efc8d0();
  lVar4 = FUN_82efd1a4();
  local_22c = 0;
  local_230 = 0;
  iVar8 = 0;
  if ((param_2 & 0xffffffff) == 0) goto LAB_82c7ab54;
  piVar7 = (int *)lVar4;
  local_1e0[2] = 3;
  local_1e0[3] = 3;
  local_1e0[4] = 4;
  local_1e0[0] = 0xffffffff;
  local_1e0[1] = 0xffffffff;
  local_1e0[5] = 4;
  local_1e0[6] = 5;
  local_1e0[7] = 5;
  local_1e0[8] = 6;
  local_1e0[9] = 6;
  local_1e0[10] = 3;
  local_1e0[0xb] = 4;
  local_1e0[0xc] = 5;
  local_1e0[0xd] = 6;
  local_1e0[0xe] = 2;
  local_1e0[0xf] = 2;
  iVar8 = (**(code **)(*piVar7 + 0xbc))(lVar4);
  if ((iVar8 < 0) || (9 < iVar8)) {
    iVar8 = 0;
  }
  else {
    iVar8 = *(int *)((iVar8 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar14 = (int)param_2;
  uVar1 = *(uint *)(iVar14 + 0x18) >> 5 & 7;
  uVar5 = func_0x822e9cb8(iVar8 + 0xdb4,*(uint *)(iVar14 + 0x1c) >> 0x1b);
  dVar19 = (double)func_0x82c74760(lVar4,param_2,param_6,lVar4 + 0x2fc4);
  uVar17 = (ulonglong)*(byte *)(iVar8 + 0xdb2);
  iVar9 = func_0x82ba5f48(iVar8,lVar4 + 0x2f04);
  if (iVar9 < 1) {
    if (iVar9 < 0) {
      lVar6 = func_0x82ee6830();
      goto LAB_82c7a404;
    }
  }
  else {
    lVar6 = func_0x82ee67e0();
LAB_82c7a404:
    uVar17 = lVar6 + uVar17;
  }
  uVar15 = 0;
  iVar9 = func_0x82ba4bd8(lVar4);
  dVar27 = 0.0;
  if (iVar9 != 0) {
    if (*(int *)(iVar9 + 0x334) == 2) {
      local_1e0[0x10] = *(undefined4 *)(iVar9 + 0x330);
    }
    else {
      local_1e0[0x10] = 0xffffffff;
    }
    local_190 = 0;
    local_184 = 0;
    local_19c = 2;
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
    uVar15 = func_0x82b9c870(lVar4,local_1e0 + 0x10);
  }
  iVar9 = func_0x82ba5410(lVar4);
  uVar20 = func_0x82edead0(((uVar17 & 0xffffffff) >> 0x1f) - 1 & uVar17);
  dVar29 = 1.0;
  dVar21 = dVar29;
  if (uVar1 != 0) {
    dVar21 = (double)func_0x82edeb68(*(undefined4 *)
                                      ((int)(((ulonglong)local_1e0[uVar1 * 2] + 0x3d0 & 0xffffffff)
                                            << 2) + iVar8),
                                     *(undefined4 *)
                                      ((int)(((ulonglong)local_1e0[uVar1 * 2] + 0x3c9 & 0xffffffff)
                                            << 2) + iVar8),
                                     *(undefined4 *)
                                      ((int)(((ulonglong)local_1e0[uVar1 * 2 + 1] + 0x3d0 &
                                             0xffffffff) << 2) + iVar8),
                                     *(undefined4 *)
                                      ((int)(((ulonglong)local_1e0[uVar1 * 2 + 1] + 0x3c9 &
                                             0xffffffff) << 2) + iVar8));
  }
  uVar22 = func_0x82ede860(*(uint *)(iVar8 + 0xdc8) >> 10 & 0xfff);
  uVar23 = func_0x82edec50((double)*(float *)(iVar8 + 0xf1c),(double)*(float *)(iVar8 + 0xf10));
  uVar15 = func_0x82edecd8((double)(float)piVar7[0x1d12],param_7,uVar15,iVar9 != 0);
  uVar5 = func_0x82ee8358(*(uint *)(iVar14 + 0x1c) >> 0x1b,uVar5);
  piVar7[0xbf6] = (int)(float)dVar19;
  dVar19 = (double)func_0x82edb748(dVar19,uVar20,dVar21,uVar22,uVar23,uVar15,uVar5);
  dVar19 = (double)(float)((double)(float)piVar7[0x1d13] * dVar19);
  uVar5 = func_0x82d88690(lVar4,param_4);
  iVar9 = 0;
  if (param_3 == 0) {
    if (param_5 != -1) {
LAB_82c7a638:
      iVar9 = 2;
    }
  }
  else {
    iVar9 = func_0x82b97330(lVar4,param_2);
    if ((iVar9 == 0) || ((*(short *)(iVar9 + 2) != 8 && (*(short *)(iVar9 + 2) != 9)))) {
      if ((DAT_8333aa94 != 0) && ((piVar7[0xb25] != 0 || (piVar7[0xb26] != 0)))) goto LAB_82c7a638;
      iVar9 = 1;
    }
    else {
      iVar9 = 1;
    }
  }
  pfVar13 = local_120;
  local_120[0] = (float)dVar27;
  lVar6 = 6;
  do {
    pfVar13 = pfVar13 + 1;
    *pfVar13 = 0.0;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  func_0x82edb780(param_2,param_4,uVar5,iVar9,local_120);
  dVar21 = (double)func_0x82f9ca20(lVar4,param_6,param_2);
  bVar2 = false;
  iVar10 = func_0x822c2840(lVar4);
  if ((iVar10 != 0) && (*(short *)(iVar10 + 2) == 0xe)) {
    bVar2 = true;
  }
  uVar17 = 0;
  dVar28 = 0.009999999776482582;
  do {
    iVar10 = (int)((uVar17 & 0x3fffffff) << 2);
    if (dVar27 < (double)*(float *)((int)local_120 + iVar10)) {
      uVar1 = *(uint *)(iVar14 + 0x1c) >> 0x16 & 0x1f;
      uVar15 = func_0x822e9cb8(lVar4 + 0xdb4,uVar1);
      uVar20 = func_0x82ee83a0(lVar4,uVar1,iVar9,uVar15);
      iVar18 = (int)uVar17;
      if (iVar18 == 0) {
        uVar22 = func_0x82edef30();
      }
      else {
        uVar22 = func_0x82edeff0(lVar4 + 0xdb0,lVar4);
      }
      dVar24 = dVar29;
      iVar11 = func_0x82b33dc0(lVar4);
      if (iVar11 != 0) {
        dVar24 = (double)func_0x82ee2198((double)(float)((double)(float)piVar7[0xb29] +
                                                        (double)(float)piVar7[0xb28]),
                                         (double)(float)piVar7[0xb28],piVar7[0xb42],uVar17);
      }
      dVar25 = dVar29;
      if (((iVar18 == 3) || (iVar18 == 4)) && (!bVar2)) {
        dVar25 = (double)func_0x82ee61e8(iVar9,uVar15);
      }
      dVar26 = (double)func_0x82edb768(dVar19,uVar22,dVar25,dVar24,uVar20);
      uVar1 = (uint)((float)(dVar26 * dVar21) * *(float *)((int)local_120 + iVar10));
      uVar16 = (ulonglong)uVar1;
      if ((int)uVar1 < 1) {
        uVar16 = 1;
      }
      iVar11 = (int)uVar16;
      local_230 = iVar11 + local_230;
      if (((dVar27 < (double)local_120[3]) && (dVar27 < (double)local_110)) && (iVar18 == 4)) {
        local_230 = local_230 - iVar11;
      }
      piVar7[0xbd9] = iVar11;
      local_130 = (longlong)iVar11;
      *(int *)((int)((uVar17 + 0xbe8 & 0xffffffff) << 2) + (int)piVar7) = iVar11;
      dVar26 = (double)local_130;
      iVar11 = (int)((uVar17 + 0x2db & 0xffffffff) << 2);
      *(float *)(iVar11 + piVar7[0x1bb9]) =
           (float)(dVar26 + (double)*(float *)(iVar11 + piVar7[0x1bb9]));
      if (iVar9 == 0) {
        lVar6 = uVar17 * 0x104 + lVar4;
        func_0x82c733b0(lVar6 + 0xff0,uVar16);
        lVar6 = lVar6 + 0x2544;
        local_140 = (ulonglong)(*(uint *)(piVar7[0xbd5] + 0x78) >> 0x14) & 0xff;
        uVar12 = (ulonglong)(uint)(int)((double)(float)((double)local_140 * dVar28) * dVar26);
      }
      else {
        pfVar13 = local_100;
        local_100[0] = (float)dVar27;
        lVar6 = 6;
        do {
          pfVar13 = pfVar13 + 1;
          *pfVar13 = 0.0;
          lVar6 = lVar6 + -1;
        } while (lVar6 != 0);
        func_0x82edb780(param_2,uVar17,uVar5,0,local_100,uVar17 + 0x2db,0,6);
        dVar24 = (double)func_0x82edb768(dVar19,uVar22,dVar25,dVar24,dVar29);
        lVar6 = uVar17 * 0x104 + lVar4 + 0x170c;
        uVar12 = uVar16 - (uint)(int)((double)(float)(dVar24 * (double)*(float *)((int)local_100 +
                                                                                 iVar10)) * dVar21);
      }
      func_0x82c733b0(lVar6,uVar12);
      iVar10 = func_0x82ee8580(uVar16,uVar17);
      local_148 = (longlong)iVar10;
      uVar1 = (uint)((float)local_148 * *(float *)(iVar8 + 0x38f4));
      uVar12 = (ulonglong)uVar1;
      if ((int)uVar1 < 1) {
        uVar12 = 1;
      }
      func_0x82c76338(lVar4,uVar17,-uVar12,0);
      iVar10 = (int)uVar12;
      local_22c = local_22c - iVar10;
      if (DAT_83574a08 != 0) {
        if (*(int *)(DAT_83574a08 + 0x350) == piVar7[0x199]) {
          local_150 = (longlong)iVar10;
          local_200 = (float)local_150;
          local_1ec = 0;
          local_1fc = iVar18;
          local_1f8 = (int)param_7;
          local_1f4 = param_3;
          local_1f0 = (int)param_6;
          func_0x82b43d68(DAT_83574a08 + 0x350,&local_200);
        }
        if (*(int *)(DAT_83574a08 + 0x1d68) == piVar7[0x199]) {
          local_138 = (longlong)iVar10;
          local_220 = (float)local_138;
          local_20c = 0;
          local_21c = iVar18;
          local_218 = (int)param_7;
          local_214 = param_3;
          local_210 = (int)param_6;
          func_0x82b43d68(DAT_83574a08 + 0x1d68,&local_220);
        }
      }
      func_0x82ee4da0(uVar16);
      uVar15 = func_0x82d77160(lVar4);
      if (iVar9 == 0) {
        dVar24 = (double)func_0x82ee8800((double)(float)piVar7[0x3c7],uVar15,param_2,uVar17);
        func_0x82c79b98(-dVar24,lVar4);
      }
    }
    uVar17 = uVar17 + 1;
  } while ((int)uVar17 < 7);
  dVar19 = (double)func_0x82ee0d20(param_2,iVar9);
  dVar19 = (double)(float)(dVar19 * (double)*(float *)(iVar8 + 0x38f8));
  if (piVar7[0x3f2] == 0) {
    if ((piVar7[0x3f4] != 0) || (piVar7[0x3f5] != 0)) {
      dVar29 = (double)func_0x82ee6bc0();
    }
  }
  else {
    dVar29 = (double)func_0x82ee6880();
  }
  func_0x82c79db8(-(double)(float)(dVar29 * dVar19),0xbff0000000000000,lVar4);
  dVar27 = (double)func_0x82ee3400();
  dVar19 = (double)(float)(dVar27 * dVar19);
  iVar8 = (**(code **)(*piVar7 + 0x138))(lVar4,0,0);
  if ((iVar8 == 0) && (piVar7[0x3bb] != 0)) {
    func_0x82c6f588(dVar19);
  }
  iVar8 = (**(code **)(*piVar7 + 0xbc))(lVar4);
  uVar3 = DAT_8344ac80;
  if ((iVar8 < 0) || (9 < iVar8)) {
    iVar14 = 0;
  }
  else {
    iVar14 = *(int *)((iVar8 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar8 = local_230;
  if (iVar9 == 0) {
    uVar5 = func_0x82b6e5d0(DAT_8344ac80,*(undefined4 *)(iVar14 + 0x664));
    func_0x82b6ef48(uVar3,uVar5,local_22c);
  }
LAB_82c7ab54:
  FUN_82efd1f0(iVar8);
  FUN_82efc920();
  return;
}

