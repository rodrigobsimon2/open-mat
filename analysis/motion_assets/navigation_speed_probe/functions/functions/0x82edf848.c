// rea decompile_all
// name: FUN_82edf848
// address: 0x82edf848
// body: available
// range: 0x82edf848-0x82edf937 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 893e05a8581a716b453999ced2a638ca85e53d088ad53a94a10ece86669627fb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_speed_probe/seeds.tsv (sha256 d180b19869e6416da443554713b42af8b6a418e29bd5567652ac591b7ac804df: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82edf848(int *param_1,int param_2,int param_3)

{
  int iVar1;
  double dVar2;
  
  dVar2 = 1.0;
  iVar1 = (**(code **)(*param_1 + 0x180))();
  if (iVar1 == 0) {
    if (param_2 != 2) {
      return dVar2;
    }
  }
  else if (param_2 != 1) {
    return dVar2;
  }
  if (param_3 == 2) {
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      dVar2 = (double)*(float *)(DAT_83576fd0[1] + 0x1d4);
    }
    else {
      dVar2 = (double)*(float *)(*DAT_83576fd0 + 0x1d4);
    }
  }
  return dVar2;
}

