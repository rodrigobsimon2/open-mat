// rea decompile_all
// name: FUN_82c1e458
// address: 0x82c1e458
// body: available
// range: 0x82c1e458-0x82c1e4db inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1101c03accdbea279499e8c938af76fe620799d631fd288bf2eb1beef717f63f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_commit_probe/seeds.tsv (sha256 eb9e12837f08baa51f333471d76252894714e3832a7f2e64be84881f17d36a8d: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82c1e458(int param_1,char param_2)

{
  char *pcVar1;
  int iVar2;
  double dVar3;
  
  iVar2 = 0;
  pcVar1 = (char *)(param_1 + 0xc50);
  do {
    if (*pcVar1 == param_2) {
      pcVar1 = (char *)(param_1 + 0xc50) + iVar2 * 0x10;
      if (pcVar1 != (char *)0x0) {
        return (double)*(ushort *)(pcVar1 + 2);
      }
      break;
    }
    iVar2 = iVar2 + 1;
    pcVar1 = pcVar1 + 0x10;
  } while (iVar2 < 6);
  dVar3 = (double)func_0x822428f8();
  return dVar3;
}

