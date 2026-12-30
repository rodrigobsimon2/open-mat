// rea decompile_all
// name: FUN_822bc578
// address: 0x822bc578
// body: available
// range: 0x822bc578-0x822bc8a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_822bc578(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  bool bVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  undefined4 *puVar10;
  int iVar11;
  int iVar12;
  undefined4 *puVar13;
  int iVar14;
  int iVar15;
  longlong lVar16;
  
  iVar6 = FUN_82efc8d8();
  if (((param_2 & 0xffffffff) != 0) && ((param_3 & 0xffffffff) != 0)) {
    iVar3 = (int)param_3;
    if ((*(int *)(iVar3 + 0x30) < *(int *)(iVar3 + 0x38)) &&
       (*(int *)(iVar3 + 0x30) < *(int *)(iVar3 + 0x34))) {
      if (*(int *)param_2 == 0) {
        func_0x828d33f0(param_2);
      }
      puVar13 = (undefined4 *)((int *)param_2)[1];
      puVar10 = (undefined4 *)0x0;
      iVar9 = 1;
      bVar5 = false;
      if (puVar13 != (undefined4 *)0x0) {
        do {
          if ((((*(int *)(iVar3 + 0xc) == puVar13[3]) && (*(int *)(iVar3 + 0x10) == puVar13[4])) &&
              (*(int *)(iVar3 + 0x14) == puVar13[5])) ||
             ((*(int *)(iVar3 + 0x18) == puVar13[6] && (*(int *)(iVar3 + 0x18) != 0)))) {
            iVar8 = *(int *)(iVar6 + 0xc);
            iVar14 = 0;
            iVar11 = 0;
            iVar12 = 0;
            if (0 < iVar8) {
              uVar1 = *(uint *)(iVar6 + 0x444);
              lVar16 = 0;
              iVar15 = *(int *)(iVar3 + 0x34);
              do {
                uVar7 = func_0x822bb478(lVar16 + (ulonglong)uVar1);
                iVar14 = (uVar7 & 0xffff) + iVar14;
                iVar12 = iVar11;
                if (iVar15 < iVar14) break;
                iVar11 = iVar11 + 1;
                lVar16 = lVar16 + 8;
                iVar12 = 0;
              } while (iVar11 < iVar8);
            }
            iVar15 = 0;
            iVar14 = 0;
            iVar11 = 0;
            if (0 < iVar8) {
              uVar1 = *(uint *)(iVar6 + 0x444);
              lVar16 = 0;
              iVar2 = *(int *)(iVar3 + 0x38);
              do {
                uVar7 = func_0x822bb478(lVar16 + (ulonglong)uVar1);
                iVar15 = (uVar7 & 0xffff) + iVar15;
                iVar11 = iVar14;
                if (iVar2 < iVar15) break;
                iVar14 = iVar14 + 1;
                lVar16 = lVar16 + 8;
                iVar11 = 0;
              } while (iVar14 < iVar8);
            }
            if (iVar12 <= iVar11) {
              iVar8 = iVar12 * 0x22;
              do {
                if (((*(uint *)((iVar8 + *(int *)(iVar3 + 0x10) + 8) * 4 + *(int *)(iVar6 + 0x18)) &
                     1 << (puVar13[10] & 0x3f)) != 0) && (puVar13[10] != *(uint *)(iVar3 + 0x28))) {
                  iVar9 = 0;
                  goto LAB_822bc844;
                }
                iVar12 = iVar12 + 1;
                iVar8 = iVar8 + 0x22;
              } while (iVar12 <= iVar11);
            }
            if (iVar9 != 0) {
              bVar4 = false;
              iVar8 = *(int *)(iVar3 + 0x34);
              if ((int)puVar13[0xd] < iVar8) {
LAB_822bc7a4:
                puVar10 = puVar13;
                if (iVar8 <= (int)puVar13[0xe]) {
                  puVar13[0xe] = iVar8 + -1;
                }
              }
              else if (*(int *)(iVar3 + 0x38) < (int)puVar13[0xe]) {
                if ((int)puVar13[0xd] < iVar8) goto LAB_822bc7a4;
                bVar4 = true;
              }
              else {
                bVar4 = true;
                func_0x822c9910(param_2,puVar13,param_3);
                (**(code **)*puVar13)(puVar13,1);
                puVar13 = (undefined4 *)0x0;
                bVar5 = true;
              }
              *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x34) + -1;
              if (bVar4) break;
            }
          }
          else {
            iVar8 = *(int *)(iVar3 + 0x38);
            if (iVar8 < puVar13[0xd] + -1) {
              if ((int)puVar13[0xc] <= iVar8) {
                puVar13[0xc] = iVar8 + 1;
              }
              break;
            }
            iVar8 = puVar13[0xe];
            if (*(int *)(iVar3 + 0x34) <= iVar8) {
              return 0;
            }
            puVar10 = puVar13;
            if (*(int *)(iVar3 + 0x30) <= iVar8) {
              *(int *)(iVar3 + 0x30) = iVar8;
            }
          }
LAB_822bc844:
          puVar13 = (undefined4 *)puVar13[1];
        } while (puVar13 != (undefined4 *)0x0);
        if (iVar9 == 0) {
          return 0;
        }
        if (bVar5) {
          return iVar9;
        }
        if (puVar10 != (undefined4 *)0x0) {
          func_0x822c90f8(param_2,puVar10,param_3);
          return iVar9;
        }
      }
      func_0x822c96f8(param_2,0,param_3);
      return iVar9;
    }
  }
  return 0;
}

