// rea decompile_all
// name: entry
// address: 0x8223a410
// body: available
// range: 0x8223a410-0x8223a467 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ef31c75ba320ef8b356ba0255e39e92f8d89692246157c5969f13deca712b778
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_to_action_probe/seeds.tsv (sha256 d5569d5c7c702f93ebebf0cac29265b6640170145220ae1c935136e02ca12b80: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte * entry(int param_1,byte *param_2,uint param_3)

{
  if (param_1 != 0) {
    if (param_2 == (byte *)0x0) {
      param_2 = (byte *)(*(int *)(param_1 + 4) * 0x10 + *(int *)(param_1 + 8) + -0x10);
    }
    for (; *(byte **)(param_1 + 8) <= param_2; param_2 = param_2 + -0x10) {
      if (*param_2 == param_3) {
        return param_2;
      }
    }
  }
  return (byte *)0x0;
}

