// rea decompile_all
// name: FUN_822bf268
// address: 0x822bf268
// body: available
// range: 0x822bf268-0x822bfa07 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x822bfa04 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bf268(undefined8 param_1,ulonglong param_2,ulonglong param_3,longlong param_4,
                 ulonglong param_5,int param_6)

{
  byte bVar1;
  ushort uVar2;
  undefined1 *puVar3;
  int *piVar4;
  int iVar6;
  uint uVar7;
  undefined8 uVar5;
  int iVar8;
  int *piVar9;
  int *piVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  int *piVar15;
  ulonglong uVar16;
  longlong lVar17;
  undefined8 uVar18;
  int iVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  longlong lVar22;
  longlong lVar23;
  char *pcVar24;
  int iVar26;
  ulonglong uVar25;
  int local_1c0;
  uint local_1b8;
  int local_1b4;
  undefined4 local_1b0;
  int local_1ac;
  int local_1a8;
  undefined1 auStack_1a0 [416];
  
  iVar6 = FUN_82efc8d0();
  if (((((param_2 & 0xffffffff) == 0) || ((param_3 & 0xffffffff) == 0)) ||
      (iVar14 = (int)param_5, iVar14 < 0)) || ((*(int *)(iVar6 + 0xc) <= iVar14 || (param_6 < 0))))
  goto LAB_822bfa00;
  lVar17 = (param_5 & 0x1fffffff) * 8;
  uVar7 = func_0x822bb478(lVar17 + (ulonglong)*(uint *)(iVar6 + 0x444));
  if ((int)(uVar7 & 0xffff) <= param_6) goto LAB_822bfa00;
  iVar11 = *(int *)(iVar6 + 0x4d8);
  uVar18 = 0x7fffffff;
  lVar22 = 0;
  do {
    lVar23 = 0;
    uVar5 = func_0x822b0118(param_2,lVar22,0);
    if ((int)uVar5 != -1) {
      uVar20 = 0;
      do {
        lVar23 = lVar23 + 1;
        iVar8 = func_0x822c91f0(param_4 + 0x18,uVar5);
        if (((iVar8 == 0) ||
            (iVar8 = func_0x822c91f0(param_4 + 0x18,uVar5), uVar21 = uVar20,
            *(char *)(iVar8 + 0x778) == '\0')) &&
           (uVar21 = uVar5, (int)uVar5 == *(int *)(iVar6 + 0x4d8))) {
          if ((int)uVar20 < (int)uVar18) {
            uVar18 = uVar20;
          }
          break;
        }
        uVar5 = func_0x822b0118(param_2,lVar22,lVar23);
        uVar20 = uVar21;
      } while ((int)uVar5 != -1);
    }
    lVar22 = lVar22 + 1;
  } while ((int)lVar22 < 2);
  iVar8 = *(int *)(iVar6 + 0x4d8);
  uVar16 = 0xffffffffffffffff;
  iVar19 = (int)uVar18;
  local_1c0 = iVar11 + -1;
  if ((iVar19 < iVar8) && (local_1c0 = -1, iVar19 != 0)) {
    local_1c0 = iVar19;
  }
  iVar11 = 0;
  if (0 < iVar8) {
    iVar19 = 0x18;
    do {
      iVar13 = 0;
      do {
        if (iVar8 == *(int *)((iVar19 + iVar13) * 4 + *(int *)(iVar6 + 0x18))) {
          local_1c0 = iVar11 + -1;
          break;
        }
        iVar13 = iVar13 + 1;
      } while (iVar13 < 4);
      iVar11 = iVar11 + 1;
      iVar19 = iVar19 + 0x22;
    } while (iVar11 < *(int *)(iVar6 + 0x4d8));
  }
  local_1b8 = 0xffffffff;
  piVar4 = (int *)(*(int *)((int)lVar17 + *(int *)(iVar6 + 0x444) + 4) + param_6 * 0x40);
  iVar11 = piVar4[1];
  uVar7 = *(uint *)(iVar11 + 0x18);
  uVar12 = (int)uVar7 / 100 + ((int)uVar7 >> 0x1f);
  local_1a8 = iVar11;
  func_0x827a0878(auStack_1a0,0x100,0xffffffff8200f4e4,(int)uVar7 / 100,
                  (ulonglong)uVar7 + ((longlong)(int)uVar12 + (ulonglong)(uVar12 >> 0x1f)) * -100);
  piVar9 = (int *)param_2;
  if (*(int *)(iVar6 + 0x4d4) == 0) {
    uVar18 = (**(code **)(*piVar9 + 0xc))
                       (param_2,3,auStack_1a0,0xffffffffffffffff,0x7fffffff,0,1,0xffffffffffffffff);
  }
  else {
    uVar18 = (**(code **)(*piVar9 + 0xc))
                       (param_2,3,auStack_1a0,local_1c0,*(undefined4 *)(iVar6 + 0x4d8),
                        *(undefined4 *)(iVar6 + 0x4d8),1,*(undefined4 *)(iVar11 + 0x18));
  }
  piVar10 = (int *)param_3;
  (**(code **)(*piVar10 + 4))(param_3,uVar18,0,0);
  if (piVar4[2] != 0) {
    iVar14 = iVar14 * 0x88 + *(int *)(iVar6 + 0x18);
    uVar7 = *(uint *)(iVar14 + 0x84);
    if (-1 < (int)uVar7) goto LAB_822bf5ac;
    uVar12 = (uint)*(byte *)*piVar4;
    if (uVar12 - 1 < 5) {
      if (uVar12 == 2) {
        uVar7 = *(uint *)(iVar14 + 0x74);
        goto LAB_822bf5a4;
      }
      if (uVar12 == 3) {
        uVar7 = *(int *)(iVar6 + 0x70) - 500;
        goto LAB_822bf5a4;
      }
      if (uVar12 == 4) {
LAB_822bf5a0:
        uVar7 = DAT_8357490c >> 10 & 1;
        goto LAB_822bf5a4;
      }
      if (uVar12 == 1) {
        uVar7 = 0;
      }
      else {
        if (DAT_83574918 == 0) goto LAB_822bf5a0;
        uVar7 = 0;
      }
    }
    else {
LAB_822bf5a4:
      if ((int)uVar7 < 0) goto LAB_822bf67c;
    }
LAB_822bf5ac:
    if ((int)uVar7 < (int)(uint)*(byte *)(*piVar4 + 1)) {
      uVar2 = *(ushort *)(uVar7 * 2 + piVar4[2]);
      func_0x827a0878(auStack_1a0,0x100,0xffffffff8200f4d0,uVar2);
      if (*(int *)(iVar6 + 0x4d4) == 0) {
        uVar18 = (**(code **)(*piVar9 + 0xc))
                           (param_2,3,auStack_1a0,0xffffffffffffffff,0x7fffffff,0,1,
                            0xffffffffffffffff);
      }
      else {
        uVar18 = (**(code **)(*piVar9 + 0xc))
                           (param_2,3,auStack_1a0,local_1c0,*(undefined4 *)(iVar6 + 0x4d8),
                            *(undefined4 *)(iVar6 + 0x4d8),1,uVar2);
      }
      local_1b4 = uVar7 + 1;
      local_1b8 = 0xb;
      (**(code **)(*piVar10 + 4))(param_3,uVar18,&local_1b8,piVar10[3] | 0x10000000);
      local_1b8 = (uint)uVar2;
    }
  }
LAB_822bf67c:
  iVar14 = *piVar4;
  iVar19 = 0;
  iVar8 = 0;
  bVar1 = 0;
  if (*(char *)(iVar14 + 2) != '\0') {
    iVar13 = 0;
    do {
      pcVar24 = (char *)(piVar4[3] + iVar13);
      iVar14 = (int)pcVar24[1];
      if ((-1 < pcVar24[1]) && (iVar26 = 0, '\0' < pcVar24[2])) {
        do {
          uVar7 = piVar10[3];
          local_1b0 = 2;
          local_1ac = (int)*pcVar24;
          iVar11 = local_1a8;
          if ((int)(uint)*(byte *)(*piVar4 + 3) <= iVar14 + iVar26) break;
          FUN_82efe788(auStack_1a0,0xffffffff8200f4bc,
                       *(undefined2 *)((iVar14 + iVar26) * 2 + piVar4[4]));
          if (*(int *)(iVar6 + 0x4d4) == 0) {
            uVar18 = (**(code **)(*piVar9 + 0xc))
                               (param_2,3,auStack_1a0,0xffffffffffffffff,0x7fffffff,0,1,
                                0xffffffffffffffff);
          }
          else {
            uVar18 = (**(code **)(*piVar9 + 0xc))
                               (param_2,3,auStack_1a0,local_1c0,*(undefined4 *)(iVar6 + 0x4d8),
                                *(undefined4 *)(iVar6 + 0x4d8),1,
                                *(undefined2 *)((pcVar24[1] + iVar26) * 2 + piVar4[4]));
          }
          (**(code **)(*piVar10 + 4))(param_3,uVar18,&local_1b0,uVar7 | 0x20000000);
          iVar14 = (int)pcVar24[1];
          iVar11 = iVar14 + iVar26;
          iVar26 = iVar26 + 1;
          uVar16 = (ulonglong)*(ushort *)(iVar11 * 2 + piVar4[4]);
          iVar11 = local_1a8;
        } while (iVar26 < pcVar24[2]);
      }
      iVar14 = *piVar4;
      iVar19 = iVar19 + 1;
      iVar13 = iVar13 + 0x10;
      bVar1 = *(byte *)(iVar14 + 2);
    } while (iVar19 < (int)(uint)bVar1);
  }
  if (((*(int *)(iVar6 + 0x440) != 0) && (*(int *)(iVar6 + 0x438) != 0)) && (iVar19 = 0, bVar1 != 0)
     ) {
    do {
      iVar13 = 0;
      pcVar24 = (char *)(piVar4[3] + iVar8);
      piVar15 = (int *)(pcVar24[3] * 8 + *(int *)(iVar6 + 0x438));
      iVar14 = piVar15[1];
      if (0 < *piVar15) {
        iVar26 = iVar14 * 0xc;
        do {
          if ((-1 < iVar14) && (iVar14 < *(int *)(iVar6 + 0x43c))) {
            uVar7 = *(uint *)(*(int *)(iVar6 + 0x440) + iVar26);
            uVar25 = (ulonglong)uVar7;
            local_1b0 = 2;
            local_1ac = (int)*pcVar24;
            uVar12 = (int)uVar7 / 100 + ((int)uVar7 >> 0x1f);
            FUN_82efe788(auStack_1a0,0xffffffff8200f4a4,(int)uVar7 / 100,
                         uVar25 + ((longlong)(int)uVar12 + (ulonglong)(uVar12 >> 0x1f)) * -100);
            if (*(int *)(iVar6 + 0x4d4) == 0) {
              uVar18 = (**(code **)(*piVar9 + 0xc))
                                 (param_2,3,auStack_1a0,0xffffffffffffffff,0x7fffffff,0,1,
                                  0xffffffffffffffff);
            }
            else {
              uVar18 = (**(code **)(*piVar9 + 0xc))
                                 (param_2,3,auStack_1a0,local_1c0,*(undefined4 *)(iVar6 + 0x4d8),
                                  *(undefined4 *)(iVar6 + 0x4d8),1,uVar25);
            }
            (**(code **)(*piVar10 + 4))(param_3,uVar18,&local_1b0,uVar25 | 0x34000000);
          }
          iVar13 = iVar13 + 1;
          iVar26 = iVar26 + 0xc;
          iVar14 = iVar14 + 1;
          iVar11 = local_1a8;
        } while (iVar13 < *(int *)(pcVar24[3] * 8 + *(int *)(iVar6 + 0x438)));
      }
      iVar14 = *piVar4;
      iVar19 = iVar19 + 1;
      iVar8 = iVar8 + 0x10;
    } while (iVar19 < (int)(uint)*(byte *)(iVar14 + 2));
  }
  uVar7 = local_1b8;
  iVar8 = 0;
  if (*(char *)(iVar14 + 7) != '\0') {
    iVar14 = 0;
    do {
      puVar3 = (undefined1 *)piVar4[8];
      FUN_822bcd70(param_2,(ulonglong)*(ushort *)(puVar3 + iVar14 + 2) * 4 +
                           (ulonglong)(uint)piVar4[0xb],puVar3[1],*puVar3,
                   *(undefined4 *)(puVar3 + 4),*(undefined4 *)(iVar11 + 0x18),uVar7,uVar16);
      iVar8 = iVar8 + 1;
      iVar14 = iVar14 + 8;
    } while (iVar8 < (int)(uint)*(byte *)(*piVar4 + 7));
  }
  *(int *)(iVar6 + 0x4d8) = *(int *)(iVar6 + 0x4d8) + 1;
LAB_822bfa00:
  FUN_82efc920();
  return;
}

