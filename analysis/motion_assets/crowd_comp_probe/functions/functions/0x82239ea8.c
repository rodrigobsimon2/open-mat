// rea decompile_all
// name: FUN_82239ea8
// address: 0x82239ea8
// body: available
// range: 0x82239ea8-0x82239f17 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 26390b7d8dd9a22cea7402cc93b1ef1b020d398c544655c0aa0e814b02c704ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_comp_probe/seeds.tsv (sha256 12fedae8044153aade6f35872d2f828df4cb6543bfaf9b7a06df61013e78bb86: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_82239ea8(int param_1,int param_2)

{
  int iVar1;
  longlong lVar2;
  
  if (((-1 < param_2) && (param_2 <= *(int *)(param_1 + 0x10))) && (*(int *)(param_1 + 8) != 0)) {
    iVar1 = *(int *)(param_2 * 4 + *(int *)(param_1 + 8));
    if (iVar1 != 0) {
      lVar2 = func_0x82249d90(iVar1);
      return lVar2 != 0;
    }
  }
  return false;
}

