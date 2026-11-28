// rea decompile_all
// name: FUN_82bc8068
// address: 0x82bc8068
// body: available
// range: 0x82bc8068-0x82bc8cbb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 318a9d9b83980b5f3718510ca55888d25f624cb818c80d32910f2e031e789892
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82bc8cb8 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure3_probe/seeds.tsv (sha256 be93030cd18bfdd32853cd9e324ec0bdc49d3f34bff58ae7cfdd5b7a7fa6b14d: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bc8068(undefined8 param_1,int param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined8 param_6,undefined4 param_7,ulonglong param_8)

{
  char cVar1;
  short sVar2;
  int *piVar3;
  uint uVar4;
  undefined **ppuVar5;
  uint uVar6;
  undefined4 uVar7;
  float *pfVar8;
  bool bVar9;
  bool bVar10;
  undefined8 in_r0;
  ulonglong uVar11;
  undefined4 *puVar14;
  undefined4 *puVar15;
  undefined8 uVar12;
  undefined8 uVar13;
  int iVar16;
  int iVar17;
  int iVar18;
  undefined4 uVar19;
  undefined2 uVar21;
  int iVar20;
  longlong lVar22;
  undefined4 *puVar23;
  int iVar24;
  int *in_r13;
  longlong lVar25;
  int iVar26;
  ulonglong uVar27;
  int iVar28;
  longlong lVar29;
  bool bVar31;
  bool bVar32;
  longlong lVar30;
  ulonglong uVar33;
  ulonglong uVar34;
  longlong lVar35;
  double extraout_f1;
  double dVar36;
  double dVar37;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 auVar38 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs58 [16];
  undefined4 in_register_00010210;
  undefined4 in_register_00010214;
  undefined4 in_register_00010218;
  undefined4 in_vr33;
  undefined4 in_register_00010220;
  undefined4 in_register_00010224;
  undefined4 in_register_00010228;
  undefined4 in_vr34;
  undefined4 in_register_00010230;
  undefined4 in_register_00010234;
  undefined4 in_register_00010238;
  undefined4 in_vr35;
  undefined4 in_register_00010240;
  undefined4 in_register_00010244;
  undefined4 in_register_00010248;
  undefined4 in_vr36;
  undefined4 in_register_00010250;
  undefined4 in_register_00010254;
  undefined4 in_register_00010258;
  undefined4 in_vr37;
  undefined4 in_register_00010260;
  undefined4 in_register_00010264;
  undefined4 in_register_00010268;
  undefined4 in_vr38;
  undefined4 in_register_00010270;
  undefined4 in_register_00010274;
  undefined4 in_register_00010278;
  undefined4 in_vr39;
  undefined4 in_register_00010280;
  undefined4 in_register_00010284;
  undefined4 in_register_00010288;
  undefined4 in_vr40;
  undefined4 in_register_00010290;
  undefined4 in_register_00010294;
  undefined4 in_register_00010298;
  undefined4 in_vr41;
  undefined4 in_register_000102a0;
  undefined4 in_register_000102a4;
  undefined4 in_register_000102a8;
  undefined4 in_vr42;
  undefined4 in_register_000102b0;
  undefined4 in_register_000102b4;
  undefined4 in_register_000102b8;
  undefined4 in_vr43;
  undefined4 in_register_000102c0;
  undefined4 in_register_000102c4;
  undefined4 in_register_000102c8;
  undefined4 in_vr44;
  float fVar39;
  float fVar40;
  float fVar41;
  float fVar42;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  int local_e94;
  uint local_e8c;
  undefined4 local_e80;
  float fStack_e7c;
  undefined4 local_e78;
  float fStack_e74;
  int local_e70;
  undefined **local_e6c;
  undefined **local_e68;
  uint local_e64;
  undefined4 local_e60;
  undefined4 local_e5c;
  undefined4 local_e58;
  float local_e54;
  undefined4 local_e50;
  undefined4 local_e4c;
  float local_e48;
  undefined *local_e40;
  undefined1 local_e3c;
  undefined1 auStack_de0 [16];
  undefined1 auStack_dd0 [16];
  undefined8 local_dc0;
  undefined4 local_db8;
  float fStack_db4;
  undefined **local_d90;
  undefined1 local_d8c;
  undefined **local_c80;
  undefined1 local_c7c;
  undefined **local_b70;
  undefined1 local_b6c;
  undefined **local_a60;
  undefined1 local_a5c;
  undefined **local_950;
  undefined1 local_94c;
  undefined **local_840;
  undefined1 local_83c;
  undefined **local_6d0;
  undefined1 local_6cc;
  undefined **local_5c0;
  undefined1 local_5bc;
  undefined **local_4b0;
  undefined1 local_4ac;
  undefined **local_3a0;
  undefined1 local_39c;
  undefined **local_1b0;
  
  uVar11 = ZEXT48(&stack0x00000000);
  puVar14 = (undefined4 *)FUN_82efc8d0();
  puVar23 = (undefined4 *)(uVar11 - 0xef0);
  *puVar23 = register0x0000000c;
  puVar14[7] = 0;
  puVar14[8] = 0;
  iVar16 = *in_r13;
  puVar14[9] = 0x80000000;
  puVar14[10] = 0;
  puVar14[0x11] = 0;
  puVar14[0x12] = 0;
  puVar14[0x13] = 0x80000000;
  puVar14[0x14] = 0;
  puVar14[0x15] = 0;
  puVar14[0x16] = 0x80000000;
  puVar14[0x17] = 0;
  puVar14[0x18] = 0;
  puVar14[0x19] = 0x80000000;
  puVar14[3] = (float)extraout_f1;
  puVar14[4] = param_7;
  puVar14[0x1b] = 0;
  puVar14[0x1c] = 0;
  puVar14[1] = param_3;
  puVar14[2] = param_4;
  bVar31 = false;
  piVar3 = *(int **)(*(int *)(iVar16 + 8) + 0x2c);
  dVar36 = extraout_f1;
  puVar15 = (undefined4 *)(**(code **)(*piVar3 + 4))(piVar3,0x14);
  *(undefined2 *)(puVar15 + 1) = 0x14;
  *puVar15 = &DAT_8206dd58;
  *(undefined2 *)((int)puVar15 + 6) = 1;
  puVar15[2] = 0;
  puVar15[3] = 0;
  puVar15[4] = 0x80000000;
  *puVar14 = puVar15;
  func_0x824b6130(uVar11 - 0xdb0,puVar14[1],puVar14[2],2);
  uVar12 = (**(code **)(*(int *)*puVar14 + 0x24))((int *)*puVar14,uVar11 - 0xdb0);
  uVar13 = func_0x824b6360(0xffffffff833b7950);
  iVar16 = func_0x824eb2d8(uVar12,uVar13,0);
  func_0x824b61c0(uVar11 - 0xdb0);
  puVar14[0xe] = param_2;
  puVar14[0xb] = param_5;
  puVar14[0xf] = 0;
  puVar14[0x10] = 0;
  puVar14[0x1a] = 0;
  puVar14[5] = 0;
  puVar14[6] = 0;
  puVar14[0xc] = 1;
  puVar14[0xd] = 1;
  if (iVar16 == 0) goto LAB_82bc8ca8;
  uVar4 = *(uint *)(iVar16 + 0xc);
  uVar27 = (ulonglong)uVar4;
  uVar33 = -uVar27 & 0xfffffff0;
  local_e64 = uVar4;
  FUN_82efe0e4();
  iVar28 = 0;
  iVar18 = 0;
  lVar25 = (uVar11 - 0xef0) + uVar33;
  *(undefined4 *)lVar25 = *puVar23;
  lVar25 = lVar25 + 0x50;
  iVar26 = (int)lVar25;
  local_e70 = iVar26;
  FUN_82efca20(lVar25,0,uVar27);
  local_e3c = 0;
  bVar10 = true;
  local_e40 = &DAT_820012b4;
  if (param_2 == 0) {
    uVar12 = 0xffffffff820f2fb0;
LAB_82bc8250:
    func_0x827a3098(uVar11 - 0xe40,uVar12);
    uVar33 = 0;
    if (uVar27 != 0) {
      iVar20 = 0;
      iVar18 = 0;
      iVar28 = 0;
      do {
        local_a60 = (undefined **)&DAT_82003d9c;
        local_b70 = (undefined **)&DAT_82003d9c;
        local_a5c = 0;
        local_b6c = 0;
        func_0x827a3098(uVar11 - 0xb70,
                        *(uint *)(*(int *)(iVar20 + *(int *)(iVar16 + 8)) + 8) & 0xfffffffe);
        func_0x82bc6be8(puVar14,uVar11 - 0xa60,uVar11 - 0xb70);
        local_6d0 = (undefined **)&DAT_82003d9c;
        local_6cc = 0;
        func_0x827a3628(uVar11 - 0x6d0,uVar11 - 0xe40);
        iVar17 = func_0x82bc6c80(puVar14,uVar11 - 0xb70,uVar11 - 0x6d0);
        local_6d0 = &PTR_FUN_820012a0;
        if (iVar17 != 0) {
          puVar14[0xf] = puVar14[0xf] + 1;
          iVar17 = func_0x827a2bf8(uVar11 - 0xa60,0xffffffff82135710);
          if (iVar17 == 0) {
            iVar28 = iVar28 + 1;
            *(undefined1 *)((int)uVar33 + iVar26) = 1;
          }
          else {
            iVar17 = func_0x827a2bf8(uVar11 - 0xa60,0xffffffff82135718);
            if (iVar17 == 0) {
              iVar18 = iVar18 + 1;
              *(undefined1 *)((int)uVar33 + iVar26) = 2;
            }
          }
        }
        uVar33 = uVar33 + 1;
        local_a60 = &PTR_FUN_820012a0;
        local_b70 = &PTR_FUN_820012a0;
        iVar20 = iVar20 + 4;
      } while ((uVar33 & 0xffffffff) < uVar27);
    }
    puVar14[0xf] = (puVar14[0xf] - iVar28) + iVar18;
  }
  else {
    if (param_2 == 2) {
      uVar12 = 0xffffffff820f2754;
      goto LAB_82bc8250;
    }
    if (param_2 == 3) {
      uVar12 = 0xffffffff820f2fa8;
      goto LAB_82bc8250;
    }
    bVar10 = false;
    puVar14[0xf] = uVar4;
  }
  uVar4 = puVar14[0xf];
  if (0 < (int)uVar4) {
    lVar25 = ((ulonglong)uVar4 & 0x3fffffff) << 2;
    if (0x3fffffff < uVar4) {
      lVar25 = -1;
    }
    iVar18 = func_0x8279d3b0();
    if (iVar18 == 0) {
      uVar19 = func_0x8279dd90((lVar25 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar19 = func_0x8279cf88(lVar25);
    }
    puVar14[0x10] = uVar19;
    iVar18 = puVar14[0xf];
    if ((int)(puVar14[0x13] & 0x3fffffff) < iVar18) {
      iVar28 = (puVar14[0x13] & 0x3fffffff) << 1;
      if (iVar28 <= iVar18) {
        iVar28 = iVar18;
      }
      func_0x824b39d0(0xffffffff8327bccc,puVar14 + 0x11,iVar28,0x40);
    }
    puVar14[0x12] = iVar18;
    iVar18 = puVar14[0xf];
    if ((int)(puVar14[0x16] & 0x3fffffff) < iVar18) {
      iVar28 = (puVar14[0x16] & 0x3fffffff) << 1;
      if (iVar28 <= iVar18) {
        iVar28 = iVar18;
      }
      func_0x824b39d0(0xffffffff8327bccc,puVar14 + 0x14,iVar28,0x40);
    }
    puVar14[0x15] = iVar18;
    iVar18 = puVar14[0xf];
    if ((int)(puVar14[0x19] & 0x3fffffff) < iVar18) {
      iVar28 = (puVar14[0x19] & 0x3fffffff) << 1;
      if (iVar28 <= iVar18) {
        iVar28 = iVar18;
      }
      func_0x824b39d0(0xffffffff8327bccc,puVar14 + 0x17,iVar28,0x40);
    }
    puVar14[0x18] = iVar18;
    lVar25 = ((ulonglong)(uint)puVar14[0xf] & 0x7fffffff) << 1;
    if (0x7fffffff < (uint)puVar14[0xf]) {
      lVar25 = -1;
    }
    iVar18 = func_0x8279d3b0();
    if (iVar18 == 0) {
      uVar19 = func_0x8279dd90((lVar25 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar19 = func_0x8279cf88(lVar25);
    }
    puVar14[0x1a] = uVar19;
    lVar25 = ((ulonglong)(uint)puVar14[0xf] & 0xfffffff) << 4;
    if (0xfffffff < (uint)puVar14[0xf]) {
      lVar25 = -1;
    }
    iVar18 = func_0x8279d3b0();
    if (iVar18 == 0) {
      uVar19 = func_0x8279dd90((lVar25 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar19 = func_0x8279cf88(lVar25);
    }
    puVar14[5] = uVar19;
    lVar25 = ((ulonglong)(uint)puVar14[0xf] & 0x3ffffff) << 6;
    if (0x3ffffff < (uint)puVar14[0xf]) {
      lVar25 = -1;
    }
    iVar18 = func_0x8279d3b0();
    if (iVar18 == 0) {
      uVar19 = func_0x8279dd90((lVar25 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar19 = func_0x8279cf88(lVar25);
    }
    puVar14[6] = uVar19;
    dVar37 = 1.0;
    if ((param_8 & 0xffffffff) == 0) {
      puVar14[0x1b] = 0;
      puVar14[0x1c] = 0;
    }
    else {
      lVar25 = ((ulonglong)(uint)puVar14[0xf] & 0x3fffffff) << 2;
      if (0x3fffffff < (uint)puVar14[0xf]) {
        lVar25 = -1;
      }
      uVar19 = func_0x827a9df0(lVar25);
      puVar14[0x1c] = uVar19;
      lVar25 = ((ulonglong)(uint)puVar14[0xf] & 0xfffffff) << 4;
      if (0xfffffff < (uint)puVar14[0xf]) {
        lVar25 = -1;
      }
      uVar19 = func_0x827a9df0(lVar25);
      puVar14[0x1b] = uVar19;
      iVar18 = 0;
      if (0 < (int)puVar14[0xf]) {
        iVar28 = 0;
        iVar26 = 0;
        do {
          iVar18 = iVar18 + 1;
          puVar23 = (undefined4 *)(iVar26 + puVar14[0x1b]);
          iVar26 = iVar26 + 0x10;
          *puVar23 = 0;
          puVar23[3] = (float)dVar37;
          puVar23[1] = 0;
          puVar23[2] = 0;
          *(float *)(iVar28 + puVar14[0x1c]) = (float)dVar37;
          iVar28 = iVar28 + 4;
        } while (iVar18 < (int)puVar14[0xf]);
      }
      if (puVar14[0xe] == 0) {
        uVar33 = func_0x827e3210(param_8);
        if ((uVar33 & 0xffffffff) != 0) {
          FUN_827ebfd0(uVar11 - 0xea0,uVar33,uVar11 - 0x730);
        }
      }
      else if ((puVar14[0xe] == 2) &&
              (uVar33 = func_0x827e3218(param_8), (uVar33 & 0xffffffff) != 0)) {
        FUN_827ec500(uVar11 - 0xea0,uVar33,uVar11 - 0x290);
      }
    }
    uVar34 = 0;
    local_e8c = 0;
    uVar33 = 0;
    if (uVar27 != 0) {
      bVar32 = false;
      local_e94 = 0;
      local_e68 = &PTR_s_Bip_Pelvis_833224e4;
      local_e6c = &PTR_s_Bip_L_ThighTwis_833224cc;
      do {
        local_d90 = (undefined **)&DAT_82003d9c;
        local_c80 = (undefined **)&DAT_82003d9c;
        local_c7c = 0;
        local_d8c = 0;
        func_0x827a3098(uVar11 - 0xc80,
                        *(uint *)(*(int *)(local_e94 + *(int *)(iVar16 + 8)) + 8) & 0xfffffffe);
        func_0x827a3628(uVar11 - 0xd90,uVar11 - 0xc80);
        FUN_82efcf48(uVar11 - 0xd8c,uVar11 - 0xc7c,0x100);
        uVar12 = func_0x827a2b80(uVar11 - 0xd90,0x3a);
        if (-1 < (int)uVar12) {
          func_0x827a3940(uVar11 - 0x1b0,uVar11 - 0xd90,uVar12);
          uVar12 = func_0x82822f48();
          local_840 = (undefined **)&DAT_82003d9c;
          local_83c = 0;
          func_0x827a3098(uVar11 - 0x840,uVar12);
          local_1b0 = &PTR_FUN_820012a0;
          func_0x827a3628(uVar11 - 0xd90,uVar11 - 0x840);
          FUN_82efcf48(uVar11 - 0xd8c,uVar11 - 0x83c,0x100);
          local_840 = &PTR_FUN_820012a0;
        }
        if (bVar10) {
          local_3a0 = (undefined **)&DAT_82003d9c;
          local_39c = 0;
          func_0x827a3628(uVar11 - 0x3a0,uVar11 - 0xe40);
          bVar32 = true;
          bVar31 = true;
          iVar18 = func_0x82bc6c80(puVar14,uVar11 - 0xc80,uVar11 - 0x3a0);
          bVar9 = true;
          if (iVar18 != 0) goto LAB_82bc87ec;
        }
        else {
LAB_82bc87ec:
          bVar9 = false;
        }
        if (bVar32) {
          bVar32 = false;
          bVar31 = false;
          local_3a0 = &PTR_FUN_820012a0;
        }
        if (!bVar9) {
          cVar1 = *(char *)((int)uVar34 + local_e70);
          if (cVar1 != '\x01') {
            iVar18 = 0;
            uVar4 = (uint)(cVar1 == '\x02');
            if (uVar4 != 0xffffffff) {
              lVar29 = (uVar33 & 0x3fffffff) << 2;
              lVar30 = (uVar33 & 0xfffffff) << 4;
              lVar35 = (uVar33 & 0x3ffffff) << 6;
              lVar25 = (uVar33 & 0x7fffffff) << 1;
              do {
                iVar28 = (int)lVar29;
                *(undefined4 *)(iVar28 + puVar14[0x10]) =
                     *(undefined4 *)(local_e94 + *(int *)(iVar16 + 8));
                uVar12 = func_0x82822f48(uVar11 - 0xd90);
                func_0x8279ff18(uVar11 - 0xe10,0x10,uVar12,0xf);
                uVar19 = puVar14[0xb];
                uVar12 = func_0x82754e18(uVar11 - 0xe10);
                uVar21 = func_0x82754e90(uVar19,uVar12);
                iVar26 = (int)lVar25;
                *(undefined2 *)(puVar14[0x1a] + iVar26) = uVar21;
                if ((int)param_8 != 0) {
                  if (puVar14[0xe] == 0) {
                    lVar22 = uVar11 - 0x730;
                    uVar12 = 6;
                    ppuVar5 = local_e6c;
                  }
                  else {
                    if (puVar14[0xe] != 2) goto LAB_82bc88f4;
                    lVar22 = uVar11 - 0x290;
                    uVar12 = 0xe;
                    ppuVar5 = local_e68;
                  }
                  func_0x82bc6890(puVar14,uVar33,uVar12,ppuVar5,lVar22);
                }
LAB_82bc88f4:
                if (iVar18 == 0) {
                  if ((int)param_8 == 0) {
                    func_0x82bc6950(dVar36,*(undefined4 *)(iVar28 + puVar14[0x10]));
                  }
                }
                else {
                  uVar19 = func_0x82bc7910(puVar14,*(undefined4 *)(iVar28 + puVar14[0x10]),2);
                  *(undefined4 *)(iVar28 + puVar14[0x10]) = uVar19;
                }
                sVar2 = *(short *)(puVar14[0x1a] + iVar26);
                iVar20 = (int)lVar30;
                if (sVar2 != -1) {
                  iVar17 = puVar14[0xb];
                  if ((sVar2 < 0) || (*(int *)(iVar17 + 0xbc) <= (int)sVar2)) {
                    iVar24 = 0;
                  }
                  else {
                    iVar24 = *(int *)(iVar17 + 0xb8) + ((int)sVar2 + sVar2 * 4) * 0x10;
                  }
                  local_e60 = puVar14[3];
                  uVar19 = *(undefined4 *)(iVar24 + 0x30);
                  uVar7 = *(undefined4 *)(iVar28 + puVar14[0x10]);
                  fStack_e74 = (float)dVar37;
                  local_e54 = (float)dVar37;
                  altv207_13(in_vs32,in_vs39);
                  altv207_13(in_vs42,in_vs41);
                  pfVar8 = (float *)((int)in_r0 + (int)(uVar11 - 0xe50) & 0xfffffff0);
                  *pfVar8 = in_register_000103f0;
                  pfVar8[1] = in_register_000103f4;
                  pfVar8[2] = in_register_000103f8;
                  pfVar8[3] = in_vr63;
                  local_e78 = local_e4c;
                  fStack_e7c = -local_e48;
                  local_e80 = local_e50;
                  altv207_13(in_vs32,in_vs38);
                  fVar39 = in_register_000103e0 * in_register_000103d0;
                  fVar40 = in_register_000103e4 * in_register_000103d4;
                  fVar41 = in_register_000103e8 * in_register_000103d8;
                  fVar42 = in_vr62 * in_vr61;
                  pfVar8 = (float *)((int)&local_e80 + (int)in_r0 & 0xfffffff0);
                  *pfVar8 = fVar39;
                  pfVar8[1] = fVar40;
                  pfVar8[2] = fVar41;
                  pfVar8[3] = fVar42;
                  local_e5c = local_e60;
                  local_e58 = local_e60;
                  func_0x82bc73c8(uVar11 - 0xe00,iVar17,uVar19,uVar11 - 0xe80,uVar11 - 0xe60,
                                  uVar11 - 0xe50,0x40,uVar7);
                  func_0x8279e918(uVar11 - 0xe00,uVar11 - 0xe00);
                  iVar17 = puVar14[5];
                  altv207_13(in_vs32,in_vs41);
                  altv207_13(in_vs32,in_vs40);
                  altv207_13(in_vs32,in_vs39);
                  altv207_13(in_vs32,in_vs38);
                  local_dc0 = CONCAT44(local_e80,fStack_e7c);
                  _local_db8 = CONCAT44(local_e78,(float)dVar37);
                  altv207_13(in_vs32,in_vs35);
                  pfVar8 = (float *)((int)&local_e80 + (int)in_r0 & 0xfffffff0);
                  *pfVar8 = in_register_000103f0 * in_register_000103f0 +
                            in_register_000103f4 * in_register_000103d0 +
                            in_register_000103f8 * in_register_000103e0 + in_vr63 * fVar39;
                  pfVar8[1] = in_register_000103f0 * in_register_000103f4 +
                              in_register_000103f4 * in_register_000103d4 +
                              in_register_000103f8 * in_register_000103e4 + in_vr63 * fVar40;
                  pfVar8[2] = in_register_000103f0 * in_register_000103f8 +
                              in_register_000103f4 * in_register_000103d8 +
                              in_register_000103f8 * in_register_000103e8 + in_vr63 * fVar41;
                  pfVar8[3] = in_register_000103f0 * in_vr63 + in_register_000103f4 * in_vr61 +
                              in_register_000103f8 * in_vr62 + in_vr63 * fVar42;
                  *(ulonglong *)(iVar20 + iVar17) = CONCAT44(local_e80,fStack_e7c);
                  *(ulonglong *)(iVar20 + iVar17 + 8) = CONCAT44(local_e78,fStack_e74);
                }
                if (iVar18 != 0) {
                  *(float *)(iVar20 + puVar14[5] + 4) = -*(float *)(iVar20 + puVar14[5] + 4);
                  local_4b0 = (undefined **)&DAT_82003d9c;
                  local_4ac = 0;
                  func_0x827a3098(uVar11 - 0x4b0,uVar11 - 0xe10);
                  local_950 = (undefined **)&DAT_82003d9c;
                  local_94c = 0;
                  uVar12 = func_0x82822f48(uVar11 - 0x4b0);
                  func_0x827a3098(uVar11 - 0x950,uVar12);
                  func_0x827a3688(uVar11 - 0x950,0xffffffff8213569c,0xffffffff821356a4);
                  uVar12 = func_0x82822f48(uVar11 - 0x950);
                  local_5c0 = (undefined **)&DAT_82003d9c;
                  local_5bc = 0;
                  func_0x827a3098(uVar11 - 0x5c0,uVar12);
                  local_950 = &PTR_FUN_820012a0;
                  iVar20 = func_0x82822f48(uVar11 - 0x5c0);
                  uVar19 = puVar14[0xb];
                  if (iVar20 == 0) {
                    uVar21 = 0xffff;
                  }
                  else {
                    uVar12 = func_0x82754e18();
                    uVar21 = func_0x82754e90(uVar19,uVar12);
                  }
                  *(undefined2 *)(puVar14[0x1a] + iVar26) = uVar21;
                  local_5c0 = &PTR_FUN_820012a0;
                  local_4b0 = &PTR_FUN_820012a0;
                }
                uVar12 = (**(code **)(*(int *)puVar14[0xb] + 8))
                                   ((int *)puVar14[0xb],*(undefined2 *)(puVar14[0x1a] + iVar26));
                altv207_13(in_vs32,in_vs35);
                auVar38 = altv207_13(in_vs35,in_vs56);
                uVar6 = puVar14[0x11];
                in_vs42 = altv207_13(in_vs39,in_vs57);
                in_vs41 = altv207_13(in_vs39,in_vs58);
                iVar26 = (int)in_r0;
                puVar23 = (undefined4 *)(iVar26 + (int)(uVar11 - 0xe00) & 0xfffffff0);
                *puVar23 = in_register_000102c0;
                puVar23[1] = in_register_000102c4;
                puVar23[2] = in_register_000102c8;
                puVar23[3] = in_vr44;
                puVar23 = (undefined4 *)(iVar26 + (int)(uVar11 - 0xdf0) & 0xfffffff0);
                *puVar23 = in_register_000102b0;
                puVar23[1] = in_register_000102b4;
                puVar23[2] = in_register_000102b8;
                puVar23[3] = in_vr43;
                puVar23 = (undefined4 *)((uint)(auStack_de0 + iVar26) & 0xfffffff0);
                *puVar23 = in_register_000102a0;
                puVar23[1] = in_register_000102a4;
                puVar23[2] = in_register_000102a8;
                puVar23[3] = in_vr42;
                puVar23 = (undefined4 *)((uint)(auStack_dd0 + iVar26) & 0xfffffff0);
                *puVar23 = in_register_00010290;
                puVar23[1] = in_register_00010294;
                puVar23[2] = in_register_00010298;
                puVar23[3] = in_vr41;
                func_0x824bc5d8(lVar35 + (ulonglong)uVar6,uVar11 - 0xe00,uVar11 - 0xdf0,
                                uVar11 - 0xe00,uVar12);
                in_vs40 = altv207_13(in_vs32,auVar38);
                iVar26 = (int)lVar35 + puVar14[0x14];
                puVar23 = (undefined4 *)((int)in_r0 + iVar26 & 0xfffffff0);
                *puVar23 = in_register_00010280;
                puVar23[1] = in_register_00010284;
                puVar23[2] = in_register_00010288;
                puVar23[3] = in_vr40;
                in_vs39 = altv207_13(auVar38,in_vs56);
                puVar23 = (undefined4 *)(iVar26 + 0x10U & 0xfffffff0);
                *puVar23 = in_register_00010270;
                puVar23[1] = in_register_00010274;
                puVar23[2] = in_register_00010278;
                puVar23[3] = in_vr39;
                in_vs38 = altv207_13(auVar38,in_vs57);
                puVar23 = (undefined4 *)(iVar26 + 0x20U & 0xfffffff0);
                *puVar23 = in_register_00010260;
                puVar23[1] = in_register_00010264;
                puVar23[2] = in_register_00010268;
                puVar23[3] = in_vr38;
                altv207_13(auVar38,in_vs58);
                puVar23 = (undefined4 *)(iVar26 + 0x30U & 0xfffffff0);
                *puVar23 = in_register_00010250;
                puVar23[1] = in_register_00010254;
                puVar23[2] = in_register_00010258;
                puVar23[3] = in_vr37;
                iVar26 = (int)lVar35 + puVar14[0x17];
                altv207_13(in_vs32,auVar38);
                puVar23 = (undefined4 *)((int)in_r0 + iVar26 & 0xfffffff0);
                *puVar23 = in_register_00010240;
                puVar23[1] = in_register_00010244;
                puVar23[2] = in_register_00010248;
                puVar23[3] = in_vr36;
                in_vs35 = altv207_13(auVar38,in_vs56);
                puVar23 = (undefined4 *)(iVar26 + 0x10U & 0xfffffff0);
                *puVar23 = in_register_00010230;
                puVar23[1] = in_register_00010234;
                puVar23[2] = in_register_00010238;
                puVar23[3] = in_vr35;
                altv207_13(auVar38,in_vs57);
                puVar23 = (undefined4 *)(iVar26 + 0x20U & 0xfffffff0);
                *puVar23 = in_register_00010220;
                puVar23[1] = in_register_00010224;
                puVar23[2] = in_register_00010228;
                puVar23[3] = in_vr34;
                altv207_13(auVar38,in_vs58);
                puVar23 = (undefined4 *)(iVar26 + 0x30U & 0xfffffff0);
                *puVar23 = in_register_00010210;
                puVar23[1] = in_register_00010214;
                puVar23[2] = in_register_00010218;
                puVar23[3] = in_vr33;
                func_0x82bc69f8(puVar14,*(undefined4 *)(iVar28 + puVar14[0x10]),
                                lVar30 + (ulonglong)(uint)puVar14[5],
                                (ulonglong)(uint)puVar14[6] + lVar35);
                iVar18 = iVar18 + 1;
                uVar33 = uVar33 + 1;
                lVar25 = lVar25 + 2;
                lVar35 = lVar35 + 0x40;
                lVar30 = lVar30 + 0x10;
                lVar29 = lVar29 + 4;
              } while (iVar18 < (int)(uVar4 + 1));
              uVar34 = (ulonglong)local_e8c;
            }
          }
          uVar27 = (ulonglong)local_e64;
          bVar32 = bVar31;
        }
        local_d90 = &PTR_FUN_820012a0;
        uVar34 = uVar34 + 1;
        local_e94 = local_e94 + 4;
        local_e8c = (uint)uVar34;
        local_c80 = local_d90;
      } while ((uVar34 & 0xffffffff) < uVar27);
    }
  }
LAB_82bc8ca8:
  FUN_82efc920(puVar14);
  return;
}

