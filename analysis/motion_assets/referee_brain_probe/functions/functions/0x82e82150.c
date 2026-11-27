// rea decompile_all
// name: FUN_82e82150
// address: 0x82e82150
// body: available
// range: 0x82e82150-0x82e82207 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1fad15869365f2b8afade26ed2202f9688443486c2303621e3c8da5a86a90038
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_brain_probe/seeds.tsv (sha256 480c2545935a63211de9ff8e92744455f773dbf84825e16df1373d80c178c738: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e82150(undefined8 param_1,int param_2)

{
  if (*(int *)(param_2 + 0x10) == 7) {
    if (*(int *)(param_2 + 0xb4) != -1) {
      func_0x827a1ef0();
    }
    if (*(int *)(param_2 + 0x2c) != 0) {
      func_0x827a1f78((undefined4 *)(param_2 + 0x2c));
    }
    *(undefined4 *)(param_2 + 8) = 0;
    *(undefined4 *)(param_2 + 4) = 0xffffffff;
    *(undefined4 *)(param_2 + 0xc) = 0xffffffff;
    *(undefined4 *)(param_2 + 0x10) = 0;
    *(undefined4 *)(param_2 + 0x14) = 0;
    *(undefined4 *)(param_2 + 0x18) = 0;
    *(undefined4 *)(param_2 + 0x1c) = 0;
    *(undefined4 *)(param_2 + 0x20) = 8;
    *(undefined4 *)(param_2 + 0x24) = 0;
    *(undefined4 *)(param_2 + 0x28) = 0xffffffff;
    *(undefined4 *)(param_2 + 0x2c) = 0;
    *(undefined4 *)(param_2 + 0xb0) = 0;
    *(undefined4 *)(param_2 + 0xb4) = 0xffffffff;
    FUN_82efca20(param_2 + 0x30,0,0x80);
  }
  return;
}

