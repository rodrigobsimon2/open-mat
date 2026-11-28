// rea decompile_all
// name: FUN_82ba1540
// address: 0x82ba1540
// body: available
// range: 0x82ba1540-0x82ba15cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ba1540(int param_1)

{
  short sVar1;
  int iVar2;
  
  if ((*(int *)(param_1 + 0xef0) != 0) && (iVar2 = func_0x822c1278(), iVar2 != 0)) {
    sVar1 = *(short *)(iVar2 + 2);
    if ((sVar1 == 8) || (sVar1 == 9)) {
      if (*(short *)(iVar2 + 10) == 0x269) {
        return 0;
      }
    }
    else if (((sVar1 == 6) || (sVar1 == 7)) && (*(short *)(iVar2 + 8) == 0x205)) {
      return 0;
    }
  }
  return 1;
}

