// rea decompile_all
// name: FUN_8224e298
// address: 0x8224e298
// body: available
// range: 0x8224e298-0x8224e323 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 77fa4e92cdb1c2e9e33cff14d99b878fe5a35717cfa72bf5a8e25cc8518516e2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_yanm_probe/seeds.tsv (sha256 086f1654ff798ccf01f417884ca15830f9df7b034d4cfb566641a87bbe79c1a9: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_8224e298(undefined8 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_82efc90c();
  func_0x827a4840();
  if (((*(char *)(param_2 + 5) == '_') &&
      (iVar2 = FUN_82efe1c8(*(undefined1 *)(param_2 + 6)), iVar2 != 0)) &&
     (iVar2 = FUN_82efe1c8(*(undefined1 *)(param_2 + 7)), iVar2 != 0)) {
    *(undefined1 *)(iVar1 + 5) = *(undefined1 *)(param_2 + 6);
    *(undefined1 *)(iVar1 + 6) = *(undefined1 *)(param_2 + 7);
    *(undefined1 *)(iVar1 + 7) = 0x30;
  }
  else {
    *(undefined1 *)(iVar1 + 5) = 0x30;
    *(undefined1 *)(iVar1 + 6) = 0x30;
    *(undefined1 *)(iVar1 + 7) = 0x30;
  }
  return iVar1;
}

