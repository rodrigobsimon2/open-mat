// rea decompile_all
// name: FUN_82e80460
// address: 0x82e80460
// body: available
// range: 0x82e80460-0x82e804e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1ae2e2a436242ab18b6ded52df4233eaa20c095efc9b6a5f85c32fe8576f7042
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_path_probe/seeds.tsv (sha256 ec1ee93677d0c369ac4362cc26ac693d54a960618626f65cdbf8750286a84b3a: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e80460(undefined4 *param_1,ulonglong param_2)

{
  *param_1 = &PTR_FUN_82158dd4;
  if (param_1[2] != 0) {
    func_0x8279dfd0(param_1[2],2);
  }
  param_1[2] = 0;
  *param_1 = &DAT_82158d44;
  if ((param_2 & 1) != 0) {
    func_0x8279dfd0(param_1,1);
  }
  return param_1;
}

