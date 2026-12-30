// rea decompile_all
// name: FUN_822bfa08
// address: 0x822bfa08
// body: available
// range: 0x822bfa08-0x822bfe2f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bfa08(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  int iVar3;
  int iVar4;
  undefined8 uVar1;
  int iVar5;
  ulonglong uVar2;
  int *piVar6;
  undefined8 *puVar7;
  int *piVar8;
  int iVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  undefined8 uVar12;
  uint uVar13;
  longlong lVar14;
  uint local_1f0 [2];
  undefined8 uStack_1e8;
  int local_1e0 [24];
  undefined1 auStack_180 [384];
  
  iVar3 = FUN_82efc8dc();
  if (((param_2 & 0xffffffff) != 0) && ((param_3 & 0xffffffff) != 0)) {
    puVar7 = &uStack_1e8;
    lVar14 = 0xc;
    do {
      puVar7 = puVar7 + 1;
      *puVar7 = 0;
      lVar14 = lVar14 + -1;
    } while (lVar14 != 0);
    iVar9 = *(int *)((int)param_3 + 0xc);
    piVar8 = (int *)(iVar3 + 0x44c);
    lVar14 = 10;
    do {
      iVar5 = *piVar8;
      do {
        iVar4 = iVar5;
        if (iVar4 == 0) goto LAB_822bfabc;
        iVar5 = *(int *)(iVar4 + 4);
      } while (((iVar9 < *(int *)(iVar4 + 0x30)) || (iVar9 < *(int *)(iVar4 + 0x34))) ||
              (*(int *)(iVar4 + 0x38) < iVar9));
      if (local_1e0[*(int *)(iVar4 + 0x24)] == 0) {
        local_1e0[*(int *)(iVar4 + 0x24)] = iVar4;
      }
LAB_822bfabc:
      piVar8 = piVar8 + 3;
      lVar14 = lVar14 + -1;
    } while (lVar14 != 0);
    iVar9 = 0;
    piVar8 = local_1e0;
    lVar14 = param_3 + 0x794;
    do {
      iVar5 = *piVar8;
      uVar12 = 0xffffffffffffffff;
      if (((iVar5 != 0) && (-1 < *(int *)(iVar5 + 0xc))) && (*(int *)(iVar5 + 0xc) < 0x7d3)) {
        piVar6 = (int *)param_2;
        if (*(int *)(iVar5 + 0x18) == 0) {
          uVar12 = func_0x822afbc0(*(undefined4 *)(iVar5 + 0x10),*(undefined4 *)(iVar5 + 0x14));
          func_0x827a0878(auStack_180,0x100,0xffffffff820010ec,
                          (ulonglong)*(uint *)(iVar5 + 0xc) * 100);
          uVar12 = (**(code **)(*piVar6 + 0xc))
                             (param_2,5,auStack_180,*(undefined4 *)(iVar5 + 0x30),
                              *(undefined4 *)(iVar5 + 0x38),*(undefined4 *)(iVar5 + 0x34),1,uVar12);
        }
        else {
          iVar4 = *(int *)(*(int *)(iVar5 + 0x18) + 0x68c);
          uVar12 = func_0x822afbc0(*(undefined4 *)(iVar4 + 0x14),*(undefined4 *)(iVar4 + 0x28));
          func_0x827a0878(auStack_180,0x100,0xffffffff820010ec,*(undefined4 *)(iVar4 + 0x18));
          uVar12 = (**(code **)(*piVar6 + 0x4c))(param_2,5,auStack_180,uVar12);
          if ((int)uVar12 == -1) {
            uVar10 = func_0x82220188(0x144);
            if ((uVar10 & 0xffffffff) == 0) {
              uVar12 = 0;
            }
            else {
              uVar12 = func_0x822b3220(uVar10,iVar4,param_2,0);
            }
            uVar10 = func_0x82220188(0x58);
            if ((uVar10 & 0xffffffff) == 0) {
              uVar1 = 0;
            }
            else {
              uVar1 = func_0x822b3bf8(uVar10,*(undefined4 *)(iVar5 + 0x18),uVar12);
            }
            uVar12 = (**(code **)(*piVar6 + 8))
                               (param_2,5,auStack_180,uVar12,uVar1,*(undefined4 *)(iVar5 + 0x30),
                                *(undefined4 *)(iVar5 + 0x38),*(undefined4 *)(iVar5 + 0x34));
          }
          else {
            iVar4 = (**(code **)(*piVar6 + 0x48))(param_2,uVar12);
            if ((iVar4 != 0) && (*(int *)(iVar4 + 4) == *(int *)(iVar5 + 0x18))) {
              (**(code **)(*piVar6 + 0x10))(param_2,uVar12,*(undefined4 *)(iVar5 + 0x30),1);
              (**(code **)(*piVar6 + 0x14))(param_2,uVar12,*(undefined4 *)(iVar5 + 0x38),1);
              (**(code **)(*piVar6 + 0x18))(param_2,uVar12,*(undefined4 *)(iVar5 + 0x34),1);
            }
          }
        }
        iVar5 = *(int *)(iVar5 + 0x28);
        uVar10 = 0;
        if (iVar5 - 3U < 6) {
          if (((iVar5 == 4) || (iVar5 == 5)) || ((iVar5 != 6 && ((iVar5 != 7 && (iVar5 == 3)))))) {
            uVar13 = 0;
          }
          else {
            uVar13 = 1;
          }
          if ((((DAT_83574a08 != 0) && (uVar13 < 10)) &&
              (*(int *)((uVar13 + 0x5f) * 4 + DAT_83574a08) != 0)) &&
             (iVar5 = func_0x82b56040(), iVar5 != 0)) {
            uVar10 = (ulonglong)*(uint *)(uVar13 * 0x18 + iVar3 + 0x40);
          }
        }
        if ((int)uVar12 != -1) {
          uVar2 = func_0x822bcc10(iVar3,*(undefined4 *)lVar14);
          local_1f0[0] = 0;
          uVar11 = -(ulonglong)(*(char *)(iVar9 + (int)param_3 + 0x779) != '\0') & 0x800;
          iVar5 = (**(code **)(*piVar6 + 0x54))(param_2,uVar12,local_1f0);
          if (iVar5 == 1) {
            uVar2 = (ulonglong)local_1f0[0] & 0x7ff | uVar2;
            uVar11 = (ulonglong)local_1f0[0] & 0x800 | uVar11;
          }
          (**(code **)(*piVar6 + 0x50))(param_2,uVar12,uVar11 | uVar2 | (uVar10 & 0xfff) << 0xc);
        }
      }
      func_0x822a3d68(param_3,2,uVar12);
      iVar9 = iVar9 + 1;
      piVar8 = piVar8 + 1;
      lVar14 = lVar14 + 4;
    } while (iVar9 < 0x18);
  }
  return;
}

