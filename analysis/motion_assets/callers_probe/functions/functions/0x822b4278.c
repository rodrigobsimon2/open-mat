// rea decompile_all
// name: FUN_822b4278
// address: 0x822b4278
// body: available
// range: 0x822b4278-0x822b49a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822b4278(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  uint uVar6;
  int iVar7;
  undefined4 *puVar10;
  undefined8 uVar8;
  int iVar11;
  undefined8 uVar9;
  undefined4 uVar12;
  int iVar13;
  int iVar14;
  uint *puVar15;
  undefined4 *puVar16;
  undefined4 *puVar17;
  int iVar18;
  uint *puVar19;
  char *pcVar20;
  int *piVar21;
  int iVar22;
  longlong lVar23;
  int iVar24;
  longlong lVar25;
  longlong lVar26;
  longlong lVar27;
  undefined1 auStack_d0 [28];
  undefined4 uStack_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  
  puVar10 = (undefined4 *)FUN_82efc8d8();
  func_0x822b3c58();
  if (DAT_8344ac84 != 0) {
    uVar8 = (**(code **)(*(int *)param_2 + 0x14))(param_2);
    func_0x827a8198(auStack_d0,uVar8,0);
    uVar8 = func_0x827a7cd8(auStack_d0,0xffffffff8200f1a4);
    if ((int)uVar8 != -1) {
      uVar8 = func_0x827a7e90(auStack_d0,uVar8);
      uVar8 = FUN_827a4b28(uVar8,0,0);
      lVar26 = 2;
      puVar16 = puVar10;
      do {
        iVar11 = func_0x8279d3b0();
        if (iVar11 == 0) {
          iVar11 = func_0x8279dd90(0x10,1);
        }
        else {
          iVar11 = func_0x8279cf88(0x100);
        }
        if (iVar11 == 0) {
          uVar9 = 0;
        }
        else {
          uVar9 = func_0x82c49180();
        }
        puVar16 = puVar16 + 1;
        *puVar16 = (int)uVar9;
        func_0x82c49338(uVar9,uVar8);
        lVar26 = lVar26 + -1;
      } while (lVar26 != 0);
    }
    uVar8 = func_0x827a7cd8(auStack_d0,0xffffffff8200f19c);
    if ((int)uVar8 != -1) {
      uVar8 = func_0x827a7e90(auStack_d0,uVar8);
      uVar8 = FUN_827a4b28(uVar8,0,0);
      puVar16 = puVar10 + 2;
      lVar26 = 2;
      do {
        iVar11 = func_0x8279d3b0();
        if (iVar11 == 0) {
          iVar11 = func_0x8279dd90(0x10,1);
        }
        else {
          iVar11 = func_0x8279cf88(0x100);
        }
        if (iVar11 == 0) {
          uVar9 = 0;
        }
        else {
          uVar9 = func_0x82c49180();
        }
        puVar16 = puVar16 + 1;
        *puVar16 = (int)uVar9;
        func_0x82c49338(uVar9,uVar8);
        lVar26 = lVar26 + -1;
      } while (lVar26 != 0);
    }
    uVar8 = func_0x827a7cd8(auStack_d0,0xffffffff8200f2b0);
    if (((int)uVar8 != -1) && (DAT_8344ac84 != 0)) {
      uVar9 = func_0x827a7e90(auStack_d0,uVar8);
      iVar11 = FUN_827a4b28(uVar9,0,0);
      if (1 < *(int *)(iVar11 + 4)) {
        iVar11 = func_0x8279d3b0();
        if (iVar11 == 0) {
          iVar11 = func_0x8279dd90(0x24,1);
        }
        else {
          iVar11 = func_0x8279cf88(0x240);
        }
        if (iVar11 == 0) {
          uVar12 = 0;
        }
        else {
          uVar12 = func_0x82b713f0();
        }
        puVar10[9] = uVar12;
        uVar8 = func_0x827a7e90(auStack_d0,uVar8);
        FUN_82b71458(puVar10[9],uVar8,100,0,0);
        func_0x82b71d88(puVar10[9],*(undefined4 *)(DAT_8344ac84 + 0x36198),DAT_8344ac84 + 0x3619c,
                        DAT_8344ac84 + 0x367d0,0,DAT_8344ac84 + 0x36820);
      }
    }
    iVar7 = DAT_8344ac84;
    iVar11 = puVar10[1];
    if (iVar11 != 0) {
      iVar13 = func_0x82a78608(iVar11);
      uVar6 = *(uint *)(iVar7 + 0x1664);
      lVar26 = ((ulonglong)uVar6 & 0x7ffffff) << 5;
      puVar10[6] = uVar6;
      if (0x7ffffff < uVar6) {
        lVar26 = -1;
      }
      iVar14 = func_0x8279d3b0();
      if (iVar14 == 0) {
        uVar8 = func_0x8279dd90((lVar26 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        uVar8 = func_0x8279cf88(lVar26);
      }
      puVar10[8] = (int)uVar8;
      FUN_82efca20(uVar8,0xffffffffffffffff,puVar10[6] << 5);
      iVar14 = 0;
      lVar26 = 0;
      if (0 < *(int *)(iVar13 + 8)) {
        iVar24 = 0;
        do {
          iVar18 = *(int *)(iVar13 + 0x10);
          cVar5 = *(char *)(iVar18 + iVar24);
          lVar23 = 0;
          if (0 < *(int *)(iVar18 + iVar24 + 0x40)) {
            iVar22 = 0;
            do {
              local_ac = *(undefined4 *)(*(int *)(iVar18 + iVar24 + 0x44) + iVar22);
              puVar15 = (uint *)func_0x82c48ee0(iVar11,lVar26,lVar23);
              lVar25 = 0;
              if (0 < (int)puVar15[1]) {
                do {
                  lVar27 = (ulonglong)*(uint *)(*(int *)(iVar13 + 0x10) + iVar24 + 0x10) +
                           (ulonglong)*puVar15 + lVar25;
                  local_b0 = (undefined4)lVar27;
                  puVar16 = (undefined4 *)func_0x82c48f38(iVar11,lVar27);
                  local_a8 = *puVar16;
                  local_a4 = puVar16[1];
                  local_a0 = puVar16[2];
                  puVar16 = (undefined4 *)func_0x82c48fe8(iVar11,lVar27);
                  local_9c = *puVar16;
                  local_98 = puVar16[1];
                  local_94 = puVar16[2];
                  if (iVar14 < (int)puVar10[6]) {
                    puVar19 = (uint *)(iVar14 * 0x50 + iVar7 + 0x12fb4);
                    iVar18 = iVar14;
LAB_822b4660:
                    if (*puVar19 != (uint)(cVar5 == 'l')) goto code_r0x822b466c;
                    puVar17 = (undefined4 *)(iVar18 * 0x20 + puVar10[8] + -4);
                    puVar16 = &uStack_b4;
                    lVar27 = 8;
                    do {
                      puVar16 = puVar16 + 1;
                      puVar17 = puVar17 + 1;
                      *puVar17 = *puVar16;
                      lVar27 = lVar27 + -1;
                    } while (lVar27 != 0);
                    iVar14 = iVar18 + 1;
                  }
LAB_822b46b4:
                  lVar25 = lVar25 + 1;
                } while ((int)lVar25 < (int)puVar15[1]);
              }
              iVar18 = *(int *)(iVar13 + 0x10);
              lVar23 = lVar23 + 1;
              iVar22 = iVar22 + 4;
            } while ((int)lVar23 < *(int *)(iVar18 + iVar24 + 0x40));
          }
          lVar26 = lVar26 + 1;
          iVar24 = iVar24 + 0x48;
        } while ((int)lVar26 < *(int *)(iVar13 + 8));
      }
    }
    iVar11 = puVar10[3];
    if (iVar11 != 0) {
      iVar13 = func_0x82a78608(iVar11);
      uVar6 = *(uint *)(iVar7 + 0x31be8);
      lVar26 = ((ulonglong)uVar6 & 0x7ffffff) << 5;
      puVar10[5] = uVar6;
      if (0x7ffffff < uVar6) {
        lVar26 = -1;
      }
      iVar14 = func_0x8279d3b0();
      if (iVar14 == 0) {
        uVar8 = func_0x8279dd90((lVar26 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        uVar8 = func_0x8279cf88(lVar26);
      }
      puVar10[7] = (int)uVar8;
      FUN_82efca20(uVar8,0xffffffffffffffff,puVar10[5] << 5);
      lVar26 = 0;
      if (0 < *(int *)(iVar13 + 8)) {
        iVar14 = 0;
        do {
          iVar24 = *(int *)(iVar13 + 0x10);
          iVar18 = 4;
          if ((*(int *)(iVar24 + iVar14) == 0x725f6f73) || (*(int *)(iVar24 + iVar14) == 0x625f6f73)
             ) {
            iVar18 = 6;
          }
          iVar22 = 0;
          lVar23 = 0;
          pcVar20 = (char *)(iVar14 + *(int *)(iVar13 + 0x10) + iVar18);
          cVar5 = *pcVar20;
          cVar1 = pcVar20[4];
          cVar2 = pcVar20[1];
          cVar3 = pcVar20[2];
          cVar4 = pcVar20[5];
          if (0 < *(int *)(iVar24 + iVar14 + 0x40)) {
            iVar18 = 0;
            do {
              local_ac = *(undefined4 *)(*(int *)(iVar24 + iVar14 + 0x44) + iVar18);
              puVar15 = (uint *)func_0x82c48ee0(iVar11,lVar26,lVar23);
              lVar25 = 0;
              if (0 < (int)puVar15[1]) {
                do {
                  lVar27 = (ulonglong)*(uint *)(iVar14 + *(int *)(iVar13 + 0x10) + 0x10) + lVar25 +
                           (ulonglong)*puVar15;
                  local_b0 = (undefined4)lVar27;
                  puVar16 = (undefined4 *)func_0x82c48f38(iVar11,lVar27);
                  local_a8 = *puVar16;
                  local_a4 = puVar16[1];
                  local_a0 = puVar16[2];
                  puVar16 = (undefined4 *)func_0x82c48fe8(iVar11,lVar27);
                  local_9c = *puVar16;
                  local_98 = puVar16[1];
                  local_94 = puVar16[2];
                  if (iVar22 < (int)puVar10[5]) {
                    piVar21 = (int *)((iVar22 + 0xa59) * 0x50 + iVar7);
                    iVar24 = iVar22;
LAB_822b48f8:
                    if ((*piVar21 != ((int)cVar2 + cVar5 * 10) * 10 + (int)cVar3 + -0x14d0) ||
                       (piVar21[3] != cVar1 * 10 + (int)cVar4 + -0x210)) goto LAB_822b4910;
                    puVar16 = &uStack_b4;
                    puVar17 = (undefined4 *)(iVar24 * 0x20 + puVar10[7] + -4);
                    lVar27 = 8;
                    do {
                      puVar16 = puVar16 + 1;
                      puVar17 = puVar17 + 1;
                      *puVar17 = *puVar16;
                      lVar27 = lVar27 + -1;
                    } while (lVar27 != 0);
                    iVar22 = iVar24 + 1;
                  }
LAB_822b4954:
                  lVar25 = lVar25 + 1;
                } while ((int)lVar25 < (int)puVar15[1]);
              }
              iVar24 = *(int *)(iVar13 + 0x10);
              lVar23 = lVar23 + 1;
              iVar18 = iVar18 + 4;
            } while ((int)lVar23 < *(int *)(iVar24 + iVar14 + 0x40));
          }
          lVar26 = lVar26 + 1;
          iVar14 = iVar14 + 0x48;
        } while ((int)lVar26 < *(int *)(iVar13 + 8));
      }
    }
    func_0x827a8250(auStack_d0);
  }
  return;
code_r0x822b466c:
  iVar18 = iVar18 + 1;
  puVar19 = puVar19 + 0x14;
  if ((int)puVar10[6] <= iVar18) goto LAB_822b46b4;
  goto LAB_822b4660;
LAB_822b4910:
  iVar24 = iVar24 + 1;
  piVar21 = piVar21 + 0x14;
  if ((int)puVar10[5] <= iVar24) goto LAB_822b4954;
  goto LAB_822b48f8;
}

