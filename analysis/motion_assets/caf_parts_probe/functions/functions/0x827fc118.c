// rea decompile_all
// name: FUN_827fc118
// address: 0x827fc118
// body: available
// range: 0x827fc118-0x827fd137 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2021ddcb1ba7334a4c95735a2102f992ea40bd6731985c4c3614df5c415f1971
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x827fd0f0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x827fd110 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x827fd134 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_parts_probe/seeds.tsv (sha256 bdf4c5a01afd0f0fc05821bc23537849a0aa81536a01066a1cfdb736fe8d7a76: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827fc118(undefined8 param_1,uint *param_2,undefined4 param_3,int param_4,int param_5,
                 int param_6)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined8 in_r0;
  int *piVar9;
  undefined8 uVar5;
  int iVar10;
  int iVar11;
  undefined8 uVar6;
  int iVar12;
  undefined4 uVar13;
  int *piVar14;
  int *piVar15;
  undefined4 *puVar16;
  int *piVar17;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 *puVar18;
  ulonglong uVar19;
  ulonglong uVar20;
  int iVar21;
  longlong lVar22;
  longlong lVar23;
  uint *puVar24;
  longlong lVar25;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
  undefined1 auVar26 [16];
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  undefined1 local_31c [4];
  undefined1 local_318 [4];
  undefined2 *local_314;
  undefined1 local_310;
  undefined1 local_30f;
  undefined1 local_30e;
  ulonglong local_308;
  char *local_300;
  undefined2 *local_2fc;
  undefined2 *local_2f8;
  undefined2 *local_2f4;
  undefined2 *local_2f0;
  undefined2 *local_2ec;
  undefined2 local_2e0;
  undefined1 local_2de;
  uint local_2dc;
  undefined2 local_2d8;
  undefined1 local_2d6;
  undefined4 local_2d4;
  undefined2 local_2d0;
  undefined1 local_2ce;
  undefined4 local_2cc;
  undefined2 local_2c8;
  undefined1 local_2c6;
  undefined4 local_2c4;
  undefined2 local_2c0;
  undefined1 local_2be;
  undefined4 local_2bc;
  undefined2 local_2b8;
  undefined1 local_2b6;
  undefined4 local_2b4;
  undefined2 local_2b0;
  undefined1 local_2ae;
  undefined4 local_2ac;
  undefined2 local_2a8;
  undefined1 local_2a6;
  undefined4 local_2a4;
  undefined2 local_2a0;
  undefined1 local_29e;
  undefined4 local_29c;
  undefined2 local_298;
  undefined1 local_296;
  undefined4 local_294;
  undefined2 local_290;
  undefined1 local_28e;
  undefined4 local_28c;
  undefined2 local_288;
  undefined1 local_286;
  undefined4 local_284;
  undefined2 local_280;
  undefined1 local_27e;
  undefined4 local_27c;
  undefined2 local_278;
  undefined1 local_276;
  undefined4 local_274;
  undefined2 local_270;
  undefined1 local_26e;
  undefined4 local_26c;
  undefined2 local_268;
  undefined1 local_266;
  undefined4 local_264;
  undefined2 local_260;
  undefined1 local_25e;
  undefined4 local_25c;
  undefined2 local_258;
  undefined1 local_256;
  undefined4 local_254;
  undefined2 local_250;
  undefined1 local_24e;
  undefined4 local_24c;
  undefined2 local_248;
  undefined1 local_246;
  undefined4 local_244;
  undefined2 local_240;
  undefined1 local_23e;
  undefined4 local_23c;
  undefined2 local_238;
  undefined1 local_236;
  undefined4 local_234;
  undefined2 local_230;
  undefined1 local_22e;
  undefined4 local_22c;
  undefined2 local_228;
  undefined1 local_226;
  undefined4 local_224;
  undefined2 local_220;
  undefined1 local_21e;
  undefined4 local_21c;
  int local_210 [16];
  undefined *local_1d0 [4];
  undefined2 *local_1c0;
  undefined *local_1b8;
  undefined2 *local_1b0;
  undefined2 *local_1ac;
  undefined *local_1a8;
  undefined2 *local_1a0;
  undefined2 *local_198;
  undefined2 *local_190;
  undefined2 *local_188;
  undefined2 *local_180;
  undefined *local_178;
  undefined *local_170;
  undefined8 uStack_168;
  int local_160 [22];
  undefined8 uStack_108;
  uint local_100 [64];
  
  piVar9 = (int *)FUN_82efc8d0();
  local_2f0 = &DAT_820f37f8;
  local_2ec = &DAT_820f37d0;
  local_2f4 = &DAT_820f37cc;
  local_2dc = 0;
  local_2d4 = 0;
  local_2cc = 0;
  local_2c4 = 0;
  local_2b4 = 0;
  local_2d8 = 0x6661;
  local_2d0 = 0x626f;
  local_2e0 = 0x6861;
  local_2de = 0;
  local_2d6 = 0;
  local_2ce = 0;
  local_2c8 = 0x6e65;
  local_2c6 = 0;
  local_2c0 = 0x7061;
  local_2be = 0;
  local_2b8 = 0x6861;
  local_2b6 = 0;
  local_2b0 = 0x7368;
  local_2ae = 0;
  local_2bc = 1;
  local_2ac = 1;
  local_314 = &DAT_820f37b4;
  local_288 = 0x6c66;
  local_2a8 = 0x6c65;
  local_2a0 = 0x7265;
  local_2a6 = 0;
  local_300 = "upvalue";
  local_2fc = &DAT_820f37ac;
  local_308 = ZEXT48(&DAT_820f37a4);
  local_280 = 0x7266;
  local_2a4 = 0;
  local_278 = 0x6d6f;
  local_298 = 0x6c6b;
  local_29c = 0;
  local_296 = 0;
  local_294 = 1;
  local_29e = 0;
  local_290 = 0x726b;
  local_28c = 1;
  local_28e = 0;
  local_284 = 1;
  local_27c = 1;
  local_27e = 0;
  local_25e = 0;
  local_286 = 0;
  local_270 = 0x676c;
  local_23e = 0;
  local_268 = 0x6361;
  local_266 = 0;
  local_260 = 0x6265;
  local_228 = 0x7368;
  local_248 = 0x7267;
  local_246 = 0;
  local_238 = 0x6267;
  local_236 = 0;
  local_230 = 0x6867;
  local_22e = 0;
  local_226 = 0;
  local_220 = 0x7067;
  local_21e = 0;
  local_250 = 0x7367;
  local_276 = 0;
  local_26e = 0;
  local_258 = 0x6d75;
  local_274 = 0;
  local_24c = 0;
  local_244 = 0;
  local_23c = 0;
  local_22c = 0;
  local_224 = 0;
  local_256 = 0;
  local_26c = 1;
  local_264 = 1;
  local_24e = 0;
  local_25c = 1;
  local_254 = 1;
  local_240 = 0x726e;
  local_234 = 1;
  local_21c = 1;
  uVar13 = *(undefined4 *)(piVar9[0xc] + 0xfc);
  local_2f8 = &DAT_820f37a8;
  uVar5 = func_0x8279c6c8();
  func_0x8279d358(uVar13);
  puVar18 = &uStack_168;
  lVar25 = 0xc;
  uVar2 = param_2[1];
  uVar19 = (ulonglong)uVar2;
  do {
    puVar18 = puVar18 + 1;
    *puVar18 = 0;
    lVar25 = lVar25 + -1;
  } while (lVar25 != 0);
  puVar18 = &uStack_108;
  lVar25 = 0xc;
  do {
    puVar18 = puVar18 + 1;
    *puVar18 = 0;
    lVar25 = lVar25 + -1;
  } while (lVar25 != 0);
  if (param_5 == -1) {
    if (param_4 == 0) {
      if (0 < (int)uVar2) {
        iVar12 = 0;
        iVar21 = 0;
        uVar20 = uVar19;
        do {
          uVar3 = *param_2;
          if (*(char *)(uVar3 + iVar12 + 0x21) != '_') {
            piVar9[0xb] = piVar9[0xb] + 1;
            *(undefined4 *)((int)local_160 + iVar21) = 1;
          }
          puVar24 = &local_2dc;
          lVar25 = 0x19;
          do {
            iVar11 = func_0x82f02cf0(uVar3 + iVar12 + 0x1f,puVar24 + -1);
            if (iVar11 != 0) {
              *(uint *)((int)local_100 + iVar21) = *puVar24 | *(uint *)((int)local_100 + iVar21);
            }
            lVar25 = lVar25 + -1;
            puVar24 = puVar24 + 2;
          } while (lVar25 != 0);
          uVar20 = uVar20 - 1;
          iVar12 = iVar12 + 0x28;
          iVar21 = iVar21 + 4;
        } while (uVar20 != 0);
      }
    }
    else if (0 < (int)uVar2) {
      local_314 = (undefined2 *)0x740065;
      local_310 = 0x73;
      local_30f = 0x67;
      iVar12 = 0;
      local_30e = 0x68;
      iVar21 = 0;
      cVar1 = *(char *)((int)&local_314 + param_4);
      uVar20 = uVar19;
      do {
        uVar3 = *param_2;
        if (*(char *)(uVar3 + iVar12 + 0x22) == cVar1) {
          piVar9[0xb] = piVar9[0xb] + 1;
          *(undefined4 *)((int)local_160 + iVar21) = 1;
        }
        puVar24 = &local_2dc;
        lVar25 = 0x19;
        do {
          iVar11 = func_0x82f02cf0(uVar3 + iVar12 + 0x1f,puVar24 + -1);
          if (iVar11 != 0) {
            *(uint *)((int)local_100 + iVar21) = *puVar24 | *(uint *)((int)local_100 + iVar21);
          }
          lVar25 = lVar25 + -1;
          puVar24 = puVar24 + 2;
        } while (lVar25 != 0);
        uVar20 = uVar20 - 1;
        iVar12 = iVar12 + 0x28;
        iVar21 = iVar21 + 4;
      } while (uVar20 != 0);
    }
  }
  else {
    local_1d0[0] = &DAT_820f38b0;
    local_210[0] = 1;
    local_1d0[2] = &DAT_820f38a8;
    local_210[1] = 1;
    local_1c0 = local_2f0;
    local_210[2] = 1;
    local_1b8 = &DAT_820f38a0;
    local_1b0 = local_2ec;
    local_1ac = local_2f4;
    local_1a8 = &DAT_820f38b0;
    local_1a0 = local_314;
    local_190 = &DAT_820f37b0;
    local_180 = local_2f0;
    local_178 = &DAT_820f38a0;
    local_170 = &DAT_820f3898;
    local_210[3] = 1;
    local_210[4] = 2;
    local_210[5] = 1;
    local_210[6] = 1;
    local_210[7] = 1;
    local_210[8] = 1;
    local_210[9] = 1;
    local_210[10] = 1;
    local_210[0xb] = 1;
    local_210[0xc] = 1;
    local_198 = &DAT_820f37a8;
    local_188 = &DAT_820f37a4;
    if (0 < (int)uVar2) {
      lVar25 = 0;
      iVar21 = 0;
      iVar12 = local_210[param_5];
      uVar20 = uVar19;
      do {
        iVar11 = 0;
        lVar22 = (ulonglong)*param_2 + lVar25 + 0x1f;
        if (0 < iVar12) {
          do {
            iVar10 = func_0x82248750(lVar22,local_1d0[param_5 * 2 + iVar11]);
            if (iVar10 == 0) {
              piVar9[0xb] = piVar9[0xb] + 1;
              *(undefined4 *)((int)local_160 + iVar21) = 1;
            }
            iVar11 = iVar11 + 1;
          } while (iVar11 < iVar12);
        }
        puVar24 = &local_2dc;
        lVar23 = 0x19;
        do {
          iVar11 = func_0x82f02cf0(lVar22,puVar24 + -1);
          if (iVar11 != 0) {
            *(uint *)((int)local_100 + iVar21) = *puVar24 | *(uint *)((int)local_100 + iVar21);
          }
          lVar23 = lVar23 + -1;
          puVar24 = puVar24 + 2;
        } while (lVar23 != 0);
        uVar20 = uVar20 - 1;
        lVar25 = lVar25 + 0x28;
        iVar21 = iVar21 + 4;
      } while (uVar20 != 0);
    }
  }
  if (piVar9[0xb] == 0) {
    piVar9[7] = 0;
    piVar9[8] = 0;
    piVar9[9] = 0;
    func_0x8279d358(uVar5);
    FUN_82efc920(0);
    return;
  }
  uVar13 = *(undefined4 *)(piVar9[0xc] + 0xf8);
  if (param_5 != -1) {
    uVar13 = 0x1b;
  }
  uVar6 = func_0x8279c6c8();
  func_0x8279d358(uVar13);
  lVar25 = ((ulonglong)(uint)piVar9[0xb] & 0x3fffffff) << 2;
  if (0x3fffffff < (uint)piVar9[0xb]) {
    lVar25 = -1;
  }
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    iVar12 = func_0x8279dd90((lVar25 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar12 = func_0x8279cf88(lVar25);
  }
  piVar9[7] = iVar12;
  func_0x8279d358(uVar6);
  lVar25 = ((ulonglong)(uint)piVar9[0xb] & 0x3fffffff) << 2;
  if (0x3fffffff < (uint)piVar9[0xb]) {
    lVar25 = -1;
  }
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    iVar12 = func_0x8279dd90((lVar25 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar12 = func_0x8279cf88(lVar25);
  }
  piVar9[8] = iVar12;
  lVar25 = ((ulonglong)(uint)piVar9[0xb] & 0x3fffffff) << 2;
  if (0x3fffffff < (uint)piVar9[0xb]) {
    lVar25 = -1;
  }
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    iVar12 = func_0x8279dd90((lVar25 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar12 = func_0x8279cf88(lVar25);
  }
  iVar21 = 0;
  piVar9[9] = iVar12;
  if (0 < piVar9[0xb]) {
    iVar11 = 0;
    iVar12 = 0;
    do {
      if (iVar12 < (int)uVar2) {
        piVar14 = local_160 + iVar12;
        do {
          if (*piVar14 != 0) break;
          iVar12 = iVar12 + 1;
          piVar14 = piVar14 + 1;
        } while (iVar12 < (int)uVar2);
      }
      iVar4 = iVar12 * 0x28 + *param_2;
      iVar10 = *(int *)(iVar4 + 8);
      iVar4 = *(int *)(iVar4 + 0xc);
      if (piVar9[7] != 0) {
        *(undefined4 *)(piVar9[7] + iVar11) = 0;
      }
      if (piVar9[8] != 0) {
        *(undefined4 *)(piVar9[8] + iVar11) = 0;
      }
      if (piVar9[9] != 0) {
        *(undefined4 *)(piVar9[9] + iVar11) = 0;
      }
      if (iVar10 != 0) {
        if (piVar9[7] != 0) {
          uVar13 = *(undefined4 *)(piVar9[0xc] + 0xf8);
          if (param_5 != -1) {
            uVar13 = 0x1b;
          }
          uVar6 = func_0x8279c6c8();
          func_0x8279d358(uVar13);
          uVar13 = func_0x827a49e0(iVar10,&local_308,local_318,local_31c);
          *(undefined4 *)(iVar11 + piVar9[7]) = uVar13;
          func_0x8279d358(uVar6);
        }
        if (piVar9[8] != 0) {
          uVar13 = func_0x827a49e0(iVar10,&local_308,local_318,local_31c);
          *(undefined4 *)(iVar11 + piVar9[8]) = uVar13;
        }
        if ((piVar9[9] != 0) && (iVar4 != 0)) {
          uVar13 = func_0x827a49e0(iVar10,&local_308,local_318,local_31c);
          *(undefined4 *)(piVar9[9] + iVar11) = uVar13;
        }
      }
      iVar21 = iVar21 + 1;
      iVar11 = iVar11 + 4;
      iVar12 = iVar12 + 1;
    } while (iVar21 < piVar9[0xb]);
  }
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    uVar20 = func_0x8279dd90(1,1);
  }
  else {
    uVar20 = func_0x8279cf88(0x10);
  }
  if ((uVar20 & 0xffffffff) == 0) {
    piVar14 = (int *)0x0;
  }
  else {
    piVar14 = (int *)func_0x827faae8(uVar20,0x100);
  }
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    uVar20 = func_0x8279dd90(1,1);
  }
  else {
    uVar20 = func_0x8279cf88(0x10);
  }
  if ((uVar20 & 0xffffffff) == 0) {
    piVar15 = (int *)0x0;
  }
  else {
    piVar15 = (int *)func_0x827faae8(uVar20,0x100);
  }
  if (0 < (int)uVar2) {
    iVar12 = 0;
    iVar21 = 0;
    do {
      if (((*(char *)(*param_2 + iVar12 + 0x21) != '_') || (*(int *)((int)local_160 + iVar21) != 0))
         && (iVar11 = *(int *)(*param_2 + iVar12 + 8), iVar11 != 0)) {
        local_308 = local_308 & 0xffffffff;
        iVar10 = func_0x827a49e0(iVar11,&local_2f4,&local_314,&local_308);
        if (iVar10 != 0) {
          func_0x827fabf8(piVar14,*(undefined4 *)(iVar10 + 0x20),*(undefined4 *)(iVar10 + 0x18));
        }
        func_0x831154e8(iVar10);
        if (*(int *)((int)local_100 + iVar21) == 0) {
          puVar16 = (undefined4 *)func_0x827a49e0(iVar11,&local_2f4,&local_314,&local_308);
          if (puVar16 != (undefined4 *)0x0) {
            func_0x827fabf8(piVar15,puVar16[1],*puVar16);
          }
          func_0x831154e8(puVar16);
        }
      }
      uVar19 = uVar19 - 1;
      iVar12 = iVar12 + 0x28;
      iVar21 = iVar21 + 4;
    } while (uVar19 != 0);
  }
  *piVar9 = 0;
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    iVar12 = func_0x8279dd90(0x13,1);
  }
  else {
    iVar12 = func_0x8279cf88(0x130);
  }
  if (iVar12 == 0) {
    piVar17 = (int *)0x0;
  }
  else {
    piVar17 = (int *)func_0x82754f28();
  }
  uVar6 = 0x3ff0000000000000;
  func_0x82755820(0x3ff0000000000000,piVar17,*piVar15,piVar15[2]);
  *piVar9 = (int)piVar17;
  (**(code **)(*piVar17 + 0x10))(piVar17);
  if (piVar15[1] != 0) {
    func_0x8279dfd0(piVar15[1],2);
  }
  piVar15[1] = 0;
  if (*piVar15 != 0) {
    func_0x8279dfd0(*piVar15,2);
  }
  *piVar15 = 0;
  func_0x8279dfd0(piVar15,1);
  uVar2 = *(uint *)(*piVar9 + 0xbc);
  piVar9[2] = 0;
  if (uVar2 != 0) {
    lVar25 = ((ulonglong)uVar2 & 0x3ffffff) << 6;
    if (0x3ffffff < uVar2) {
      lVar25 = -1;
    }
    iVar12 = func_0x8279d3b0();
    if (iVar12 == 0) {
      iVar12 = func_0x8279dd90((lVar25 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar12 = func_0x8279cf88(lVar25);
    }
    piVar9[2] = iVar12;
    lVar25 = 0;
    if (0 < (int)uVar2) {
      iVar12 = 0;
      do {
        (**(code **)(*(int *)*piVar9 + 8))((int *)*piVar9,lVar25);
        lVar25 = lVar25 + 1;
        altv207_13(in_vs32,in_vs35);
        iVar21 = iVar12 + piVar9[2];
        altv207_13(in_vs35,in_vs59);
        auVar26 = altv207_13(in_vs35,in_vs60);
        iVar12 = iVar12 + 0x40;
        in_vs60 = altv207_13(in_vs35,auVar26);
        puVar16 = (undefined4 *)((int)in_r0 + iVar21 & 0xfffffff0);
        *puVar16 = in_register_000103f0;
        puVar16[1] = in_register_000103f4;
        puVar16[2] = in_register_000103f8;
        puVar16[3] = in_vr63;
        puVar16 = (undefined4 *)(iVar21 + 0x10U & 0xfffffff0);
        *puVar16 = in_register_000103e0;
        puVar16[1] = in_register_000103e4;
        puVar16[2] = in_register_000103e8;
        puVar16[3] = in_vr62;
        puVar16 = (undefined4 *)(iVar21 + 0x20U & 0xfffffff0);
        *puVar16 = in_register_000103d0;
        puVar16[1] = in_register_000103d4;
        puVar16[2] = in_register_000103d8;
        puVar16[3] = in_vr61;
        puVar16 = (undefined4 *)(iVar21 + 0x30U & 0xfffffff0);
        *puVar16 = in_register_000103c0;
        puVar16[1] = in_register_000103c4;
        puVar16[2] = in_register_000103c8;
        puVar16[3] = in_vr60;
      } while ((int)lVar25 < (int)uVar2);
    }
  }
  uVar13 = *(undefined4 *)(piVar9[0xc] + 0xf8);
  if (param_5 != -1) {
    uVar13 = 0x1b;
  }
  uVar7 = func_0x8279c6c8();
  func_0x8279d358(uVar13);
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    iVar12 = func_0x8279dd90(0x13,1);
  }
  else {
    iVar12 = func_0x8279cf88(0x130);
  }
  if (iVar12 == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = func_0x82754f28();
  }
  func_0x82755820(uVar6,uVar8,*piVar14,piVar14[2]);
  piVar9[1] = (int)uVar8;
  func_0x8279d358(uVar7);
  if (piVar14[1] != 0) {
    func_0x8279dfd0(piVar14[1],2);
  }
  piVar14[1] = 0;
  if (*piVar14 != 0) {
    func_0x8279dfd0(*piVar14,2);
  }
  *piVar14 = 0;
  func_0x8279dfd0(piVar14,1);
  if (piVar9[0xb] == 0) {
    piVar9[4] = 0;
    piVar9[3] = 0;
    func_0x8279d358(uVar5);
    FUN_82efc920(1);
    return;
  }
  if (param_5 == -1) {
    uVar13 = *(undefined4 *)(piVar9[0xc] + 0xf8);
  }
  else {
    uVar13 = 0x1b;
  }
  uVar6 = func_0x8279c6c8();
  func_0x8279d358(uVar13);
  if (param_5 == -1) {
    if ((param_4 == 0) || (uVar7 = 0, param_4 == 3)) {
      uVar7 = 1;
    }
    iVar12 = func_0x8279d3b0();
    if (iVar12 != 0) {
      uVar19 = func_0x8279cf88(0x20);
      goto LAB_827fcefc;
    }
  }
  else {
    if ((((param_4 == 2) || (param_4 == 10)) ||
        ((param_4 == 1 || ((param_4 == 9 || (param_4 == 8)))))) || (uVar7 = 0, param_4 == 4)) {
      uVar7 = 1;
    }
    iVar12 = func_0x8279d3b0();
    if (iVar12 != 0) {
      uVar19 = func_0x8279cf88(0x20,1);
      goto LAB_827fcefc;
    }
  }
  uVar19 = func_0x8279dd90(2,1);
LAB_827fcefc:
  if ((uVar19 & 0xffffffff) == 0) {
    iVar12 = 0;
  }
  else {
    iVar12 = func_0x82804f78(uVar19,piVar9[1],piVar9[7],piVar9[8],piVar9[0xb],uVar7);
  }
  piVar9[4] = iVar12;
  func_0x8279d358(uVar6);
  uVar6 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    iVar12 = func_0x8279dd90(2,1);
  }
  else {
    iVar12 = func_0x8279cf88(0x20);
  }
  if (iVar12 == 0) {
    uVar7 = 0;
  }
  else {
    uVar7 = func_0x82804ef0();
  }
  piVar9[5] = (int)uVar7;
  func_0x82805c50(uVar7,piVar9[4],0);
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    iVar12 = func_0x8279dd90(2,1);
  }
  else {
    iVar12 = func_0x8279cf88(0x20);
  }
  if (iVar12 == 0) {
    uVar7 = 0;
  }
  else {
    uVar7 = func_0x82804ef0();
  }
  piVar9[6] = (int)uVar7;
  func_0x82805c50(uVar7,piVar9[4],0);
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    uVar19 = func_0x8279dd90(1,1);
  }
  else {
    uVar19 = func_0x8279cf88(0xc);
  }
  if ((uVar19 & 0xffffffff) == 0) {
    iVar12 = 0;
  }
  else {
    iVar12 = func_0x82804788(uVar19,piVar9[9],piVar9[7],piVar9[0xb],piVar9[0xc]);
  }
  piVar9[10] = iVar12;
  func_0x8279d358(uVar6);
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    uVar19 = func_0x8279dd90(2,1);
  }
  else {
    uVar19 = func_0x8279cf88(0x20);
  }
  if ((uVar19 & 0xffffffff) == 0) {
    iVar12 = 0;
  }
  else {
    iVar12 = func_0x82803dd8(uVar19,piVar9[4],piVar9[5],param_6,piVar9[6],piVar9[10],*piVar9,
                             piVar9[8]);
  }
  piVar9[3] = iVar12;
  func_0x827e3058(piVar9[0xc]);
  if (piVar9[0xc] != 0) {
    uVar6 = func_0x827e3650();
    if (piVar9[3] != 0) {
      func_0x82803690(piVar9[3],uVar6,0);
    }
  }
  func_0x827fb080(piVar9,param_3,1,param_6 != 0);
  func_0x8279d358(uVar5);
  FUN_82efc920(1);
  return;
}

