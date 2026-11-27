// rea decompile_all
// name: FUN_82e5b530
// address: 0x82e5b530
// body: available
// range: 0x82e5b530-0x82e5c793 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62109bd6809abf6b59ac4a535f3bf349d0a28f4992ec69a528b65b70299375fe
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e5b6c8 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e5bae0 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e5bb10 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e5bfac to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e5c110 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e5c3c8 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e5c69c to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e5c700 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e5c790 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/pending_action_owner_probe/seeds.tsv (sha256 efeb2dc18eec61b843d3c97ba071e6065cceeb97edfd62d844b5c7cd32334283: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e5b530(undefined8 param_1,undefined8 param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int *piVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  undefined4 *puVar15;
  int iVar16;
  undefined8 uVar9;
  int iVar17;
  int iVar18;
  int iVar19;
  undefined8 uVar10;
  undefined8 uVar11;
  char cVar23;
  undefined4 uVar20;
  longlong lVar12;
  ulonglong uVar13;
  int iVar21;
  int iVar22;
  undefined8 uVar14;
  undefined4 *puVar24;
  int *piVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  longlong local_3c0 [2];
  undefined4 local_3b0;
  undefined4 local_3ac;
  undefined4 local_3a8;
  ushort local_3a4;
  undefined2 uStack_3a2;
  undefined4 local_3a0;
  undefined4 local_39c;
  int local_398;
  undefined4 local_390;
  undefined4 local_38c;
  undefined4 local_388;
  undefined4 local_380;
  undefined4 local_37c;
  undefined4 local_378;
  ushort local_374;
  undefined2 uStack_372;
  undefined4 local_370;
  undefined4 local_36c;
  int local_368;
  undefined4 local_360;
  undefined4 local_35c;
  undefined4 local_358;
  undefined4 local_350;
  undefined4 local_34c;
  undefined4 local_348;
  undefined2 local_344;
  undefined2 uStack_342;
  undefined4 local_340;
  int local_338;
  undefined4 local_330;
  undefined4 local_32c;
  undefined4 local_328;
  undefined4 local_320;
  undefined4 local_31c;
  undefined4 local_318;
  undefined4 local_314;
  float local_310;
  undefined4 local_30c;
  undefined4 local_308;
  float local_304;
  undefined4 local_300;
  undefined4 local_2fc;
  undefined4 local_2f8;
  undefined4 local_2f4;
  undefined4 local_2f0;
  undefined4 local_2ec;
  undefined4 local_2e8;
  undefined4 local_2e4;
  undefined4 local_2e0;
  undefined4 local_2dc;
  undefined4 local_2d8;
  undefined4 local_2d4;
  undefined1 auStack_2d0 [80];
  undefined1 auStack_280 [80];
  undefined1 auStack_230 [80];
  undefined1 auStack_1e0 [80];
  undefined1 auStack_190 [80];
  undefined1 auStack_140 [80];
  undefined1 auStack_f0 [240];
  
  puVar15 = (undefined4 *)FUN_82efc8d4();
  *puVar15 = 0;
  puVar15[1] = 0;
  dVar28 = 0.0;
  puVar15[2] = 0;
  puVar15[4] = 0;
  puVar15[3] = 0xffffffff;
  puVar15[7] = 0;
  puVar15[5] = 0;
  puVar15[6] = 0;
  puVar15[8] = 8;
  puVar15[9] = 1;
  puVar15[10] = 0;
  puVar15[0xb] = 0xffffffff;
  puVar15[0xc] = 0;
  puVar15[0xd] = 0;
  puVar15[0xe] = 0;
  puVar15[0xf] = 0xffffffff;
  puVar15[0x10] = 0xffffffff;
  puVar15[0x11] = 0xffffffff;
  puVar15[0x12] = 0;
  puVar15[0x13] = 0;
  piVar5 = (int *)param_2;
  iVar16 = func_0x82ba4fe8(piVar5[1]);
  if (iVar16 == 0) {
    iVar16 = *(int *)(piVar5[1] + 0x6ee4);
    if (*(int *)(iVar16 + 0x334) == 2) {
      local_320 = *(undefined4 *)(iVar16 + 0x330);
    }
    else {
      local_320 = 0xffffffff;
    }
    local_310 = (float)dVar28;
    local_304 = (float)dVar28;
    local_31c = 2;
    local_318 = 0;
    local_314 = 0xffffffff;
    local_30c = 0;
    local_308 = 0;
    local_300 = 8;
    local_2fc = 1;
    local_2f8 = 0;
    local_2f4 = 0xffffffff;
    local_2f0 = 0;
    local_2ec = 0;
    local_2e8 = 0;
    local_2e4 = 0xffffffff;
    local_2e0 = 0xffffffff;
    local_2dc = 0xffffffff;
    local_2d8 = 0;
    local_2d4 = 0;
    iVar16 = func_0x822c1278(piVar5[1],&local_320);
    if (((iVar16 != 0) && (*(short *)(iVar16 + 4) == 0xd)) &&
       (dVar28 = (double)(**(code **)(**(int **)(piVar5[1] + 0x6ee4) + 0x30))
                                   (*(int **)(piVar5[1] + 0x6ee4),0x8a),
       dVar28 <= (double)*(float *)(*(int *)(piVar5[1] + 0x6ee4) + 0x30))) {
      uVar9 = (**(code **)(*piVar5 + 0x6c))(auStack_2d0,param_2,1);
      FUN_82efcac0(puVar15,uVar9,0x50);
      FUN_82efc924(puVar15);
      return;
    }
    goto LAB_82e5c780;
  }
  iVar17 = func_0x82c8be58();
  iVar18 = piVar5[1];
  FUN_82efcac0(auStack_280,(ulonglong)*(uint *)(iVar18 + 0x6ee4) + 0x330,0x50);
  iVar18 = func_0x822c1278(iVar18,auStack_280);
  iVar19 = func_0x82c88890(iVar17);
  uVar3 = *(uint *)(iVar16 + 0xb64);
  bVar8 = false;
  bVar7 = false;
  bVar6 = false;
  if (((iVar18 == 0) || (*(short *)(iVar18 + 4) != 4)) || (*(short *)(iVar18 + 8) != 0x16)) {
    if (uVar3 == 0) {
      iVar16 = piVar5[1];
      if (((*(int *)(iVar16 + 0x3078) != 0) &&
          (*(int *)(iVar16 + 0x3078) != *(int *)(iVar16 + 0x307c))) &&
         (*(int *)(iVar16 + 0x6c38) == 0)) {
        func_0x82b9cb50(local_3c0,iVar16,auStack_280,0,0);
        iVar16 = func_0x82c1e830(local_3c0);
        if (iVar16 == 0) {
          FUN_82efcac0(puVar15,(ulonglong)(uint)piVar5[1] + 0x6130,0x50);
        }
      }
      func_0x82c8a360(iVar17,0,0);
      *(undefined4 *)(piVar5[1] + 0x6ea0) = 1;
      *(undefined4 *)(iVar17 + 0x1a4) = 0;
      goto LAB_82e5c780;
    }
    if (uVar3 == 1) {
      if (*(int *)(iVar16 + 0xb90) != 0) {
        func_0x82c8a360(iVar17,1);
        uVar13 = func_0x82b9c8a8(piVar5[1],auStack_280);
        if ((uVar13 & 0xffffffff) != 0) {
          func_0x82c5ffc0(0x47efffffe0000000,piVar5[1],uVar13,2);
        }
      }
      iVar18 = (**(code **)(*(int *)piVar5[1] + 0xbc))();
      if ((iVar18 < 0) || (9 < iVar18)) {
        piVar25 = (int *)0x0;
      }
      else {
        piVar25 = *(int **)((iVar18 + 0x5f) * 4 + DAT_83574a08);
      }
      FUN_82efcac0(auStack_2d0,(ulonglong)(uint)piVar25[0x1bb9] + 0x330,0x50);
      iVar18 = func_0x822c1278(piVar25,auStack_2d0);
      iVar22 = func_0x82ba1090(piVar5[1]);
      bVar6 = bVar7;
      if (iVar22 == 1) {
LAB_82e5bc1c:
        bVar8 = true;
      }
      else if (iVar22 == 2) {
        if (*(int *)(piVar5[1] + 0x3214) != 0) goto LAB_82e5bc1c;
        bVar6 = true;
      }
      else if ((iVar18 != 0) &&
              ((*(short *)(iVar18 + 6) == 0x130 || (*(short *)(iVar18 + 4) == 0x15)))) {
        piVar5[0x19] = 0;
        param_3 = 0;
        func_0x82c5ce60(piVar5[1]);
      }
      if ((piVar5[0x18] == 0) && (((param_3 == 1 || (param_3 == 2)) || (param_3 == 3)))) {
        func_0x82b9ec58(piVar5[1]);
        piVar5[0x19] = 1;
      }
      if ((iVar19 == 0) || (iVar19 == 2)) {
        if (piVar5[0x19] != 0) {
          if ((iVar18 == 0) || ((*(short *)(iVar18 + 4) != 4 && (*(short *)(iVar18 + 4) != 0x195))))
          {
            iVar18 = 0;
          }
          else {
            iVar18 = 1;
          }
          if (iVar18 == 0) {
LAB_82e5bd68:
            if ((uint)LZCOUNT(iVar18) >> 5 == 0) goto LAB_82e5bdb8;
          }
          else {
            uVar1 = (uint)(*(float *)(iVar16 + 0x30) - *(float *)(iVar16 + 0xb88));
            uVar4 = (int)uVar1 >> 0x1f;
            uVar2 = (uint)(*(float *)(piVar25[0x1bb9] + 0x30) - *(float *)(piVar25[0x1bb9] + 0xb88))
            ;
            local_3c0[0] = (longlong)(int)uVar2;
            iVar22 = (uVar1 ^ uVar4) - uVar4;
            iVar19 = (uVar2 ^ (int)uVar2 >> 0x1f) - ((int)uVar2 >> 0x1f);
            if (iVar22 == iVar19) {
              iVar21 = func_0x82c8be58(piVar25);
              if (*(int *)(iVar21 + 0x140) == 0) {
                dVar26 = (double)func_0x82b96850(piVar5[1]);
                dVar27 = (double)func_0x82b96850(piVar25);
                if (dVar26 < dVar27) goto LAB_82e5bd50;
                *(undefined4 *)(iVar17 + 0x140) = 2;
              }
              else if (*(int *)(iVar21 + 0x140) == 2) {
LAB_82e5bd50:
                *(undefined4 *)(iVar17 + 0x140) = 1;
              }
              else {
                *(undefined4 *)(iVar17 + 0x140) = 2;
              }
            }
            if ((iVar19 <= iVar22) && (*(int *)(iVar17 + 0x140) != 2)) goto LAB_82e5bd68;
          }
          if (*(int *)(piVar5[1] + 0x6c38) == 0) {
            uVar9 = (**(code **)(*piVar25 + 0x20c))(auStack_230,piVar25);
            FUN_82efcac0(piVar25 + 0x1968,uVar9,0x50);
          }
          *(undefined4 *)(iVar17 + 0x20) = *(undefined4 *)(iVar16 + 0x30);
          piVar5[0x18] = 1;
        }
LAB_82e5bdb8:
        lVar12 = func_0x82b33760();
        iVar16 = func_0x82cce0f8(lVar12 + 0x80,0x15);
        if (iVar16 != 0) {
          if (*(int *)(piVar5[1] + 0x3994) == 0) {
            lVar12 = func_0x82b33760();
            iVar16 = func_0x82cce0f8(lVar12 + 0x80,0x12);
            if (iVar16 == 0) {
              lVar12 = func_0x82b33760();
              iVar16 = func_0x82cce0f8(lVar12 + 0x80,0x13);
              if (iVar16 == 0) {
                local_3c0[0] = CONCAT44((*(uint *)(piVar5[1] + 0x664) & 1) << 4 |
                                        local_3c0[0]._0_4_ & 0xffffffef,local_3c0[0]._4_4_);
                uVar9 = func_0x82b33760();
                func_0x82b39810(uVar9,local_3c0[0],10);
              }
            }
          }
          lVar12 = func_0x82b33760();
          func_0x82cce190(lVar12 + 0x80,0x15,0);
        }
      }
      else {
        piVar5[0x18] = piVar5[0x19];
      }
    }
    else if (2 < uVar3) {
      FUN_82efc924(puVar15);
      return;
    }
    if (piVar5[0x18] == 0) {
      if ((((uVar3 == 2) && (*(undefined4 *)(piVar5[1] + 0x6ea0) = 0, DAT_83574a68 != 0)) &&
          (iVar16 = *(int *)(piVar5[1] + 0x664), -1 < iVar16)) &&
         ((iVar16 < 2 && (iVar16 = *(int *)((iVar16 + 1) * 4 + DAT_83574a68), iVar16 != 0)))) {
        *(undefined4 *)(iVar16 + 0x3b6c) = 1;
        FUN_82efc924(puVar15);
        return;
      }
      goto LAB_82e5c780;
    }
    iVar16 = (**(code **)(*(int *)piVar5[1] + 0xbc))();
    if ((iVar16 < 0) || (9 < iVar16)) {
      iVar16 = 0;
    }
    else {
      iVar16 = *(int *)((iVar16 + 0x5f) * 4 + DAT_83574a08);
    }
    piVar5[0x19] = 0;
    FUN_82efcac0(auStack_2d0,(ulonglong)*(uint *)(piVar5[1] + 0x6ee4) + 0x330,0x50);
    FUN_82efcac0(iVar17 + 0x4c,auStack_2d0,0x50);
    func_0x82c5ce60(piVar5[1]);
    func_0x828d5820(piVar5[1],0x1b);
    if (iVar16 != 0) {
      func_0x828d5820(iVar16,0x1b);
    }
    iVar18 = func_0x82ba1090(piVar5[1]);
    if (iVar18 == 1) {
LAB_82e5bf14:
      bVar7 = true;
    }
    else {
      bVar7 = bVar8;
      if (iVar18 == 2) {
        if (*(int *)(piVar5[1] + 0x3214) == 0) goto LAB_82e5bf20;
        goto LAB_82e5bf14;
      }
    }
    if (bVar6) {
LAB_82e5bf20:
      func_0x82e3aa68(param_2,0);
      piVar5[0x18] = 0;
      iVar16 = func_0x82c88a98(iVar17);
      if (iVar16 == 0) {
        func_0x82e57b70(piVar5[1],0);
      }
      uVar20 = *(undefined4 *)(iVar17 + 0x14c);
      uVar9 = func_0x82c88898(iVar17);
      uVar10 = func_0x82c888a8(iVar17);
      uVar11 = func_0x82c888b8(iVar17);
      uVar9 = func_0x82c8ad30(auStack_140,piVar5[1],uVar11,uVar10,uVar9,uVar20);
      FUN_82efcac0(puVar15,uVar9,0x50);
      FUN_82efc924(puVar15);
      return;
    }
    if (!bVar7) {
      func_0x82e3aa68(param_2,0);
      piVar5[0x18] = 0;
      if (((iVar16 != 0) && (iVar18 = func_0x82c888b8(iVar17), uVar20 = DAT_8344ac80, iVar18 == 0xf)
          ) && (*(int *)(iVar17 + 0x30) != 0)) {
        uVar9 = (**(code **)(*(int *)piVar5[1] + 0xbc))();
        func_0x82b6eff8(uVar20,uVar9);
        func_0x82b7fe00(auStack_2d0,puVar15,0x2bc0);
        uVar20 = func_0x82c88338(piVar5[1]);
        puVar15[6] = uVar20;
        iVar18 = piVar5[1];
        *(undefined4 *)(iVar18 + 0x5468) = 0;
        *(undefined4 *)(iVar18 + 0x546c) = 0;
        *(undefined4 *)(iVar18 + 0x5470) = 0;
        *(undefined4 *)(iVar18 + 0x5478) = 0;
        *(undefined4 *)(iVar18 + 0x5480) = 0xffffffff;
        *(undefined4 *)(iVar18 + 0x54c4) = 0xffffffff;
        *(undefined4 *)(iVar18 + 0x54cc) = 0;
        *(undefined4 *)(iVar18 + 0x54d4) = 0xffffffff;
        *(float *)(iVar18 + 0x5518) = (float)dVar28;
        *(undefined4 *)(iVar18 + 0x5524) = 0xbf800000;
        *(undefined4 *)(iVar18 + 0x551c) = 0xffffffff;
        *(undefined4 *)(iVar18 + 0x5520) = 0;
        *(undefined4 *)(piVar5[1] + 0x5468) = 1;
        *(undefined4 *)(iVar16 + 0x5468) = 0;
        *(undefined4 *)(iVar16 + 0x546c) = 0;
        *(undefined4 *)(iVar16 + 0x5470) = 0;
        *(undefined4 *)(iVar16 + 0x5478) = 0;
        *(undefined4 *)(iVar16 + 0x5480) = 0xffffffff;
        *(undefined4 *)(iVar16 + 0x54c4) = 0xffffffff;
        *(undefined4 *)(iVar16 + 0x54cc) = 0;
        *(undefined4 *)(iVar16 + 0x54d4) = 0xffffffff;
        *(float *)(iVar16 + 0x5518) = (float)dVar28;
        *(undefined4 *)(iVar16 + 0x5524) = 0xbf800000;
        *(undefined4 *)(iVar16 + 0x551c) = 0xffffffff;
        *(undefined4 *)(iVar16 + 0x5520) = 0;
        *(undefined4 *)(iVar16 + 0x5468) = 2;
        piVar5[0x21] = 0;
        piVar5[0x23] = -1;
        func_0x82c8be58(piVar5[1]);
        func_0x82c8a7d0();
        func_0x82c5ce60(piVar5[1]);
        iVar16 = DAT_8344ac98;
        if (DAT_8344ac98 != 0) {
          func_0x82b942d8(DAT_8344ac98,*(undefined4 *)(piVar5[1] + 0x664));
          iVar18 = func_0x82b9f300(piVar5[1]);
          if (((iVar18 != 0) && (*(int *)(iVar18 + 0x14) != 0)) &&
             ((*(uint *)(*(int *)(iVar18 + 0x14) + 0x1c) & 0x100) != 0)) {
            func_0x82b88300(DAT_8344ac98,*(undefined4 *)(piVar5[1] + 0x664));
          }
          iVar17 = DAT_835329a0;
          if (DAT_835329a0 != 0) {
            puVar24 = &local_3a8;
            local_3a8 = 0;
            lVar12 = 8;
            do {
              puVar24 = puVar24 + 1;
              *puVar24 = 0;
              lVar12 = lVar12 + -1;
            } while (lVar12 != 0);
            local_3b0 = 0x10;
            local_3ac = *(undefined4 *)(piVar5[1] + 0x664);
            if ((iVar18 != 0) && (*(undefined4 **)(iVar18 + 0x14) != (undefined4 *)0x0)) {
              local_3a8 = **(undefined4 **)(iVar18 + 0x14);
            }
            local_3a4 = 0;
            uStack_3a2 = 0;
            local_3a0 = 0;
            local_398 = 0;
            local_390 = 0;
            local_38c = 0;
            local_388 = 0;
            if ((iVar18 != 0) && (*(int *)(iVar18 + 0x14) != 0)) {
              local_398 = (*(uint *)(*(int *)(iVar18 + 0x14) + 0x1c) & 0x100) << 0x17;
            }
            local_39c = 1;
            iVar18 = func_0x82c8be58();
            if (*(int *)(iVar18 + 0x138) == 1) {
              local_3a4 = 1;
            }
            else {
              local_3a4 = -(ushort)(*(int *)(iVar18 + 0x138) != 0) & local_3a4;
            }
            uStack_3a2 = func_0x82c888b8();
            func_0x82d53c70(iVar17,&local_3b0);
          }
          uVar9 = (**(code **)(*(int *)piVar5[1] + 0xbc))();
          func_0x82e39268(iVar16,uVar9);
        }
        uVar9 = func_0x82b9c8a8(piVar5[1],(ulonglong)*(uint *)(piVar5[1] + 0x6ee4) + 0x330);
        uVar9 = func_0x82ccf5d8(uVar9,*(undefined4 *)(piVar5[1] + 0x664));
        uVar10 = func_0x82b33760();
        func_0x82b39270(uVar10,uVar9);
        FUN_82efc924(puVar15);
        return;
      }
      uVar10 = 5;
      uVar9 = func_0x82c88898(iVar17);
      iVar18 = 0;
      bVar6 = true;
      if ((*(int *)(iVar17 + 0x14c) == 0) || (*(int *)(*(int *)(iVar17 + 0x14c) + 8) != 0)) {
        if (*(int *)(iVar17 + 0x1a4) == 0) {
          iVar18 = *(int *)(iVar17 + 0x138);
          if (iVar18 == 0) goto LAB_82e5c41c;
          if (iVar18 == 1) goto LAB_82e5c498;
          goto LAB_82e5c420;
        }
        iVar18 = 1;
LAB_82e5c498:
        uVar9 = 5;
        uVar10 = 3;
        lVar12 = func_0x82c8be58(piVar5[1]);
        iVar22 = func_0x82b994e8(piVar5[1],lVar12 + 0x154);
        iVar19 = DAT_835329a0;
        if (DAT_835329a0 != 0) {
          puVar24 = &local_348;
          local_348 = 0;
          lVar12 = 8;
          do {
            puVar24 = puVar24 + 1;
            *puVar24 = 0;
            lVar12 = lVar12 + -1;
          } while (lVar12 != 0);
          local_350 = 0xe;
          local_34c = *(undefined4 *)(piVar5[1] + 0x664);
          if ((iVar22 != 0) && (*(undefined4 **)(iVar22 + 0x14) != (undefined4 *)0x0)) {
            local_348 = **(undefined4 **)(iVar22 + 0x14);
          }
          local_344 = 0;
          uStack_342 = 0;
          local_340 = 0;
          local_338 = 0;
          local_330 = 0;
          local_32c = 0;
          local_328 = 0;
          if ((iVar22 != 0) && (*(int *)(iVar22 + 0x14) != 0)) {
            local_338 = (*(uint *)(*(int *)(iVar22 + 0x14) + 0x1c) & 0x100) << 0x17;
          }
          func_0x82d53c70(iVar19,&local_350);
        }
        *(undefined4 *)(piVar5[1] + 0x514c) = 0x1c;
        if (iVar16 != 0) {
          *(undefined4 *)(iVar16 + 0x514c) = 0x1c;
        }
        func_0x827d8ea0((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848);
        lVar12 = func_0x82b33760();
        iVar16 = func_0x82cce0f8(lVar12 + 0x80,0x12);
        if (iVar16 == 0) {
          lVar12 = func_0x82b33760();
          iVar16 = func_0x82cce0f8(lVar12 + 0x80,0x13);
          if (iVar16 == 0) {
            uVar11 = func_0x82b9c8a8(piVar5[1],(ulonglong)*(uint *)(piVar5[1] + 0x6ee4) + 0x330);
            uVar11 = func_0x82ccf5d8(uVar11,*(undefined4 *)(piVar5[1] + 0x664));
            uVar14 = func_0x82b33760();
            func_0x82b398b8(uVar14,uVar11,10);
          }
        }
        uVar20 = *(undefined4 *)(piVar5[1] + 0x664);
        lVar12 = func_0x82b33760();
        func_0x82cce168(lVar12 + 0x80,5,(char)uVar20);
LAB_82e5c614:
        uVar20 = *(undefined4 *)(iVar17 + 0x14c);
        uVar11 = func_0x82c888a8(iVar17);
        uVar9 = func_0x82c8aa68(auStack_f0,piVar5[1],uVar11,uVar9,uVar20);
      }
      else {
LAB_82e5c41c:
        bVar6 = false;
LAB_82e5c420:
        uVar20 = *(undefined4 *)(piVar5[1] + 0x664);
        lVar12 = func_0x82b33760();
        func_0x82cce168(lVar12 + 0x80,5,(char)uVar20);
        if ((iVar18 != 0) || (bVar6)) goto LAB_82e5c614;
        uVar20 = *(undefined4 *)(iVar17 + 0x14c);
        uVar9 = func_0x82c88898(iVar17);
        uVar11 = func_0x82c888a8(iVar17);
        uVar14 = func_0x82c888b8(iVar17);
        uVar9 = func_0x82c8ad30(auStack_190,piVar5[1],uVar14,uVar11,uVar9,uVar20);
      }
      FUN_82efcac0(puVar15,uVar9,0x50);
      cVar23 = func_0x82904660(puVar15);
      if (((cVar23 != '\0') && (func_0x82c88a18(iVar17,uVar10), iVar18 == 0)) &&
         (iVar16 = func_0x82c88a98(iVar17), iVar16 == 0)) {
        func_0x82e57b70(piVar5[1],0);
        FUN_82efc924(puVar15);
        return;
      }
      goto LAB_82e5c780;
    }
    func_0x82e3aa68(param_2,0);
    piVar5[0x18] = 0;
    iVar19 = func_0x82c88a98(iVar17);
    if (iVar19 == 0) {
      func_0x82e57b70(piVar5[1],0);
    }
    if (*(int *)(iVar17 + 0xb4) == 0) {
      if (bVar8) {
        uVar9 = 9;
        if (-1 < (longlong)((ulonglong)*(uint *)(iVar17 + 4) - (ulonglong)*(uint *)(iVar17 + 8))) {
          if (iVar18 == 2) {
            if ((*(int *)(piVar5[1] + 0x3214) + 1U & 3) < 2) {
              uVar9 = 0x11;
            }
            else {
              uVar9 = 0x12;
            }
          }
          else {
            uVar9 = 10;
          }
        }
        goto LAB_82e5c048;
      }
    }
    else {
      uVar9 = 9;
LAB_82e5c048:
      func_0x82c888c0(iVar17,uVar9);
    }
    uVar20 = *(undefined4 *)(iVar17 + 0x14c);
    uVar9 = func_0x82c88898(iVar17);
    uVar10 = func_0x82c888a8(iVar17);
    uVar11 = func_0x82c888b8(iVar17);
    uVar9 = func_0x82c8ad30(auStack_1e0,piVar5[1],uVar11,uVar10,uVar9,uVar20);
    FUN_82efcac0(puVar15,uVar9,0x50);
    iVar18 = func_0x822c1278(piVar5[1],puVar15);
    if ((iVar18 != 0) && (*(short *)(iVar18 + 10) == 400)) {
      if ((iVar16 != 0) && (cVar23 = func_0x82904660(iVar16 + 0x5a24), cVar23 != '\0')) {
        func_0x82baa568(iVar16,0xb,0);
      }
      *(undefined4 *)(piVar5[1] + 0x39c8) = 1;
      if (iVar16 != 0) {
        *(undefined4 *)(iVar16 + 0x39c8) = 1;
        FUN_82efc924(puVar15);
        return;
      }
    }
    goto LAB_82e5c780;
  }
  func_0x82e3aa68(param_2,0);
  if (*(int *)(iVar17 + 0x120) == 4) {
    uVar20 = *(undefined4 *)(iVar17 + 0x14c);
    uVar9 = func_0x82c88898(iVar17);
    uVar10 = func_0x82c888a8(iVar17);
    uVar9 = func_0x82c8aa68(auStack_230,piVar5[1],uVar10,uVar9,uVar20);
LAB_82e5b7c8:
    FUN_82efcac0(puVar15,uVar9,0x50);
    cVar23 = func_0x82904660(puVar15);
    if (cVar23 != '\0') {
      func_0x82c88a18(iVar17,6);
    }
  }
  else if (*(int *)(iVar17 + 0x120) == 5) {
    uVar20 = *(undefined4 *)(iVar17 + 0x14c);
    uVar9 = func_0x82c88898(iVar17);
    uVar10 = func_0x82c888a8(iVar17);
    uVar11 = func_0x82c888b8(iVar17);
    uVar9 = func_0x82c8ad30(auStack_2d0,piVar5[1],uVar11,uVar10,uVar9,uVar20);
    goto LAB_82e5b7c8;
  }
  if (*(int *)(iVar17 + 0x120) == 6) {
    iVar16 = func_0x82c88a98(iVar17);
    if (iVar16 == 0) {
      func_0x82e57b70(piVar5[1],0);
    }
    iVar16 = func_0x82c888b8(iVar17);
    uVar20 = DAT_8344ac80;
    if (iVar16 == 0xf) {
      uVar9 = (**(code **)(*(int *)piVar5[1] + 0xbc))();
      func_0x82b6eff8(uVar20,uVar9);
      iVar16 = (**(code **)(*(int *)piVar5[1] + 0xbc))();
      if ((iVar16 < 0) || (9 < iVar16)) {
        iVar16 = 0;
      }
      else {
        iVar16 = *(int *)((iVar16 + 0x5f) * 4 + DAT_83574a08);
      }
      func_0x82b7fe00(auStack_230,puVar15,0x2bc0);
      uVar20 = func_0x82c88338(piVar5[1]);
      puVar15[6] = uVar20;
      iVar18 = piVar5[1];
      *(undefined4 *)(iVar18 + 0x5468) = 0;
      *(undefined4 *)(iVar18 + 0x546c) = 0;
      *(undefined4 *)(iVar18 + 0x5470) = 0;
      *(undefined4 *)(iVar18 + 0x5478) = 0;
      *(undefined4 *)(iVar18 + 0x5480) = 0xffffffff;
      *(undefined4 *)(iVar18 + 0x54c4) = 0xffffffff;
      *(undefined4 *)(iVar18 + 0x54cc) = 0;
      *(undefined4 *)(iVar18 + 0x54d4) = 0xffffffff;
      *(float *)(iVar18 + 0x5518) = (float)dVar28;
      *(undefined4 *)(iVar18 + 0x5524) = 0xbf800000;
      *(undefined4 *)(iVar18 + 0x551c) = 0xffffffff;
      *(undefined4 *)(iVar18 + 0x5520) = 0;
      *(undefined4 *)(piVar5[1] + 0x5468) = 1;
      *(undefined4 *)(iVar16 + 0x5468) = 0;
      *(undefined4 *)(iVar16 + 0x546c) = 0;
      *(undefined4 *)(iVar16 + 0x5470) = 0;
      *(undefined4 *)(iVar16 + 0x5478) = 0;
      *(undefined4 *)(iVar16 + 0x5480) = 0xffffffff;
      *(undefined4 *)(iVar16 + 0x54c4) = 0xffffffff;
      *(undefined4 *)(iVar16 + 0x54cc) = 0;
      *(undefined4 *)(iVar16 + 0x54d4) = 0xffffffff;
      *(float *)(iVar16 + 0x5518) = (float)dVar28;
      *(undefined4 *)(iVar16 + 0x5524) = 0xbf800000;
      *(undefined4 *)(iVar16 + 0x551c) = 0xffffffff;
      *(undefined4 *)(iVar16 + 0x5520) = 0;
      *(undefined4 *)(iVar16 + 0x5468) = 2;
      piVar5[0x21] = 0;
      piVar5[0x23] = -1;
      func_0x82c8be58(piVar5[1]);
      func_0x82c8a7d0();
      func_0x82c5ce60(piVar5[1]);
      iVar16 = DAT_8344ac98;
      if (DAT_8344ac98 != 0) {
        func_0x82b942d8(DAT_8344ac98,*(undefined4 *)(piVar5[1] + 0x664));
        lVar12 = func_0x82c8be58(piVar5[1]);
        iVar18 = func_0x82b994e8(piVar5[1],lVar12 + 0x154);
        if (((iVar18 != 0) && (*(int *)(iVar18 + 0x14) != 0)) &&
           ((*(uint *)(*(int *)(iVar18 + 0x14) + 0x1c) & 0x100) != 0)) {
          func_0x82b88300(DAT_8344ac98,*(undefined4 *)(piVar5[1] + 0x664));
        }
        iVar17 = DAT_835329a0;
        if (DAT_835329a0 != 0) {
          puVar24 = &local_378;
          local_378 = 0;
          lVar12 = 8;
          do {
            puVar24 = puVar24 + 1;
            *puVar24 = 0;
            lVar12 = lVar12 + -1;
          } while (lVar12 != 0);
          local_380 = 0x10;
          local_37c = *(undefined4 *)(piVar5[1] + 0x664);
          if ((iVar18 != 0) && (*(undefined4 **)(iVar18 + 0x14) != (undefined4 *)0x0)) {
            local_378 = **(undefined4 **)(iVar18 + 0x14);
          }
          local_374 = 0;
          uStack_372 = 0;
          local_370 = 0;
          local_368 = 0;
          local_360 = 0;
          local_35c = 0;
          local_358 = 0;
          if ((iVar18 != 0) && (*(int *)(iVar18 + 0x14) != 0)) {
            local_368 = (*(uint *)(*(int *)(iVar18 + 0x14) + 0x1c) & 0x100) << 0x17;
          }
          local_36c = 1;
          iVar18 = func_0x82c8be58();
          if (*(int *)(iVar18 + 0x138) == 1) {
            local_374 = 1;
          }
          else {
            local_374 = -(ushort)(*(int *)(iVar18 + 0x138) != 0) & local_374;
          }
          uStack_372 = func_0x82c888b8();
          func_0x82d53c70(iVar17,&local_380);
        }
        uVar9 = (**(code **)(*(int *)piVar5[1] + 0xbc))();
        func_0x82e39268(iVar16,uVar9);
        FUN_82efc924(puVar15);
        return;
      }
    }
  }
LAB_82e5c780:
  FUN_82efc924(puVar15);
  return;
}

