// rea decompile_all
// name: FUN_82b7ee38
// address: 0x82b7ee38
// body: available
// range: 0x82b7ee38-0x82b7eefb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b7ee38(int param_1,uint param_2,int param_3)

{
  uint uVar1;
  
  if ((iRam83574928 == 0) || (iRam83574928 == 3)) {
    if (param_2 != 0xffffffff) {
      uVar1 = 1 << (param_2 & 0x3f);
      if ((*(uint *)(param_1 + 0x3cf0) & uVar1) == 0) {
        return;
      }
      uVar1 = *(uint *)(param_1 + 0x3cf0) & ~uVar1;
      *(uint *)(param_1 + 0x3cf0) = uVar1;
      if (uVar1 != 0) {
        return;
      }
    }
    if (param_3 != 0) {
      *(undefined4 *)(param_1 + 0x3cec) = 0;
      return;
    }
    func_0x82b46d18(0,param_1,0xffffffffffffffff,0,0);
    *(undefined4 *)(param_1 + 0x3cf0) = 0;
    *(undefined4 *)(param_1 + 0x3cf4) = 0;
  }
  return;
}

