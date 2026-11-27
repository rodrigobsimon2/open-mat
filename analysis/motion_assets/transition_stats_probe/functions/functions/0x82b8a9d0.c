// rea decompile_all
// name: FUN_82b8a9d0
// address: 0x82b8a9d0
// body: available
// range: 0x82b8a9d0-0x82b8aa5b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f00c8933f4a00bf039576b61e6423535bd41d90e8e538f889efbd09a8eb1aaee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/transition_stats_probe/seeds.tsv (sha256 b54bd36194a38a6debfbb03e481d5f5cd5795d4b17806a6f268cce3e9f5578e6: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b8a9d0(int param_1,ulonglong param_2)

{
  func_0x8324bda4();
  *(undefined4 *)(param_1 + 0x1c) = 1;
  *(undefined4 *)
   ((int)((param_2 + 0x5e2 + (param_2 + 0x5e2 & 0x7fffffff) * 2 & 0xffffffff) << 2) + param_1) = 1;
  if ((int)param_2 == 0) {
    *(undefined4 *)(param_1 + 0x46a8) = 1;
  }
  else {
    *(undefined4 *)(param_1 + 0x469c) = 1;
  }
  *(undefined4 *)
   ((int)((param_2 + (param_2 & 0x1fffffff) * 8 & 0xffffffff) << 4) + param_1 + 0x456c) = 1;
  *(undefined4 *)(param_1 + 0x1c) = 0;
  func_0x8324bdb4(param_1);
  return;
}

