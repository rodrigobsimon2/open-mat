// rea decompile_all
// name: FUN_82905408
// address: 0x82905408
// body: available
// range: 0x82905408-0x829058f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aab63a7b9ba5a95f68241363faa767dd0eba164c6bb0653ddb9521f5fd2e35f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_query_probe/seeds.tsv (sha256 c63c61d36c683e6376aec40bcf3f5c550e155b5b31f3ad7d8d9c3ebad6bc1c3d: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x829056bc) */
/* WARNING: Removing unreachable block (ram,0x829056d4) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82905408(undefined8 param_1,ulonglong param_2,longlong param_3)

{
  char cVar1;
  char cVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  char *pcVar5;
  bool bVar6;
  int iVar7;
  uint uVar8;
  longlong lVar9;
  undefined8 uVar10;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined4 uVar15;
  longlong lVar11;
  longlong lVar16;
  longlong lVar17;
  longlong lVar18;
  ulonglong uVar19;
  longlong lVar20;
  int iVar21;
  char *pcVar23;
  longlong lVar22;
  int iVar26;
  longlong lVar24;
  longlong lVar25;
  longlong lVar27;
  int iVar28;
  longlong lVar29;
  uint local_6a0;
  undefined1 local_69c [4];
  undefined1 local_698;
  undefined1 local_690;
  char local_68f [83];
  int aiStack_63c [107];
  undefined1 auStack_490 [84];
  undefined4 auStack_43c [107];
  undefined1 auStack_290 [656];
  
  lVar9 = FUN_82efc8d8();
  lVar16 = ((param_2 & 0x1ffffff) * 0x80 + param_3) * 0x354 + lVar9;
  iVar7 = (int)lVar16;
  puVar4 = (undefined4 *)(iVar7 + 0xc);
  lVar17 = lVar16 + 0x10;
  uVar10 = func_0x829068f8(lVar17);
  iVar14 = 0;
  iVar12 = *(int *)(DAT_83577bb4 + 8);
  iVar21 = 0;
  if (0 < iVar12) {
    iVar26 = 0;
    do {
      if (((iVar14 < 0) || (iVar12 <= iVar14)) || (*(int *)(DAT_83577bb4 + 0xc) == 0)) {
        uVar15 = 0;
      }
      else {
        uVar15 = *(undefined4 *)(iVar26 + *(int *)(DAT_83577bb4 + 0xc));
      }
      iVar12 = func_0x827a0308(lVar17,uVar15,4);
      iVar21 = iVar14;
      if (iVar12 == 0) break;
      iVar12 = *(int *)(DAT_83577bb4 + 8);
      iVar14 = iVar14 + 1;
      iVar26 = iVar26 + 4;
      iVar21 = 0;
    } while (iVar14 < iVar12);
  }
  iVar14 = DAT_83577bb4;
  local_6a0 = 0;
  FUN_82efca20(&local_690,0,0x200);
  FUN_82efca20(auStack_490,0,0x200);
  FUN_82efca20(auStack_290,0xff,0x200);
  iVar12 = *(int *)(iVar14 + 8);
  if (iVar21 < iVar12) {
    iVar26 = iVar21 << 2;
    do {
      if (((iVar21 < 0) || (iVar12 <= iVar21)) || (*(int *)(iVar14 + 0xc) == 0)) {
        iVar12 = 0;
      }
      else {
        iVar12 = *(int *)(iVar26 + *(int *)(iVar14 + 0xc));
      }
      if ((*(uint *)(iVar12 + 0xc) & 0xc) != 0) {
        iVar13 = func_0x827a0308(lVar17,iVar12,4);
        iVar14 = DAT_83577bb4;
        if (iVar13 != 0) break;
        FUN_82904738(lVar9,param_2,iVar12,&local_690,&local_6a0,*(char *)(iVar7 + 0x13) == '1',
                     uVar10);
        iVar14 = DAT_83577bb4;
      }
      iVar12 = *(int *)(iVar14 + 8);
      iVar21 = iVar21 + 1;
      iVar26 = iVar26 + 4;
    } while (iVar21 < iVar12);
  }
  iVar12 = *(int *)(iVar14 + 8);
  iVar26 = 0;
  iVar21 = 0;
  if (0 < iVar12) {
    iVar13 = 0;
    do {
      if (((iVar26 < 0) || (iVar12 <= iVar26)) || (*(int *)(iVar14 + 0xc) == 0)) {
        uVar15 = 0;
      }
      else {
        uVar15 = *(undefined4 *)(iVar13 + *(int *)(iVar14 + 0xc));
      }
      iVar12 = func_0x827a0308(0xffffffff820f9fa0,uVar15,4);
      iVar21 = iVar26;
      iVar14 = DAT_83577bb4;
      if (iVar12 == 0) break;
      iVar12 = *(int *)(DAT_83577bb4 + 8);
      iVar26 = iVar26 + 1;
      iVar13 = iVar13 + 4;
      iVar21 = 0;
    } while (iVar26 < iVar12);
  }
  if (iVar21 < *(int *)(iVar14 + 8)) {
    iVar12 = iVar21 << 2;
    do {
      if (((iVar21 < 0) || (*(int *)(iVar14 + 8) <= iVar21)) || (*(int *)(iVar14 + 0xc) == 0)) {
        iVar26 = 0;
      }
      else {
        iVar26 = *(int *)(iVar12 + *(int *)(iVar14 + 0xc));
      }
      if ((*(uint *)(iVar26 + 0xc) & 0xc) != 0) {
        iVar14 = func_0x827a0308(0xffffffff820f9fa0,iVar26,4);
        if (iVar14 != 0) break;
        local_698 = 0;
        func_0x8296b0f0(iVar26,local_69c);
        iVar14 = DAT_83577bb4;
      }
      iVar21 = iVar21 + 1;
      iVar12 = iVar12 + 4;
    } while (iVar21 < *(int *)(iVar14 + 8));
  }
  uVar8 = local_6a0;
  uVar19 = (ulonglong)local_6a0;
  if (0 < (int)local_6a0) {
    pcVar23 = local_68f;
    lVar24 = lVar16 + 0x1b8;
    lVar27 = lVar16 + 0x23b;
    do {
      puVar3 = (undefined4 *)lVar24;
      iVar12 = *(int *)((int)puVar3 + ((int)aiStack_63c - (int)puVar4));
      cVar1 = *pcVar23;
      cVar2 = pcVar23[1];
      uVar15 = *(undefined4 *)((int)puVar3 + ((int)auStack_43c - (int)puVar4));
      pcVar5 = (char *)lVar27;
      pcVar5[-3] = pcVar23[-1];
      pcVar5[-2] = cVar1;
      pcVar5[-1] = cVar2;
      puVar3[0x48] = uVar15;
      *pcVar5 = (iVar12 == 0) + '0';
      uVar15 = func_0x829068f8(lVar27 + -3);
      *puVar3 = uVar15;
      uVar19 = uVar19 - 1;
      pcVar23 = pcVar23 + 4;
      lVar24 = lVar24 + 4;
      lVar27 = lVar27 + 5;
    } while (uVar19 != 0);
  }
  *(uint *)(iVar7 + 0x35c) = uVar8;
  iVar14 = 0;
  iVar21 = (int)((param_2 + 1 & 0xffffffff) << 2);
  iVar12 = (int)lVar9;
  if (0 < *(int *)(iVar21 + iVar12)) {
    lVar24 = param_2 * 0x6a80;
    lVar27 = (longlong)(int)param_2 * 0x1aa00;
    lVar22 = lVar27 + lVar9;
    do {
      iVar26 = 0;
      if (0 < *(int *)(iVar7 + 0x35c)) {
        lVar20 = lVar16 + 0x2d8;
        lVar18 = lVar16 + 0x238;
        do {
          iVar13 = func_0x827a0308(lVar22 + 0x10,lVar18,4);
          if (iVar13 == 0) {
            iVar13 = (int)lVar22;
            bVar6 = true;
            iVar28 = 0;
            if (0 < *(int *)(iVar13 + 0x358)) {
              lVar25 = 0;
              do {
                lVar11 = func_0x827a0308(lVar27 + lVar25 + lVar9 + 0x98,lVar17,4);
                iVar28 = iVar28 + 1;
                lVar25 = lVar25 + 5;
                bVar6 = (bool)(lVar11 != 0 & bVar6);
              } while (iVar28 < *(int *)(iVar13 + 0x358));
              if (!bVar6) goto LAB_829058bc;
            }
            uVar19 = (ulonglong)*(uint *)(iVar13 + 0x358);
            lVar25 = lVar16 + 0xf;
            lVar29 = 5;
            lVar11 = uVar19 + ((ulonglong)*(uint *)(iVar13 + 0x358) & 0x3fffffff) * 4 + lVar27 +
                     lVar9 + 0x97;
            do {
              lVar25 = lVar25 + 1;
              lVar11 = lVar11 + 1;
              *(undefined1 *)lVar11 = *(undefined1 *)lVar25;
              lVar29 = lVar29 + -1;
            } while (lVar29 != 0);
            *(undefined4 *)((int)((lVar24 + uVar19 + 6 & 0xffffffff) << 2) + iVar12) = *puVar4;
            *(undefined4 *)((int)((lVar24 + uVar19 + 0x4e & 0xffffffff) << 2) + iVar12) =
                 *(undefined4 *)lVar20;
            *(int *)(iVar13 + 0x358) = *(int *)(iVar13 + 0x358) + 1;
          }
LAB_829058bc:
          iVar26 = iVar26 + 1;
          lVar20 = lVar20 + 4;
          lVar18 = lVar18 + 5;
        } while (iVar26 < *(int *)(iVar7 + 0x35c));
      }
      iVar14 = iVar14 + 1;
      lVar27 = lVar27 + 0x354;
      lVar22 = lVar22 + 0x354;
      lVar24 = lVar24 + 0xd5;
    } while (iVar14 < *(int *)(iVar21 + iVar12));
  }
  return;
}

