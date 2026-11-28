// rea decompile_all
// name: FUN_82ede3c0
// address: 0x82ede3c0
// body: available
// range: 0x82ede3c0-0x82ede477 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0b0ea4fc863b563e7c00e0b3e8326c5413e643027c43bb5e75121ddafb96da9f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_factor_probe/seeds.tsv (sha256 e3a2521c791ba0c477cede1bdb5ce45917ce3b184b7b8a1f516940f03da979bf: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82ede3c0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    iVar1 = DAT_83576fd0[1];
  }
  else {
    iVar1 = *DAT_83576fd0;
  }
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    iVar2 = DAT_83576fd0[1];
  }
  else {
    iVar2 = *DAT_83576fd0;
  }
  if (param_2 != 0) {
    return (double)(((float)(longlong)param_1 / (float)(longlong)param_2) * *(float *)(iVar2 + 0xac)
                   + *(float *)(iVar1 + 0xa8));
  }
  return (double)(*(float *)(iVar2 + 0xac) * 0.0 + *(float *)(iVar1 + 0xa8));
}

