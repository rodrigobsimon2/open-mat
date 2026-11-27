// rea decompile_all
// name: FUN_82a77660
// address: 0x82a77660
// body: available
// range: 0x82a77660-0x82a776c3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8a4a6f7bfc0449b04d0ffaa551343aece06e40296b33f429d0e90f5e7013a9d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wazatbl_probe/seeds.tsv (sha256 bf81b7b256bf937bc1e9619a1416143ea8d3de986cddcfae8831fdfa8a6a6352: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_82a77660(int param_1,int param_2)

{
  char cVar1;
  bool bVar2;
  
  cVar1 = func_0x82ee8980(uRam83574a00);
  if (cVar1 == '\x14') {
    bVar2 = param_2 == *(int *)(param_1 + 0x18);
  }
  else {
    bVar2 = false;
  }
  return bVar2;
}

