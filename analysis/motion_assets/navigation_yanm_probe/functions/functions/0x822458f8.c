// rea decompile_all
// name: FUN_822458f8
// address: 0x822458f8
// body: available
// range: 0x822458f8-0x82246423 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 77fa4e92cdb1c2e9e33cff14d99b878fe5a35717cfa72bf5a8e25cc8518516e2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82246378 to 0x82efc930 FUN_82efc930 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82246400 to 0x82efc930 FUN_82efc930 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82246420 to 0x82efc930 FUN_82efc930 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_yanm_probe/seeds.tsv (sha256 086f1654ff798ccf01f417884ca15830f9df7b034d4cfb566641a87bbe79c1a9: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822458f8(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  float fVar2;
  short sVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  int iVar7;
  int iVar8;
  ushort *puVar9;
  int iVar10;
  float *pfVar11;
  int iVar12;
  bool bVar13;
  int iVar15;
  undefined4 *puVar16;
  ulonglong uVar14;
  ulonglong uVar17;
  short *psVar18;
  short *psVar19;
  short *psVar20;
  int iVar21;
  longlong lVar22;
  ulonglong uVar23;
  int iVar24;
  uint uVar25;
  longlong lVar26;
  longlong lVar27;
  ushort *puVar28;
  double dVar29;
  double dVar30;
  longlong local_1f0 [2];
  longlong local_1e0;
  undefined4 local_1d8;
  undefined4 local_1d4;
  float local_1d0;
  float local_1cc;
  float local_1c8;
  float local_1c4;
  float local_1c0;
  float local_1bc;
  float local_1b8;
  float local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  longlong local_1a0;
  float local_190;
  float local_18c;
  float local_188;
  float local_184;
  float local_180;
  float local_17c;
  float local_178;
  float local_174;
  float local_170;
  float local_16c;
  float local_168;
  float local_164;
  float local_160;
  float local_15c;
  float local_158;
  float local_154;
  undefined1 auStack_150 [64];
  undefined1 auStack_110 [64];
  undefined1 auStack_d0 [208];
  
  iVar15 = FUN_82efc8e0();
  lVar27 = (param_2 & 0x3fffffff) * 4;
  iVar7 = *(int *)(iVar15 + 0x20);
  iVar1 = (int)*(float *)(iVar15 + 0x30);
  local_1f0[0] = (longlong)iVar1;
  lVar22 = (param_2 + (param_2 & 0x3fffffff) * 4 & 0xfffffff) * 0x10;
  iVar10 = (int)lVar27;
  puVar9 = *(ushort **)(*(int *)(iVar15 + 0x40) + iVar10);
  iVar24 = 0;
  lVar26 = (ulonglong)*(uint *)(iVar15 + 0x50) + lVar22;
  iVar21 = 0;
  bVar13 = false;
  uVar23 = param_2;
  if (iVar7 != 0) {
    if ((int)param_2 < *(int *)(iVar15 + 0x70)) {
      if (*(int *)(iVar7 + 0xbc) < 1) {
        iVar24 = 0;
      }
      else {
        iVar24 = *(int *)(iVar7 + 0xb8);
      }
      iVar21 = *(int *)(iVar7 + 0x104);
    }
    if (((*(int *)(iVar15 + 0x4c) != 0) && (iVar21 != 0)) && (iVar24 != 0)) {
      bVar13 = true;
      sVar3 = *(short *)(iVar10 + iVar21 + 2);
      uVar23 = (longlong)sVar3;
      if (sVar3 == -1) {
        uVar23 = param_2;
      }
      lVar26 = (uVar23 + (uVar23 & 0x3fffffff) * 4 & 0xfffffff) * 0x10 +
               (ulonglong)*(uint *)(iVar15 + 0x50);
    }
  }
  if (puVar9 == (ushort *)0x0) goto LAB_82246414;
  uVar4 = *puVar9;
  uVar25 = uVar4 >> 5 & 1;
  dVar29 = 1.0;
  dVar30 = 0.0;
  pfVar11 = (float *)lVar26;
  iVar7 = (int)lVar22;
  if ((uVar4 & 0x2000) == 0) {
LAB_82245aec:
    if ((uVar4 & 0x4000) != 0) {
      puVar28 = puVar9 + (uint)(uVar4 >> 0xf) * (uVar25 + 2) * 6 + 4;
      if (puVar28 != (ushort *)0x0) {
        iVar8 = *(int *)(iVar15 + 0x58);
        if (*(int *)(iVar8 + iVar10) == -1) {
          puVar16 = (undefined4 *)FUN_82240da8(local_1f0,iVar15,puVar28,iVar1,uVar25);
          *(undefined4 *)(iVar8 + iVar10) = *puVar16;
          uVar6 = *(undefined2 *)(*(int *)(iVar15 + 0x58) + iVar10);
          if ((ulonglong)*(uint *)(iVar15 + 0x5c) == 0) {
            FUN_82244258(iVar15,puVar28,uVar6,
                         (ulonglong)*(uint *)(iVar15 + 100) + (param_2 & 0x7ffffff) * 0x20);
          }
          else if (*(int *)(iVar15 + 0xdc) == 0) {
            FUN_82243608(iVar15,puVar28,uVar6,
                         (param_2 & 0x3ffffff) * 0x40 + (ulonglong)*(uint *)(iVar15 + 0x5c));
          }
          else {
            func_0x822440c8();
          }
        }
        FUN_822448b8(iVar15,lVar26,(ulonglong)*(uint *)(iVar15 + 0x58) + lVar27,puVar28,param_2);
        pfVar11[0x10] = (float)((uint)pfVar11[0x10] | 1);
        uVar14 = FUN_8223f070(puVar9);
        if ((uVar14 & 0xffffffff) == 0) {
          uVar14 = FUN_8223f2a0(puVar9);
          if ((uVar14 & 0xffffffff) != 0) {
            iVar8 = *(int *)(iVar15 + 0x58);
            iVar12 = (int)((*(uint *)(iVar15 + 0x78) + param_2 & 0xffffffff) << 2);
            if (*(int *)(iVar12 + iVar8) == -1) {
              puVar16 = (undefined4 *)FUN_82240da8(local_1f0,iVar15,uVar14,iVar1,uVar25);
              *(undefined4 *)(iVar12 + iVar8) = *puVar16;
            }
            local_190 = (float)dVar30;
            local_18c = (float)dVar30;
            local_188 = (float)dVar30;
            local_184 = (float)dVar29;
            func_0x82245298(iVar15,&local_190,
                            (*(uint *)(iVar15 + 0x78) + param_2 & 0x3fffffff) * 4 +
                            (ulonglong)*(uint *)(iVar15 + 0x58),uVar14,param_2);
            func_0x827a43c0(lVar26,lVar26,&local_190);
          }
        }
        else {
          iVar8 = *(int *)(iVar15 + 0x58);
          iVar12 = (int)((*(uint *)(iVar15 + 0x78) + param_2 & 0xffffffff) << 2);
          if (*(int *)(iVar12 + iVar8) == -1) {
            puVar16 = (undefined4 *)FUN_82240da8(local_1f0,iVar15,uVar14,iVar1,uVar25);
            *(undefined4 *)(iVar12 + iVar8) = *puVar16;
          }
          local_170 = (float)dVar30;
          local_16c = (float)dVar30;
          local_168 = (float)dVar30;
          local_164 = (float)dVar29;
          FUN_82244f58(iVar15,&local_170,
                       (*(uint *)(iVar15 + 0x78) + param_2 & 0x3fffffff) * 4 +
                       (ulonglong)*(uint *)(iVar15 + 0x58),uVar14,param_2);
          func_0x827a43c0(lVar26,lVar26,&local_170);
        }
        goto LAB_82245fbc;
      }
    }
    uVar14 = FUN_8223f0d0(puVar9);
    if ((uVar14 & 0xffffffff) == 0) {
      uVar14 = FUN_8223f3c8(puVar9);
      if ((uVar14 & 0xffffffff) == 0) {
        if (iVar24 == 0) {
          *pfVar11 = (float)dVar30;
          pfVar11[1] = (float)dVar30;
          pfVar11[2] = (float)dVar30;
          pfVar11[3] = (float)dVar29;
        }
        else {
          iVar1 = iVar7 + iVar24;
          local_1c0 = *(float *)(iVar1 + 0x20);
          local_1bc = *(float *)(iVar1 + 0x24);
          local_1b8 = *(float *)(iVar1 + 0x28);
          local_1b4 = *(float *)(iVar1 + 0x2c);
          local_160 = local_1c0;
          local_15c = local_1bc;
          local_158 = local_1b8;
          local_154 = local_1b4;
          func_0x827a47e8(lVar26,&local_160);
        }
      }
      else {
        iVar8 = *(int *)(iVar15 + 0x58);
        if (*(int *)(iVar8 + iVar10) == -1) {
          uVar17 = uVar14;
          puVar16 = (undefined4 *)func_0x82241098(local_1f0,iVar15,uVar14,iVar1,uVar25);
          *(undefined4 *)(iVar8 + iVar10) = *puVar16;
          uVar6 = *(undefined2 *)(*(int *)(iVar15 + 0x58) + iVar10);
          if ((ulonglong)*(uint *)(iVar15 + 0x5c) == 0) {
            func_0x822443f8(iVar15,uVar17,uVar6,
                            (ulonglong)*(uint *)(iVar15 + 100) + (param_2 & 0x7ffffff) * 0x20);
          }
          else {
            func_0x82244028(iVar15,uVar17,uVar6,
                            (param_2 & 0x3ffffff) * 0x40 + (ulonglong)*(uint *)(iVar15 + 0x5c));
          }
        }
        func_0x822455d8(iVar15,lVar26,(ulonglong)*(uint *)(iVar15 + 0x58) + lVar27,uVar14,param_2);
        pfVar11[0x10] = (float)((uint)pfVar11[0x10] | 1);
      }
    }
    else {
      iVar8 = *(int *)(iVar15 + 0x58);
      if (*(int *)(iVar8 + iVar10) == -1) {
        puVar16 = (undefined4 *)FUN_82240f98(local_1f0,iVar15,uVar14,iVar1,uVar25);
        *(undefined4 *)(iVar8 + iVar10) = *puVar16;
      }
      FUN_8223f780(iVar15,lVar26,(ulonglong)*(uint *)(iVar15 + 0x58) + lVar27,uVar14,param_2);
      pfVar11[0x10] = (float)((uint)pfVar11[0x10] | 1);
      uVar14 = FUN_8223f138(puVar9);
      if ((uVar14 & 0xffffffff) == 0) {
        uVar14 = FUN_8223f330(puVar9);
        if ((uVar14 & 0xffffffff) != 0) {
          iVar8 = *(int *)(iVar15 + 0x58);
          iVar12 = (int)((*(uint *)(iVar15 + 0x78) + param_2 & 0xffffffff) << 2);
          if (*(int *)(iVar12 + iVar8) == -1) {
            puVar16 = (undefined4 *)FUN_82240f98(local_1f0,iVar15,uVar14,iVar1,uVar25);
            *(undefined4 *)(iVar12 + iVar8) = *puVar16;
          }
          local_1c0 = (float)dVar30;
          local_1bc = (float)dVar30;
          local_1b8 = (float)dVar30;
          local_1b4 = (float)dVar29;
          FUN_82240080(iVar15,&local_1c0,
                       (*(uint *)(iVar15 + 0x78) + param_2 & 0x3fffffff) * 4 +
                       (ulonglong)*(uint *)(iVar15 + 0x58),uVar14,param_2);
          func_0x827a43c0(lVar26,lVar26,&local_1c0);
        }
      }
      else {
        iVar8 = *(int *)(iVar15 + 0x58);
        iVar12 = (int)((*(uint *)(iVar15 + 0x78) + param_2 & 0xffffffff) << 2);
        if (*(int *)(iVar12 + iVar8) == -1) {
          puVar16 = (undefined4 *)FUN_82240f98(local_1f0,iVar15,uVar14,iVar1,uVar25);
          *(undefined4 *)(iVar12 + iVar8) = *puVar16;
        }
        local_180 = (float)dVar30;
        local_17c = (float)dVar30;
        local_178 = (float)dVar30;
        local_174 = (float)dVar29;
        FUN_8223fbc0(iVar15,&local_180,
                     (*(uint *)(iVar15 + 0x78) + param_2 & 0x3fffffff) * 4 +
                     (ulonglong)*(uint *)(iVar15 + 0x58),uVar14,param_2);
        func_0x827a43c0(lVar26,lVar26,&local_180);
      }
    }
  }
  else {
    puVar28 = puVar9 + (uint)(uVar4 >> 0xf) * (uVar25 + 2) * 6 +
                       ((uVar4 >> 0xe & 1) * (uVar25 + 1) + 1) * 4;
    if (puVar28 == (ushort *)0x0) goto LAB_82245aec;
    iVar8 = *(int *)(iVar15 + 0x58);
    if (*(int *)(iVar8 + iVar10) == -1) {
      puVar16 = (undefined4 *)func_0x82240ea0(local_1f0,iVar15,puVar28,iVar1,uVar25);
      *(undefined4 *)(iVar8 + iVar10) = *puVar16;
      uVar6 = *(undefined2 *)(*(int *)(iVar15 + 0x58) + iVar10);
      if ((ulonglong)*(uint *)(iVar15 + 0x5c) == 0) {
        func_0x822442c0(iVar15,puVar28,uVar6,
                        (ulonglong)*(uint *)(iVar15 + 100) + (param_2 & 0x7ffffff) * 0x20);
      }
      else if (*(int *)(iVar15 + 0xdc) == 0) {
        func_0x82243890(iVar15,puVar28,uVar6,
                        (param_2 & 0x3ffffff) * 0x40 + (ulonglong)*(uint *)(iVar15 + 0x5c));
      }
      else {
        func_0x82244190();
      }
    }
    func_0x82244c78(iVar15,lVar26,(ulonglong)*(uint *)(iVar15 + 0x58) + lVar27,puVar28,param_2);
    pfVar11[0x10] = (float)((uint)pfVar11[0x10] | 1);
  }
LAB_82245fbc:
  func_0x827a3b60(lVar26,lVar26);
  if (bVar13) {
    iVar7 = iVar7 + iVar24;
    local_1b0 = *(undefined4 *)(iVar7 + 0x20);
    local_1ac = *(undefined4 *)(iVar7 + 0x24);
    local_1e0 = *(undefined8 *)(iVar7 + 0x20);
    local_1d8 = *(undefined4 *)(iVar7 + 0x28);
    local_1d4 = *(undefined4 *)(iVar7 + 0x2c);
    local_1a8 = local_1d8;
    local_1a4 = local_1d4;
    func_0x8279ec00(auStack_110,&local_1b0);
    func_0x8279e918(auStack_d0,auStack_110);
    local_1d0 = (float)dVar30;
    local_1cc = (float)dVar30;
    local_1c8 = (float)dVar30;
    local_1c4 = (float)dVar29;
    func_0x827a3bb8(lVar26,auStack_150);
    func_0x82221ea8(auStack_150,auStack_d0,auStack_150);
    func_0x827a3f78(&local_1d0,auStack_150);
    uVar4 = *(ushort *)(iVar10 + iVar21);
    if (uVar4 == 0) {
      local_1cc = -local_1cc;
LAB_822460bc:
      local_1c8 = -local_1c8;
    }
    else {
      if (uVar4 == 1) {
        local_1d0 = -local_1d0;
        goto LAB_822460bc;
      }
      if (uVar4 < 3) {
        local_1d0 = -local_1d0;
        local_1cc = -local_1cc;
      }
    }
    func_0x827a3bb8(&local_1d0,auStack_150);
    iVar24 = (int)uVar23 * 0x50 + iVar24;
    local_1d8 = *(undefined4 *)(iVar24 + 0x28);
    local_1d4 = *(undefined4 *)(iVar24 + 0x2c);
    local_1b0 = *(undefined4 *)(iVar24 + 0x20);
    local_1ac = *(undefined4 *)(iVar24 + 0x24);
    local_1e0 = *(longlong *)(iVar24 + 0x20);
    local_1a8 = local_1d8;
    local_1a4 = local_1d4;
    func_0x8279ec00(auStack_110,&local_1b0);
    func_0x82221ea8(auStack_150,auStack_110,auStack_150);
    func_0x827a3f78(lVar26,auStack_150);
  }
  if ((*(int *)(iVar15 + 0x1c) != 0) &&
     (puVar16 = (undefined4 *)FUN_8223f1a8(puVar9), puVar16 != (undefined4 *)0x0)) {
    if (0 < (int)puVar16[1]) {
      psVar20 = (short *)*puVar16;
      fVar2 = *(float *)(iVar15 + 0x30);
      psVar18 = psVar20 + puVar16[1] * 4 + -4;
      local_1f0[0] = (longlong)(int)(uint)(ushort)psVar20[3];
      if ((float)local_1f0[0] < fVar2) {
        do {
          psVar19 = psVar20;
          if (psVar19 == psVar18) {
            pfVar11[8] = (float)(longlong)*psVar19 * 0.00390625;
            pfVar11[9] = (float)(longlong)psVar19[1] * 0.00390625;
            lVar22 = (longlong)psVar19[2];
            local_1e0 = lVar22;
            goto LAB_822463d4;
          }
          psVar20 = psVar19 + 4;
          local_1f0[0] = (longlong)(int)(uint)(ushort)psVar19[7];
        } while ((float)local_1f0[0] < fVar2);
        if (psVar19 != (short *)0x0) {
          local_1f0[0] = (longlong)(int)*psVar19;
          local_1a0 = (longlong)((int)*psVar20 - (int)*psVar19);
          fVar2 = (fVar2 - (float)(ushort)psVar19[3]) /
                  (float)(longlong)(int)((uint)(ushort)psVar19[7] - (uint)(ushort)psVar19[3]);
          pfVar11[8] = ((float)local_1a0 * fVar2 + (float)local_1f0[0]) * 0.00390625;
          pfVar11[9] = ((float)(longlong)((int)psVar19[5] - (int)psVar19[1]) * fVar2 +
                       (float)(longlong)(int)psVar19[1]) * 0.00390625;
          sVar3 = psVar19[6];
          sVar5 = psVar19[2];
          pfVar11[0xb] = (float)dVar29;
          local_1e0 = (longlong)((int)sVar3 - (int)sVar5);
          pfVar11[0x10] = (float)((uint)pfVar11[0x10] | 4);
          pfVar11[10] = ((float)local_1e0 * fVar2 + (float)(longlong)(int)sVar5) * 0.00390625;
          FUN_82efc930();
          return;
        }
      }
      pfVar11[8] = (float)(longlong)*psVar20 * 0.00390625;
      pfVar11[9] = (float)(longlong)psVar20[1] * 0.00390625;
      lVar22 = (longlong)psVar20[2];
      local_1f0[0] = lVar22;
LAB_822463d4:
      pfVar11[0xb] = (float)dVar29;
      pfVar11[0x10] = (float)((uint)pfVar11[0x10] | 4);
      pfVar11[10] = (float)lVar22 * 0.00390625;
      FUN_82efc930();
      return;
    }
    pfVar11[8] = (float)dVar29;
    pfVar11[9] = (float)dVar29;
    pfVar11[10] = (float)dVar29;
    pfVar11[0xb] = (float)dVar29;
  }
LAB_82246414:
  FUN_82efc930();
  return;
}

