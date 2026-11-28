// rea decompile_all
// name: FUN_82b7e188
// address: 0x82b7e188
// body: available
// range: 0x82b7e188-0x82b7e26f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_82b7e188(void)

{
  int *piVar1;
  
  piVar1 = (int *)FUN_82efc90c();
  if (iRam8333a370 == 0) {
    piVar1[0xb9] = 0;
  }
  if ((DAT_83574900 < 4) || (5 < DAT_83574900)) {
    if (((piVar1[0xed2] & 1U) == 0) && (iRam83574928 == 0)) {
      (**(code **)(*piVar1 + 0x60))(piVar1,0x26,0xffffffffffffffff,0xffffffffffffffff,0);
    }
    if ((piVar1[0xed2] & 1U) != 0) {
      if ((_DAT_83574960 & 0x20000) == 0) {
        piVar1[0xb0] = 0;
      }
      return 1;
    }
  }
  return 0;
}

