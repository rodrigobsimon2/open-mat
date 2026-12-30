// rea decompile_all
// name: FUN_822bcb18
// address: 0x822bcb18
// body: available
// range: 0x822bcb18-0x822bcc0f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bcb18(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  ulonglong uVar10;
  int *piVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  longlong lVar15;
  int iVar16;
  
  iVar4 = FUN_82efc904();
  iVar13 = 0;
  if (0 < *(int *)(iVar4 + 0xc)) {
    iVar14 = 0x60;
    do {
      lVar15 = 4;
      iVar16 = iVar14;
      do {
        iVar1 = *(int *)(iVar4 + 0x18);
        uVar10 = (ulonglong)*(uint *)(iVar16 + iVar1);
        if (0 < (int)*(uint *)(iVar16 + iVar1)) {
          iVar6 = 0;
          iVar7 = 0;
          pcVar5 = (char *)(iVar1 + 0x4c);
          do {
            if (*pcVar5 == '\0') {
              uVar9 = 0;
              piVar11 = (int *)(*(int *)(iVar4 + 0x444) + iVar7);
              iVar2 = *piVar11;
              if (((iVar2 != 0) && (iVar3 = piVar11[1], iVar3 != 0)) &&
                 (uVar8 = (uint)*(ushort *)(iVar2 + 2), uVar8 != 0)) {
                uVar12 = 0;
                do {
                  if (*(int *)(uVar12 * 0x40 + iVar3 + 0x3c) == 0) {
                    uVar9 = uVar9 + 1 & 0xffff;
                  }
                  uVar12 = uVar12 + 1 & 0xffff;
                } while (uVar12 < uVar8);
              }
              iVar6 = uVar9 + iVar6;
            }
            else {
              iVar6 = iVar6 + 1;
            }
            pcVar5 = pcVar5 + 0x88;
            iVar7 = iVar7 + 8;
            uVar10 = uVar10 - 1;
          } while (uVar10 != 0);
          *(int *)(iVar16 + iVar1) = iVar6;
        }
        lVar15 = lVar15 + -1;
        iVar16 = iVar16 + 4;
      } while (lVar15 != 0);
      iVar13 = iVar13 + 1;
      iVar14 = iVar14 + 0x88;
    } while (iVar13 < *(int *)(iVar4 + 0xc));
  }
  return;
}

