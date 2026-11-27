// rea decompile_all
// name: FUN_82efae98
// address: 0x82efae98
// body: available
// range: 0x82efae98-0x82efaf07 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62fceea403996ab7176db317392efe8192c49c846b799aa09a5f9680c7d21747
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/role_flag_probe/seeds.tsv (sha256 eff2d6c91f2aa94fb55d0a5d4006f5a37227e56cace29692955f5bb6129f52ac: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82efae98(int *param_1,int param_2,uint *param_3)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  *param_3 = 0;
  if (0 < *param_1) {
    piVar1 = param_1 + 1;
    do {
      iVar2 = iVar2 + 1;
      if (*piVar1 == param_2) {
        if ((param_1[iVar2 * 2] & 0x7fffffffU) == 0x7fffffff) {
          return 0xffffffffffffffff;
        }
        *param_3 = (uint)param_1[iVar2 * 2] >> 0x1f;
        return (ulonglong)(uint)param_1[iVar2 * 2] & 0x7fffffff;
      }
      piVar1 = piVar1 + 2;
    } while (iVar2 < *param_1);
  }
  return 0xffffffffffffffff;
}

