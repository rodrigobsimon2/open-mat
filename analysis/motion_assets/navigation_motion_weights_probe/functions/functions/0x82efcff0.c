// rea decompile_all
// name: FUN_82efcff0
// address: 0x82efcff0
// body: available
// range: 0x82efcff0-0x82efd043 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 51c90e607454e6e1c2aa41673657ca07efe5c92eeb320b030becc2fc75ceb184
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_weights_probe/seeds.tsv (sha256 0d29c2fc7e4289891e26c675512f04299e241d195f247e1a57e9ab2560a363fa: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82efcff0(void)

{
  undefined8 uVar1;
  
  puRam835ac54c = (undefined4 *)func_0x82f07e40(0x20,4);
  puRam835ac550 = puRam835ac54c;
  if (puRam835ac54c == (undefined4 *)0x0) {
    uVar1 = 0x18;
  }
  else {
    uVar1 = 0;
    *puRam835ac54c = 0;
  }
  return uVar1;
}

