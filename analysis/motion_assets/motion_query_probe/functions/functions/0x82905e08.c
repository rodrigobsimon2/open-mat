// rea decompile_all
// name: FUN_82905e08
// address: 0x82905e08
// body: available
// range: 0x82905e08-0x82906893 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aab63a7b9ba5a95f68241363faa767dd0eba164c6bb0653ddb9521f5fd2e35f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82906884 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82906890 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_query_probe/seeds.tsv (sha256 c63c61d36c683e6376aec40bcf3f5c550e155b5b31f3ad7d8d9c3ebad6bc1c3d: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82906314) */
/* WARNING: Removing unreachable block (ram,0x8290632c) */
/* WARNING: Removing unreachable block (ram,0x829063b0) */
/* WARNING: Removing unreachable block (ram,0x829063b4) */
/* WARNING: Removing unreachable block (ram,0x829063cc) */
/* WARNING: Removing unreachable block (ram,0x82906404) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82905e08(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4)

{
  bool bVar1;
  uint uVar2;
  int *piVar6;
  undefined8 uVar3;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined8 uVar4;
  undefined8 uVar5;
  int iVar10;
  int iVar11;
  int iVar13;
  longlong lVar12;
  char cVar14;
  undefined1 uVar15;
  int *piVar16;
  int *piVar17;
  int *piVar18;
  ulonglong uVar19;
  int *piVar20;
  undefined1 *puVar21;
  uint uVar22;
  int *piVar23;
  int *piVar24;
  int iVar25;
  undefined2 *puVar26;
  longlong lVar27;
  int iVar28;
  uint uVar29;
  int *piVar30;
  int local_ef0;
  undefined1 local_eec [4];
  undefined1 local_ee8;
  undefined1 local_ee7;
  uint local_ee4;
  int local_ee0;
  uint local_edc;
  int local_ed8;
  undefined *local_ed4;
  wchar_t *local_ed0;
  int local_ecc;
  int *local_ec8;
  undefined1 auStack_ec0 [32];
  undefined1 auStack_ea0 [256];
  undefined1 auStack_da0 [256];
  undefined1 auStack_ca0 [512];
  undefined1 auStack_aa0 [512];
  undefined1 auStack_8a0 [2208];
  
  piVar6 = (int *)FUN_82efc8d0();
  iVar13 = (int)param_2;
  if (((param_3 & 0xffffffff) == 0) || ((param_4 & 0xffffffff) == 0)) {
    FUN_82efc920(0);
    return;
  }
  uVar3 = func_0x829068f8(param_3);
  local_ec8 = piVar6 + 0xd503;
  func_0x82902b78();
  iVar7 = func_0x829068f8(param_3);
  piVar6[0xd504] = iVar7;
  iVar7 = func_0x829068f8(param_4);
  piVar6[0xd507] = iVar7;
  func_0x8279fe68(piVar6 + 0xd505,5,param_3);
  func_0x8279fe68(piVar6 + 0xd508,5,param_4);
  iVar11 = 0;
  iVar7 = *(int *)(DAT_83577bb4 + 8);
  iVar10 = 0;
  iVar8 = DAT_83577bb4;
  if (0 < iVar7) {
    iVar28 = 0;
    do {
      if (((iVar11 < 0) || (iVar7 <= iVar11)) || (*(int *)(iVar8 + 0xc) == 0)) {
        iVar7 = 0;
      }
      else {
        iVar7 = *(int *)(*(int *)(iVar8 + 0xc) + iVar28);
      }
      if (((*(uint *)(iVar7 + 0xc) & 0xc) != 0) &&
         (iVar7 = func_0x827a0308(param_3,iVar7,4), iVar10 = iVar11, iVar8 = DAT_83577bb4,
         iVar7 == 0)) break;
      iVar7 = *(int *)(iVar8 + 8);
      iVar11 = iVar11 + 1;
      iVar28 = iVar28 + 4;
      iVar10 = 0;
    } while (iVar11 < iVar7);
  }
  local_ee4 = 0;
  if ((DAT_83574928 == 8) || (iVar7 = DAT_83574a08, DAT_83574928 == 9)) {
    iVar7 = 0;
  }
  if ((iVar13 < 0) || (9 < iVar13)) {
    iVar7 = 0;
  }
  else {
    iVar7 = *(int *)((int)((param_2 + 0x5f & 0xffffffff) << 2) + iVar7);
  }
  iVar11 = *(int *)(iVar8 + 8);
  iVar28 = *(int *)(iVar7 + 0x7248);
  uVar19 = param_2;
  if (iVar10 < iVar11) {
    iVar25 = iVar10 << 2;
    do {
      if (((iVar10 < 0) || (iVar11 <= iVar10)) || (*(int *)(iVar8 + 0xc) == 0)) {
        iVar11 = 0;
      }
      else {
        iVar11 = *(int *)(*(int *)(iVar8 + 0xc) + iVar25);
      }
      if ((*(uint *)(iVar11 + 0xc) & 0xc) != 0) {
        iVar8 = func_0x827a0308(param_3,iVar11,4);
        if (iVar8 != 0) break;
        iVar9 = func_0x82908728(uVar19,iVar11);
        iVar8 = DAT_83577bb4;
        if (iVar9 != 0) {
          uVar4 = func_0x82ef17a8(DAT_83577768,iVar11,iVar28);
          iVar9 = (int)uVar4 * 0x20 + iVar28;
          cVar14 = *(char *)(iVar9 + 10);
          if (*piVar6 == 2) {
            if ((cVar14 != '?') && (*(char *)(iVar9 + 0xb) != '?')) {
              uVar5 = FUN_82b9a478(iVar7,0);
              func_0x82ef9638(auStack_ec0,iVar11,uVar3,uVar5);
              iVar9 = func_0x82a77658(auStack_ec0);
              iVar8 = DAT_83577bb4;
              if (iVar9 != 0) goto LAB_829061c4;
              local_ee8 = 0;
              local_ee7 = 0;
              func_0x82ef9098(auStack_ec0,local_eec);
              iVar8 = func_0x82ef17a8(DAT_83577768,local_eec,iVar28);
              iVar9 = iVar8 * 0x20 + iVar28;
              cVar14 = *(char *)(iVar9 + 10);
              goto LAB_829060d0;
            }
          }
          else {
LAB_829060d0:
            if ((cVar14 != '?') && (iVar8 = DAT_83577bb4, *(char *)(iVar9 + 0xb) != '?'))
            goto LAB_829061c4;
          }
          local_ef0 = 0;
          FUN_82efca20(auStack_ca0,0,0x200);
          FUN_82efca20(auStack_aa0,0,0x200);
          FUN_82efca20(auStack_8a0,0xff,0x200);
          FUN_82904738(piVar6,uVar19,iVar11,auStack_ca0,&local_ef0,
                       *(char *)((int)param_3 + 3) == '1',uVar3);
          iVar8 = local_ef0;
          lVar27 = 0;
          if (0 < local_ef0) {
            puVar21 = auStack_ca0;
            do {
              iVar9 = func_0x827a0308(param_4,puVar21,3);
              if (iVar9 == 0) {
                func_0x82903b88(piVar6,lVar27,iVar11,iVar7,uVar4,param_3,param_4,uVar3);
              }
              lVar27 = lVar27 + 1;
              puVar21 = puVar21 + 4;
            } while ((int)lVar27 < iVar8);
          }
          uVar19 = param_2 & 0xffffffff;
          iVar8 = DAT_83577bb4;
        }
      }
LAB_829061c4:
      iVar11 = *(int *)(iVar8 + 8);
      iVar10 = iVar10 + 1;
      iVar25 = iVar25 + 4;
    } while (iVar10 < iVar11);
  }
  func_0x8296b398(uVar19);
  iVar28 = 0;
  iVar10 = *(int *)(DAT_83577bb4 + 8);
  iVar8 = 0;
  iVar11 = DAT_83577bb4;
  if (0 < iVar10) {
    iVar25 = 0;
    do {
      if (((iVar28 < 0) || (iVar10 <= iVar28)) || (*(int *)(iVar11 + 0xc) == 0)) {
        iVar10 = 0;
      }
      else {
        iVar10 = *(int *)(*(int *)(iVar11 + 0xc) + iVar25);
      }
      if (((*(uint *)(iVar10 + 0xc) & 0xc) != 0) &&
         (iVar10 = func_0x827a0308(0xffffffff820f9fa0,iVar10,4), iVar8 = iVar28,
         iVar11 = DAT_83577bb4, iVar10 == 0)) break;
      iVar10 = *(int *)(iVar11 + 8);
      iVar28 = iVar28 + 1;
      iVar25 = iVar25 + 4;
      iVar8 = 0;
    } while (iVar28 < iVar10);
  }
  if (iVar8 < *(int *)(iVar11 + 8)) {
    iVar10 = iVar8 << 2;
    do {
      if (((iVar8 < 0) || (*(int *)(iVar11 + 8) <= iVar8)) || (*(int *)(iVar11 + 0xc) == 0)) {
        iVar28 = 0;
      }
      else {
        iVar28 = *(int *)(*(int *)(iVar11 + 0xc) + iVar10);
      }
      if ((*(uint *)(iVar28 + 0xc) & 0xc) != 0) {
        iVar11 = func_0x827a0308(0xffffffff820f9fa0,iVar28,4);
        if (iVar11 != 0) break;
        local_ee8 = 0;
        func_0x8296b0f0(iVar28,local_eec);
        uVar19 = param_2 & 0xffffffff;
        iVar11 = DAT_83577bb4;
      }
      iVar8 = iVar8 + 1;
      iVar10 = iVar10 + 4;
    } while (iVar8 < *(int *)(iVar11 + 8));
  }
  local_edc = 0;
  uVar22 = 0;
  uVar29 = 0;
  iVar10 = *(int *)(DAT_8357498c + 4);
  uVar2 = local_edc;
  if (0 < iVar10) {
    lVar27 = 0;
    do {
      if ((((*(uint *)(DAT_8357498c + 8) == 0) || (iVar10 == 0)) || ((int)uVar29 < 0)) ||
         (iVar10 <= (int)uVar29)) {
        lVar12 = 0;
      }
      else {
        lVar12 = lVar27 + (ulonglong)*(uint *)(DAT_8357498c + 8);
      }
      iVar10 = func_0x827a0308(param_3,lVar12,4);
      if (iVar10 == 0) {
        uVar22 = uVar29;
      }
      uVar29 = uVar29 + 1;
      lVar27 = lVar27 + 8;
      iVar10 = *(int *)(DAT_8357498c + 4);
      uVar2 = uVar22;
    } while ((int)uVar29 < iVar10);
  }
  local_edc = uVar2;
  if (((*(uint *)(DAT_8357498c + 8) == 0) || (iVar10 == 0)) ||
     (((int)local_edc < 0 || (iVar10 <= (int)local_edc)))) {
    lVar27 = 0;
  }
  else {
    lVar27 = ((ulonglong)local_edc & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
  }
  uVar3 = func_0x829076f8(uVar19,lVar27);
  local_ecc = func_0x82c911b0(*(undefined4 *)(iVar7 + 0x426c));
  local_ee0 = 0;
  local_ed0 = L"%ls - %ls";
  lVar27 = 0;
  local_ed4 = &DAT_82004120;
  iVar7 = 0;
  do {
    local_ed8 = func_0x829069a0(lVar27);
    local_ef0 = 0;
    iVar10 = iVar7;
    if (0 < local_ed8) {
      do {
        bVar1 = true;
        if (0 < (int)local_ee4) {
          uVar19 = (ulonglong)local_ee4;
          piVar23 = piVar6 + iVar10 * 0x68;
          iVar8 = 0;
          piVar24 = piVar23 + 0xd50a;
          piVar17 = piVar23 + 0xd56e;
          piVar18 = piVar23 + 0xd56d;
          piVar20 = piVar23 + 0xd56c;
          piVar16 = piVar23 + 0xd50b;
          puVar26 = (undefined2 *)((int)piVar23 + 0x355c2);
          piVar23 = piVar23 + 0xd56f;
          do {
            piVar30 = (int *)((int)&DAT_83445954 + iVar8);
            if ((*(int *)((int)&DAT_83445954 + iVar8) == (int)lVar27) &&
               (*(int *)((int)&DAT_83445958 + iVar8) == local_ef0)) {
              if (bVar1) {
                if (iVar10 < 0x10) {
                  *piVar24 = 1;
                  *piVar20 = *piVar30;
                  *piVar18 = *(int *)((int)&DAT_83445958 + iVar8);
                  if (local_ef0 == 0) {
                    FUN_82efca20(auStack_ea0,0,0x100);
                    func_0x82907110(auStack_ea0,0x80,*piVar30);
                    func_0x8230f170(piVar16,0x80,local_ed4,auStack_ea0);
                  }
                  else {
                    FUN_82efca20(auStack_da0,0,0x100);
                    FUN_82efca20(auStack_ea0,0,0x100);
                    func_0x82907110(auStack_da0,0x80,*piVar30);
                    func_0x82907210(auStack_ea0,0x80,*piVar30,
                                    *(undefined4 *)((int)&DAT_83445958 + iVar8));
                    func_0x8230f170(piVar16,0x80,local_ed0,auStack_da0,auStack_ea0);
                  }
                  iVar10 = iVar10 + 1;
                  piVar16 = piVar16 + 0x68;
                  piVar20 = piVar20 + 0x68;
                  piVar18 = piVar18 + 0x68;
                  piVar17 = piVar17 + 0x68;
                  piVar24 = piVar24 + 0x68;
                  piVar23 = piVar23 + 0x68;
                  puVar26 = puVar26 + 0xd0;
                }
                bVar1 = false;
                local_ee0 = local_ee0 + 1;
              }
              if (iVar10 < 0x10) {
                *piVar20 = *piVar30;
                *piVar18 = *(int *)((int)&DAT_83445958 + iVar8);
                *piVar17 = *(int *)((int)&DAT_83445970 + iVar8);
                func_0x829041c8(piVar6,iVar13,local_edc,lVar27,iVar10,&DAT_83445950 + iVar8,
                                &DAT_83447d50 + iVar8,uVar3);
                piVar30 = *(int **)((int)&DAT_83445964 + iVar8);
                *piVar23 = *piVar30;
                *(undefined2 *)(piVar23 + 1) = *(undefined2 *)(piVar30 + 1);
                *puVar26 = *(undefined2 *)((int)piVar30 + 6);
                puVar26[1] = *(undefined2 *)(piVar30 + 2);
                puVar26[2] = *(undefined2 *)((int)piVar30 + 10);
                if ((int)uVar3 != 0) {
                  cVar14 = *(char *)((int)piVar24 + 0x19e);
                  if (cVar14 == '1') {
                    uVar15 = 0x32;
                  }
                  else if (cVar14 == '2') {
                    uVar15 = 0x31;
                  }
                  else if (cVar14 == '3') {
                    uVar15 = 0x34;
                  }
                  else {
                    if (cVar14 != '4') goto LAB_829067a0;
                    uVar15 = 0x33;
                  }
                  *(undefined1 *)((int)piVar24 + 0x19e) = uVar15;
                }
LAB_829067a0:
                if (local_ecc == 0) {
                  cVar14 = *(char *)((int)piVar24 + 0x19d);
                  if (cVar14 == 'I') {
                    uVar15 = 0x4a;
                  }
                  else if (cVar14 == 'J') {
                    uVar15 = 0x49;
                  }
                  else if (cVar14 == 'K') {
                    uVar15 = 0x4c;
                  }
                  else {
                    if (cVar14 != 'L') goto LAB_829067f4;
                    uVar15 = 0x4b;
                  }
                  *(undefined1 *)((int)piVar24 + 0x19d) = uVar15;
                }
LAB_829067f4:
                iVar10 = iVar10 + 1;
                piVar16 = piVar16 + 0x68;
                piVar20 = piVar20 + 0x68;
                piVar18 = piVar18 + 0x68;
                piVar17 = piVar17 + 0x68;
                piVar24 = piVar24 + 0x68;
                piVar23 = piVar23 + 0x68;
                puVar26 = puVar26 + 0xd0;
              }
              local_ee0 = local_ee0 + 1;
            }
            uVar19 = uVar19 - 1;
            iVar8 = iVar8 + 0x24;
          } while (uVar19 != 0);
        }
        local_ef0 = local_ef0 + 1;
      } while (local_ef0 < local_ed8);
    }
    func_0x829058f8(piVar6,iVar7,iVar10 - iVar7,lVar27,0xffffffff83445950,local_ee4);
    lVar27 = lVar27 + 1;
    iVar7 = iVar10;
    if (8 < (int)lVar27) {
      *local_ec8 = local_ee0;
      FUN_82efc920(1);
      return;
    }
  } while( true );
}

