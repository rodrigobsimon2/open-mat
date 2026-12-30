// rea decompile_all
// name: FUN_822c2620
// address: 0x822c2620
// body: available
// range: 0x822c2620-0x822c2793 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_822c2620(undefined8 param_1,ulonglong param_2,longlong param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  longlong lVar13;
  
  FUN_82efc8ec();
  if ((param_2 & 0xffffffff) == 0) {
    param_3 = 0;
  }
  else {
    bVar4 = false;
    bVar5 = false;
    lVar10 = 0;
    lVar11 = 0;
    if (0 < (int)param_3) {
      iVar9 = 0x18;
      lVar12 = param_2 + 0x58;
      do {
        piVar2 = (int *)lVar12;
        bVar6 = false;
        if (piVar2[-0x15] < 0) {
          if (*piVar2 != 0) {
            bVar5 = true;
          }
          if (piVar2[-4] == 0) {
            bVar6 = true;
            lVar10 = lVar10 + 1;
          }
        }
        else if (*piVar2 == 0) {
          if (bVar4) {
            piVar2[-0x13] = 0;
          }
        }
        else {
          bVar4 = true;
          piVar2[1] = 1;
        }
        if (((bVar5) && (!bVar6)) ||
           (((piVar2[-0x16] == 500 || (piVar2[-0x16] == 0x9c4)) && (!bVar6)))) {
          piVar2[1] = 1;
          bVar5 = false;
        }
        iVar7 = 0;
        lVar13 = 4;
        do {
          iVar8 = (iVar9 + iVar7) * 4;
          iVar3 = (int)param_2;
          iVar1 = *(int *)(iVar8 + iVar3);
          if (iVar1 < 0) {
            if ((int)lVar11 < iVar1) goto LAB_822c2738;
          }
          else if ((int)lVar11 < iVar1) {
LAB_822c2738:
            *(int *)(iVar8 + iVar3) = iVar1 - (int)lVar10;
          }
          else {
            *(undefined4 *)(iVar8 + iVar3) = 0xffffffff;
          }
          iVar7 = iVar7 + 1;
          lVar13 = lVar13 + -1;
        } while (lVar13 != 0);
        if ((0 < (int)lVar10) && (!bVar6)) {
          if (-1 < lVar11 - lVar10) {
            FUN_82efcac0((lVar11 - lVar10) * 0x88 + param_2,lVar12 + -0x58,0x88);
          }
        }
        lVar11 = lVar11 + 1;
        iVar9 = iVar9 + 0x22;
        lVar12 = lVar12 + 0x88;
      } while ((int)lVar11 < (int)param_3);
    }
    param_3 = param_3 - lVar10;
  }
  return param_3;
}

