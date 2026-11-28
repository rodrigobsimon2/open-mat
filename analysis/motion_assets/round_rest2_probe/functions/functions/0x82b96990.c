// rea decompile_all
// name: FUN_82b96990
// address: 0x82b96990
// body: available
// range: 0x82b96990-0x82b96a7f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b96990(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = (**(code **)(*param_1 + 0xbc))();
  if (((iVar2 < 0) || (9 < iVar2)) ||
     (iVar2 = *(int *)((iVar2 + 0x5f) * 4 + iRam83574a08), iVar2 == 0)) {
    return 0;
  }
  iVar1 = param_1[0x158e];
  iVar2 = *(int *)(iVar2 + 0x5638);
  if (iVar1 != 0x41303000) {
    if ((iVar1 != 0x4f303000) && (iVar1 != 0x4f303200)) {
      return 0;
    }
    if (iVar2 == 0x41303000) {
      return 1;
    }
  }
  if ((iVar2 != 0x4f303000) && (iVar2 != 0x4f303200)) {
    return 0;
  }
  return 1;
}

