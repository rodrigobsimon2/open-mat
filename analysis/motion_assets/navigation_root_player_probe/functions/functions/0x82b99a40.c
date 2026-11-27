// rea decompile_all
// name: FUN_82b99a40
// address: 0x82b99a40
// body: available
// range: 0x82b99a40-0x82b99b17 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d432542687c9a4e352db95efd92f608551191b01ba67b1e37db9de9b5d335462
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_player_probe/seeds.tsv (sha256 f741489211662300ff031e53017eaf98847df97bd6658155bc62d01adda65390: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b99a40(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = FUN_82efc904();
  piVar1 = *(int **)(iVar2 + 0x7248);
  iVar4 = 0;
  if (0 < *piVar1) {
    iVar5 = 0;
    do {
      if ((*(char *)((int)piVar1 + iVar5 + 0xc) != '?') &&
         (iVar3 = func_0x82ef0df8((int)piVar1 + iVar5 + 0xc,0xffffffff82135170), iVar3 == 0)) {
        *(undefined1 *)(iVar5 + *(int *)(iVar2 + 0x7248) + 0xc) = 0x3f;
        *(undefined1 *)(iVar5 + *(int *)(iVar2 + 0x7248) + 0xd) = 0x3f;
        *(undefined1 *)(iVar5 + *(int *)(iVar2 + 0x7248) + 0xe) = 0x3f;
        *(undefined1 *)(iVar5 + *(int *)(iVar2 + 0x7248) + 0xf) = 0x3f;
        *(undefined1 *)(iVar5 + *(int *)(iVar2 + 0x7248) + 0x10) = 0x3f;
        *(undefined1 *)(iVar5 + *(int *)(iVar2 + 0x7248) + 0x11) = 0x3f;
        *(undefined1 *)(iVar5 + *(int *)(iVar2 + 0x7248) + 0x12) = 0x3f;
        *(undefined1 *)(iVar5 + *(int *)(iVar2 + 0x7248) + 0x13) = 0x3f;
      }
      piVar1 = *(int **)(iVar2 + 0x7248);
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + 0x20;
    } while (iVar4 < *piVar1);
  }
  return;
}

