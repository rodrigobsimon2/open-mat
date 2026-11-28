// rea decompile_all
// name: FUN_827e57d0
// address: 0x827e57d0
// body: available
// range: 0x827e57d0-0x827e614b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2021ddcb1ba7334a4c95735a2102f992ea40bd6731985c4c3614df5c415f1971
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x827e6148 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_parts_probe/seeds.tsv (sha256 bdf4c5a01afd0f0fc05821bc23537849a0aa81536a01066a1cfdb736fe8d7a76: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827e57d0(void)

{
  float fVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar5;
  int iVar6;
  undefined8 uVar4;
  int iVar7;
  uint *puVar8;
  int iVar9;
  int iVar10;
  float *pfVar11;
  undefined4 *puVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  uint uVar17;
  undefined8 *puVar18;
  int iVar19;
  int iVar20;
  int iVar21;
  longlong lVar22;
  ulonglong uVar23;
  undefined4 *puVar24;
  longlong lVar25;
  uint *puVar26;
  longlong lVar27;
  longlong lVar28;
  undefined1 *puVar29;
  int *piVar30;
  longlong lVar31;
  double dVar32;
  undefined4 local_370;
  undefined *local_36c;
  float local_360;
  float fStack_35c;
  float local_358;
  float local_354;
  ulonglong local_350;
  undefined4 local_348;
  ulonglong local_340;
  undefined4 uStack_334;
  uint local_330 [8];
  ulonglong local_310;
  undefined8 uStack_308;
  uint uStack_2fc;
  int local_2f8 [22];
  undefined1 auStack_2a0 [672];
  
  iVar5 = FUN_82efc8d0();
  if (*(int *)(iVar5 + 0x21c) == -1) goto LAB_827e6140;
  local_348 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  puVar18 = &uStack_308;
  lVar31 = 0xc;
  do {
    puVar18 = puVar18 + 1;
    *puVar18 = 0;
    lVar31 = lVar31 + -1;
  } while (lVar31 != 0);
  iVar6 = func_0x8279d3b0();
  func_0x8279c6c8();
  func_0x8279c748(1);
  uVar4 = func_0x82b29548(DAT_8344a8a8,*(undefined4 *)(iVar5 + 0x21c));
  func_0x827a8198(local_330,uVar4,0);
  local_370 = "shirt";
  local_36c = &DAT_820042f4;
  uVar4 = func_0x827a7e90(local_330,0);
  iVar7 = func_0x827a4b28(uVar4,0,0,0);
  iVar9 = *(int *)(iVar7 + 4);
  iVar10 = 0;
  if (0 < iVar9) {
    lVar31 = 0;
    puVar29 = auStack_2a0;
    do {
      func_0x8279fe68(puVar29,0x20,lVar31 + (ulonglong)*(uint *)(iVar7 + 8));
      iVar10 = iVar10 + 1;
      lVar31 = lVar31 + 0x44;
      puVar29 = puVar29 + 0x20;
      iVar9 = *(int *)(iVar7 + 4);
    } while (iVar10 < iVar9);
  }
  puVar26 = &uStack_2fc;
  puVar24 = &local_370;
  piVar30 = (int *)(iVar5 + 0x220);
  lVar31 = 2;
  do {
    lVar22 = 0;
    uVar2 = *puVar24;
    *piVar30 = 0;
    do {
      func_0x827a0878(&local_360,0x10,0xffffffff820f2748,uVar2,lVar22);
      uVar4 = func_0x82c67238(local_330,&local_360);
      puVar8 = (uint *)func_0x827a4b28(uVar4,0,0,0);
      uVar17 = puVar8[1];
      uVar3 = *puVar8;
      lVar28 = (ulonglong)uVar17 * 0x44;
      *puVar26 = uVar17;
      puVar26[-1] = uVar3;
      if (0x3c3c3c3 < (ulonglong)uVar17) {
        lVar28 = -1;
      }
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        lVar28 = func_0x8279dd90((lVar28 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        lVar28 = func_0x8279cf88(lVar28);
      }
      puVar26[1] = (uint)lVar28;
      if (0 < (int)*puVar26) {
        uVar23 = (ulonglong)*puVar26;
        lVar25 = 0;
        do {
          lVar27 = 0;
          if (0 < iVar9) {
            puVar29 = auStack_2a0;
            do {
              iVar7 = func_0x827a0230((ulonglong)puVar8[2] + lVar25,puVar29);
              if (iVar7 == 0) {
                FUN_82efcac0(lVar27 * 0x44 + lVar28,(ulonglong)puVar8[2] + lVar25,0x44);
                break;
              }
              lVar27 = lVar27 + 1;
              puVar29 = puVar29 + 0x20;
            } while ((int)lVar27 < iVar9);
          }
          uVar23 = uVar23 - 1;
          lVar25 = lVar25 + 0x44;
        } while (uVar23 != 0);
      }
      func_0x827a7c18(local_330,&local_360);
      if (*piVar30 == 0) {
        iVar7 = func_0x827a7c18(local_330,&local_360);
        *piVar30 = iVar7;
      }
      lVar22 = lVar22 + 1;
      puVar26 = puVar26 + 3;
    } while ((int)lVar22 < 4);
    lVar31 = lVar31 + -1;
    puVar24 = puVar24 + 1;
    piVar30 = piVar30 + 1;
  } while (lVar31 != 0);
  func_0x82b294d0(DAT_8344a8a8,*(undefined4 *)(iVar5 + 0x21c));
  *(undefined4 *)(iVar5 + 0x21c) = 0xffffffff;
  func_0x827a8250(local_330);
  if (iVar6 == 0) {
    if (iVar6 == 0) {
      uVar4 = 1;
      goto LAB_827e5a80;
    }
  }
  else {
    uVar4 = 0;
LAB_827e5a80:
    func_0x8279c748(uVar4);
  }
  iVar9 = func_0x8279d3b0();
  func_0x8279c6c8();
  func_0x8279c748(1);
  puVar26 = &uStack_2fc;
  iVar7 = 0;
  iVar6 = 0;
  dVar32 = 0.25;
  do {
    uVar17 = *puVar26;
    uVar23 = (ulonglong)uVar17;
    uVar3 = puVar26[-1];
    piVar30 = (int *)((int)local_330 + iVar7 + 4);
    lVar31 = uVar23 * 0x44;
    *(uint *)((int)local_330 + iVar7 + 4) = uVar17;
    *(uint *)((int)local_330 + iVar7) = uVar3;
    if (0x3c3c3c3 < uVar23) {
      lVar31 = -1;
    }
    iVar10 = func_0x8279d3b0();
    if (iVar10 == 0) {
      iVar10 = func_0x8279dd90((lVar31 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar10 = func_0x8279cf88(lVar31);
    }
    *(int *)((int)local_330 + iVar7 + 8) = iVar10;
    FUN_82efca20(iVar10,0,uVar23 * 0x44);
    iVar13 = 0;
    do {
      iVar15 = 0;
      if (0 < (int)uVar17) {
        iVar20 = *piVar30;
        iVar16 = 0;
        iVar14 = local_2f8[(iVar6 + iVar13) * 3];
        do {
          iVar19 = iVar16 + iVar10;
          iVar21 = iVar14 + iVar16;
          puVar12 = (undefined4 *)(iVar19 + -4);
          puVar24 = (undefined4 *)(iVar21 + -4);
          lVar31 = 8;
          do {
            puVar24 = puVar24 + 1;
            puVar12 = puVar12 + 1;
            *puVar12 = *puVar24;
            lVar31 = lVar31 + -1;
          } while (lVar31 != 0);
          iVar15 = iVar15 + 1;
          iVar16 = iVar16 + 0x44;
          *(float *)(iVar19 + 0x20) = *(float *)(iVar21 + 0x20) + *(float *)(iVar19 + 0x20);
          *(float *)(iVar19 + 0x24) = *(float *)(iVar21 + 0x24) + *(float *)(iVar19 + 0x24);
          *(float *)(iVar19 + 0x28) = *(float *)(iVar21 + 0x28) + *(float *)(iVar19 + 0x28);
          *(float *)(iVar19 + 0x2c) = *(float *)(iVar21 + 0x2c) + *(float *)(iVar19 + 0x2c);
          *(float *)(iVar19 + 0x30) = *(float *)(iVar21 + 0x30) + *(float *)(iVar19 + 0x30);
          *(float *)(iVar19 + 0x34) = *(float *)(iVar21 + 0x34) + *(float *)(iVar19 + 0x34);
          *(float *)(iVar19 + 0x38) = *(float *)(iVar21 + 0x38) + *(float *)(iVar19 + 0x38);
          *(float *)(iVar19 + 0x3c) = *(float *)(iVar21 + 0x3c) + *(float *)(iVar19 + 0x3c);
          *(float *)(iVar19 + 0x40) = *(float *)(iVar21 + 0x40) + *(float *)(iVar19 + 0x40);
        } while (iVar15 < iVar20);
      }
      iVar13 = iVar13 + 1;
    } while (iVar13 < 4);
    iVar10 = 0;
    if (0 < (int)uVar17) {
      iVar13 = *piVar30;
      iVar15 = 0;
      do {
        iVar10 = iVar10 + 1;
        iVar20 = *(int *)((int)local_330 + iVar7 + 8) + iVar15;
        iVar15 = iVar15 + 0x44;
        *(float *)(iVar20 + 0x20) = (float)((double)*(float *)(iVar20 + 0x20) * dVar32);
        *(float *)(iVar20 + 0x24) = (float)((double)*(float *)(iVar20 + 0x24) * dVar32);
        *(float *)(iVar20 + 0x28) = (float)((double)*(float *)(iVar20 + 0x28) * dVar32);
        *(float *)(iVar20 + 0x2c) = (float)((double)*(float *)(iVar20 + 0x2c) * dVar32);
        *(float *)(iVar20 + 0x30) = (float)((double)*(float *)(iVar20 + 0x30) * dVar32);
        *(float *)(iVar20 + 0x34) = (float)((double)*(float *)(iVar20 + 0x34) * dVar32);
        *(float *)(iVar20 + 0x38) = (float)((double)*(float *)(iVar20 + 0x38) * dVar32);
        *(float *)(iVar20 + 0x3c) = (float)((double)*(float *)(iVar20 + 0x3c) * dVar32);
        *(float *)(iVar20 + 0x40) = (float)((double)*(float *)(iVar20 + 0x40) * dVar32);
      } while (iVar10 < iVar13);
    }
    iVar6 = iVar6 + 4;
    puVar26 = puVar26 + 0xc;
    iVar7 = iVar7 + 0xc;
  } while (iVar6 < 8);
  if (iVar9 == 0) {
    if (iVar9 == 0) {
      uVar4 = 1;
      goto LAB_827e5ce0;
    }
  }
  else {
    uVar4 = 0;
LAB_827e5ce0:
    func_0x8279c748(uVar4);
  }
  iVar6 = 0;
  iVar9 = 0;
  do {
    iVar10 = 0;
    iVar7 = *(int *)((int)local_330 + iVar9 + 4);
    do {
      iVar13 = 0;
      if (0 < iVar7) {
        iVar15 = *(int *)((int)local_330 + iVar9 + 4);
        iVar14 = 0;
        iVar20 = local_2f8[(iVar6 + iVar10) * 3];
        do {
          iVar21 = iVar20 + iVar14;
          iVar13 = iVar13 + 1;
          iVar16 = *(int *)((int)local_330 + iVar9 + 8) + iVar14;
          iVar14 = iVar14 + 0x44;
          *(float *)(iVar21 + 0x20) = *(float *)(iVar21 + 0x20) - *(float *)(iVar16 + 0x20);
          *(float *)(iVar21 + 0x24) = *(float *)(iVar21 + 0x24) - *(float *)(iVar16 + 0x24);
          *(float *)(iVar21 + 0x28) = *(float *)(iVar21 + 0x28) - *(float *)(iVar16 + 0x28);
          *(float *)(iVar21 + 0x2c) = *(float *)(iVar21 + 0x2c) - *(float *)(iVar16 + 0x2c);
          *(float *)(iVar21 + 0x30) = *(float *)(iVar21 + 0x30) - *(float *)(iVar16 + 0x30);
          *(float *)(iVar21 + 0x34) = *(float *)(iVar21 + 0x34) - *(float *)(iVar16 + 0x34);
          *(float *)(iVar21 + 0x38) = *(float *)(iVar21 + 0x38) - *(float *)(iVar16 + 0x38);
          *(float *)(iVar21 + 0x3c) = *(float *)(iVar21 + 0x3c) - *(float *)(iVar16 + 0x3c);
          *(float *)(iVar21 + 0x40) = *(float *)(iVar21 + 0x40) - *(float *)(iVar16 + 0x40);
        } while (iVar13 < iVar15);
      }
      iVar10 = iVar10 + 1;
    } while (iVar10 < 4);
    iVar9 = iVar9 + 0xc;
    iVar6 = iVar6 + 4;
  } while (iVar9 < 0x18);
  puVar26 = local_330 + 1;
  lVar31 = 2;
  piVar30 = (int *)(iVar5 + 0x230);
  do {
    uVar17 = *puVar26;
    piVar30[-2] = puVar26[-1];
    piVar30[-1] = uVar17;
    if (*piVar30 != 0) {
      func_0x8279dfd0(*piVar30,2);
    }
    *piVar30 = 0;
    lVar22 = (ulonglong)(uint)piVar30[-1] * 0x44;
    if (0x3c3c3c3 < (ulonglong)(uint)piVar30[-1]) {
      lVar22 = -1;
    }
    iVar9 = func_0x8279d3b0();
    if (iVar9 == 0) {
      uVar4 = func_0x8279dd90((lVar22 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar4 = func_0x8279cf88(lVar22);
    }
    *piVar30 = (int)uVar4;
    FUN_82efca20(uVar4,0,(ulonglong)(uint)piVar30[-1] * 0x44);
    lVar31 = lVar31 + -1;
    puVar26 = puVar26 + 3;
    piVar30 = piVar30 + 3;
  } while (lVar31 != 0);
  local_350 = (ulonglong)*(byte *)(*(int *)(iVar5 + 0xe8) + 0x178);
  local_340 = (ulonglong)*(byte *)(*(int *)(iVar5 + 0xe8) + 0x177);
  func_0x827eb5b8((double)local_340,(double)local_350,&local_370);
  local_310 = (ulonglong)(byte)local_370;
  local_350 = (ulonglong)local_370._2_1_;
  iVar9 = 0;
  puVar26 = local_330 + 2;
  puVar8 = (uint *)(iVar5 + 0x22c);
  local_340 = (ulonglong)local_370._1_1_;
  local_354 = (float)local_310 * 0.01;
  local_358 = (float)local_350 * 0.01;
  _local_360 = CONCAT44((float)((uint)local_370 >> 0x18) * 0.01,(float)local_340 * 0.01);
  do {
    FUN_82efcac0(puVar8[1],*puVar26,(ulonglong)*puVar8 * 0x44);
    uVar17 = *puVar8;
    iVar5 = 0;
    pfVar11 = &local_360;
    do {
      iVar6 = 0;
      if (0 < (int)uVar17) {
        fVar1 = *pfVar11;
        iVar10 = 0;
        iVar7 = local_2f8[(iVar9 + iVar5) * 3];
        do {
          iVar13 = iVar7 + iVar10;
          iVar6 = iVar6 + 1;
          *(float *)(iVar10 + puVar8[1] + 0x20) =
               *(float *)(iVar13 + 0x20) * fVar1 + *(float *)(iVar10 + puVar8[1] + 0x20);
          *(float *)(iVar10 + puVar8[1] + 0x24) =
               *(float *)(iVar13 + 0x24) * fVar1 + *(float *)(iVar10 + puVar8[1] + 0x24);
          *(float *)(iVar10 + puVar8[1] + 0x28) =
               *(float *)(iVar13 + 0x28) * fVar1 + *(float *)(iVar10 + puVar8[1] + 0x28);
          *(float *)(iVar10 + puVar8[1] + 0x2c) =
               *(float *)(iVar13 + 0x2c) * fVar1 + *(float *)(iVar10 + puVar8[1] + 0x2c);
          *(float *)(iVar10 + puVar8[1] + 0x30) =
               *(float *)(iVar13 + 0x30) * fVar1 + *(float *)(iVar10 + puVar8[1] + 0x30);
          *(float *)(iVar10 + puVar8[1] + 0x34) =
               *(float *)(iVar13 + 0x34) * fVar1 + *(float *)(iVar10 + puVar8[1] + 0x34);
          *(float *)(iVar10 + puVar8[1] + 0x38) =
               *(float *)(iVar13 + 0x38) * fVar1 + *(float *)(iVar10 + puVar8[1] + 0x38);
          *(float *)(iVar10 + puVar8[1] + 0x3c) =
               *(float *)(iVar13 + 0x3c) * fVar1 + *(float *)(iVar10 + puVar8[1] + 0x3c);
          *(float *)(iVar10 + puVar8[1] + 0x40) =
               *(float *)(iVar13 + 0x40) * fVar1 + *(float *)(iVar10 + puVar8[1] + 0x40);
          uVar17 = *puVar8;
          iVar10 = iVar10 + 0x44;
        } while (iVar6 < (int)uVar17);
      }
      iVar5 = iVar5 + 1;
      pfVar11 = pfVar11 + 1;
    } while (iVar5 < 4);
    iVar9 = iVar9 + 4;
    puVar26 = puVar26 + 3;
    puVar8 = puVar8 + 3;
  } while (iVar9 < 8);
  iVar5 = 0;
  puVar24 = &uStack_334;
  do {
    iVar9 = 0;
    do {
      iVar6 = iVar5 + iVar9;
      if (local_2f8[iVar6 * 3] != 0) {
        func_0x8279dfd0(local_2f8[iVar6 * 3],2);
      }
      iVar9 = iVar9 + 1;
      local_2f8[iVar6 * 3] = 0;
    } while (iVar9 < 4);
    if (puVar24[3] != 0) {
      func_0x8279dfd0(puVar24[3],2);
    }
    iVar5 = iVar5 + 4;
    puVar24 = puVar24 + 3;
    *puVar24 = 0;
  } while (iVar5 < 8);
  func_0x8279d358(local_348);
LAB_827e6140:
  FUN_82efc920();
  return;
}

