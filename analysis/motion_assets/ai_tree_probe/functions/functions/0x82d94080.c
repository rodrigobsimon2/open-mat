// rea decompile_all
// name: FUN_82d94080
// address: 0x82d94080
// body: available
// range: 0x82d94080-0x82d9413f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 055b7e3a179519bdc1f0dd03f164d0b26e7ae5be75e721640722c1603f457c50
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ai_tree_probe/seeds.tsv (sha256 73699ca58ecaef098535245f5c3254dd9d287c1de09921511bbbdb74bed393ba: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d94080(int param_1)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  undefined1 auStack_40 [40];
  
  if (*(char *)(param_1 + 0x8c) != '\0') {
    DAT_83532b60 = 0;
    func_0x827a8198(auStack_40,*(undefined4 *)(DAT_83574a68 + 0x38),0);
    iVar2 = func_0x82c67238(auStack_40,param_1 + 0x8c);
    iVar1 = *(int *)(param_1 + 0x24);
    iVar5 = 0;
    if (0 < *(int *)(iVar1 + 8)) {
      iVar4 = 0;
      pcVar3 = (char *)(iVar2 + 2);
      do {
        iVar5 = iVar5 + 1;
        pcVar3 = pcVar3 + 0x30;
        iVar1 = *(int *)(iVar1 + 4) + iVar4;
        iVar4 = iVar4 + 0x34;
        *(int *)(iVar1 + 0x20) = (int)*pcVar3;
        iVar1 = *(int *)(param_1 + 0x24);
      } while (iVar5 < *(int *)(iVar1 + 8));
    }
    func_0x827a8250(auStack_40);
  }
  return;
}

