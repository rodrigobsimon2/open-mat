// rea decompile_all
// name: FUN_82c88b70
// address: 0x82c88b70
// body: available
// range: 0x82c88b70-0x82c88c27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c88b70(int param_1)

{
  int iVar2;
  int iVar3;
  longlong lVar1;
  
  iVar2 = (**(code **)(**(int **)(param_1 + 0xbc) + 0xbc))();
  if ((iVar2 < 0) || (9 < iVar2)) {
    iVar2 = 0;
  }
  else {
    iVar2 = *(int *)((iVar2 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar3 = func_0x82c8be48(*(undefined4 *)(param_1 + 0xbc));
  if (((iVar3 != 0) && (iVar2 != 0)) && (iVar3 = func_0x82c8be48(iVar2), iVar3 != 0)) {
    lVar1 = func_0x82c8be48(*(undefined4 *)(param_1 + 0xbc));
    func_0x82e62060(lVar1 + 0x120);
    lVar1 = func_0x82c8be48(iVar2);
    func_0x82e62060(lVar1 + 0x120);
  }
  return;
}

