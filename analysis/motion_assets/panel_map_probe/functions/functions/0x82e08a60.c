// rea decompile_all
// name: FUN_82e08a60
// address: 0x82e08a60
// body: available
// range: 0x82e08a60-0x82e08af7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a85ffcf264fe39e6c10b908c5d906c327a23117b8ae8fbf2e025072c84f20854
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/panel_map_probe/seeds.tsv (sha256 e1d06a9490c1a17c48f5bac2b49e2d658a8e03d536ece74ae5fdaf36512ad3aa: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e08a60(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  uRam8333a3d4 = param_1[0x17];
  *param_1 = &UNK_821565d4;
  puVar1 = (undefined4 *)param_1[0x33];
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  puVar1 = (undefined4 *)param_1[0x32];
  param_1[0x33] = 0;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  param_1[0x32] = 0;
  return;
}

