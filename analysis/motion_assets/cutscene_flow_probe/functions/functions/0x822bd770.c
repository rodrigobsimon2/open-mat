// rea decompile_all
// name: FUN_822bd770
// address: 0x822bd770
// body: available
// range: 0x822bd770-0x822bda13 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bd770(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  ulonglong uVar2;
  bool bVar3;
  int iVar5;
  uint uVar6;
  int *piVar7;
  longlong lVar4;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  uint *puVar15;
  
  iVar5 = FUN_82efc8fc();
  *(undefined4 *)(iVar5 + 0x4c8) = 5;
  if ((*(int *)(iVar5 + 0x438) == 0) && ((param_2 & 0xffffffff) != 0)) {
    bVar3 = false;
    iVar8 = 0;
    if (0 < *(int *)(iVar5 + 0xc)) {
      iVar11 = 0;
      do {
        if (bVar3) break;
        iVar14 = iVar11 + *(int *)(iVar5 + 0x444);
        uVar6 = func_0x822bb478(iVar14);
        iVar9 = 0;
        if ((uVar6 & 0xffff) != 0) {
          iVar10 = 0;
          do {
            if (bVar3) break;
            iVar1 = *(int *)(iVar14 + 4);
            iVar13 = 0;
            if (*(char *)(*(int *)(iVar1 + iVar10) + 2) != '\0') {
              iVar12 = 0;
              do {
                if (*(byte *)(*(int *)(iVar1 + iVar10 + 0xc) + iVar12 + 3) < 0x80) {
                  bVar3 = true;
                  break;
                }
                iVar13 = iVar13 + 1;
                iVar12 = iVar12 + 0x10;
              } while (iVar13 < (int)(uint)*(byte *)(*(int *)(*(int *)(iVar11 + *(int *)(iVar5 + 
                                                  0x444) + 4) + iVar10) + 2));
            }
            iVar9 = iVar9 + 1;
            iVar10 = iVar10 + 0x40;
          } while (iVar9 < (int)(uVar6 & 0xffff));
        }
        iVar8 = iVar8 + 1;
        iVar11 = iVar11 + 8;
      } while (iVar8 < *(int *)(iVar5 + 0xc));
      if ((bVar3) &&
         (piVar7 = (int *)(**(code **)(*(int *)param_2 + 0x10))(param_2,0xffffffff8200f45c),
         piVar7 != (int *)0x0)) {
        puVar15 = (uint *)((int)piVar7 + *piVar7 + 8);
        uVar6 = *(uint *)((int)piVar7 + *piVar7 + 4);
        *(uint *)(iVar5 + 0x434) = uVar6;
        if (0 < (int)uVar6) {
          lVar4 = ((ulonglong)uVar6 & 0x1fffffff) << 3;
          if (0x1fffffff < uVar6) {
            lVar4 = -1;
          }
          iVar8 = func_0x827a9df0(lVar4);
          *(int *)(iVar5 + 0x438) = iVar8;
          if (iVar8 != 0) {
            iVar11 = 0;
            iVar9 = 0;
            if (0 < *(int *)(iVar5 + 0x434)) {
              iVar14 = 0;
              do {
                uVar6 = *puVar15;
                iVar9 = iVar9 + 1;
                puVar15 = puVar15 + 1;
                *(uint *)(iVar14 + iVar8) = uVar6;
                *(int *)(iVar14 + *(int *)(iVar5 + 0x438) + 4) = iVar11;
                iVar8 = *(int *)(iVar5 + 0x438);
                piVar7 = (int *)(iVar14 + iVar8);
                iVar14 = iVar14 + 8;
                iVar11 = *piVar7 + iVar11;
              } while (iVar9 < *(int *)(iVar5 + 0x434));
            }
            uVar6 = *puVar15;
            *(uint *)(iVar5 + 0x43c) = uVar6;
            if (-1 < (int)uVar6) {
              uVar2 = (ulonglong)uVar6;
              if (uVar2 < 0x15555556) {
                lVar4 = (uVar2 + (uVar2 & 0x7fffffff) * 2 & 0x3fffffff) << 2;
              }
              else {
                lVar4 = -1;
              }
              iVar8 = func_0x827a9df0(lVar4);
              *(int *)(iVar5 + 0x440) = iVar8;
              if (iVar8 != 0) {
                iVar8 = 0;
                if (0 < *(int *)(iVar5 + 0x43c)) {
                  iVar11 = 0;
                  do {
                    puVar15 = puVar15 + 1;
                    iVar8 = iVar8 + 1;
                    *(uint *)(*(int *)(iVar5 + 0x440) + iVar11) = *puVar15;
                    *(undefined4 *)(*(int *)(iVar5 + 0x440) + iVar11 + 4) = 0;
                    iVar9 = *(int *)(iVar5 + 0x440) + iVar11;
                    iVar11 = iVar11 + 0xc;
                    *(undefined4 *)(iVar9 + 8) = 0;
                  } while (iVar8 < *(int *)(iVar5 + 0x43c));
                }
                *(undefined4 *)(iVar5 + 0x4c8) = 2;
                return;
              }
              iVar8 = *(int *)(iVar5 + 0x438);
            }
            if (iVar8 != 0) {
              func_0x8279dfd0(iVar8,2);
            }
            *(undefined4 *)(iVar5 + 0x438) = 0;
            *(undefined4 *)(iVar5 + 0x43c) = 0;
          }
        }
        *(undefined4 *)(iVar5 + 0x434) = 0;
      }
    }
  }
  return;
}

