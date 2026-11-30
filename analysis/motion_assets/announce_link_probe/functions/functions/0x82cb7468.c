// rea decompile_all
// name: FUN_82cb7468
// address: 0x82cb7468
// body: available
// range: 0x82cb7468-0x82cb74eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecaaa4e8694ea57a98206ed048a41dbccde00aaf02aadf105f92f0b2b1e4e7ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/announce_link_probe/seeds.tsv (sha256 ae3487d53ddb3222ecabfe65a6f3580085ae03a7d981c3a1663399067f810ab2: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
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

