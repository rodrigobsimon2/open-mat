// rea decompile_all
// name: FUN_82cb7468
// address: 0x82cb7468
// body: available
// range: 0x82cb7468-0x82cb74eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b21e41d04f94749a2750c6046079a9464ca59d49eef6139c651980aa92508a9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/post_bout_probe/seeds.tsv (sha256 8c90072c7c0ecbdd42a4fff443ff845f1e91a2013ad99238a23c64350a42844c: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_82cb7468(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if (*(int *)(param_1 + 0x7698) == 0) {
    uVar2 = *(undefined4 *)(param_1 + 0x751c);
  }
  else {
    uVar2 = *(undefined4 *)(param_1 + 0x7518);
  }
  iVar1 = func_0x822c2840(uVar2);
  if ((iVar1 == 0) || (uVar2 = 1, *(short *)(iVar1 + 2) != 5)) {
    uVar2 = 0;
  }
  *(undefined4 *)(param_1 + 0x76b8) = uVar2;
  if (*(int *)(param_1 + 0x7724) != 0) {
    *(uint *)(param_1 + 0x76b8) = (uint)LZCOUNT(*(undefined4 *)(param_1 + 0x76b8)) >> 5;
  }
  return *(undefined4 *)(param_1 + 0x76b8);
}

