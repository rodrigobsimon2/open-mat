// rea decompile_all
// name: FUN_827e8490
// address: 0x827e8490
// body: available
// range: 0x827e8490-0x827e85b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_827e8490(undefined8 param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  longlong lVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  lVar3 = FUN_82efc8f4();
  iVar2 = *(int *)(DAT_83577bac + 8);
  if (iVar2 != 0) {
    iVar7 = -1;
    sVar4 = -1;
    if (0 < *(int *)(iVar2 + 0xc)) {
      iVar6 = 0;
      do {
        iVar8 = iVar6 * 0x10 + iVar2;
        if (param_2 == 0) {
          bVar1 = *(char *)(iVar8 + 0x13) == '\x01';
        }
        else {
          bVar1 = *(char *)(iVar8 + 0x13) == '\0';
        }
        if (bVar1) {
          sVar4 = func_0x827e7f30(*(undefined2 *)(iVar8 + 0x18),lVar3 + 0xb0);
          sVar5 = func_0x827e7f30(*(undefined2 *)(iVar8 + 0x1c),lVar3 + 0xb0);
          if ((*(short *)(iVar8 + 0x1a) <= sVar4) && (*(short *)(iVar8 + 0x1e) <= sVar5)) {
            if ((short)iVar7 == -1) {
              iVar7 = iVar6;
            }
            if (*(char *)((short)iVar7 * 0x10 + iVar2 + 0x12) < *(char *)(iVar8 + 0x12)) {
              iVar7 = iVar6;
            }
          }
        }
        sVar4 = (short)iVar7;
        sVar5 = (short)iVar6 + 1;
        iVar6 = (int)sVar5;
      } while ((int)sVar5 < *(int *)(iVar2 + 0xc));
    }
    if (sVar4 != -1) {
      return *(undefined4 *)(sVar4 * 0x10 + iVar2 + 0x14);
    }
  }
  return 0;
}

