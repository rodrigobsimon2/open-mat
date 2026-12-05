// rea decompile_all
// name: FUN_82b9c7e8
// address: 0x82b9c7e8
// body: available
// range: 0x82b9c7e8-0x82b9c86f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82b9c7e8(undefined8 param_1,undefined4 *param_2)

{
  int iVar2;
  ulonglong uVar1;
  
  iVar2 = param_2[1];
  if (iVar2 != 1) {
    if (iVar2 == 2) {
      iVar2 = func_0x82b994e8();
      if ((iVar2 != 0) && (*(char *)(iVar2 + 0x1c) == '\0')) {
        return (ulonglong)*(uint *)(iVar2 + 0x14);
      }
    }
    else if (iVar2 == 3) {
      uVar1 = func_0x82ef2b40(DAT_8357776c,*param_2);
      return uVar1;
    }
  }
  return 0;
}

