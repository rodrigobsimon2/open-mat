// rea decompile_all
// name: FUN_82e8fbe0
// address: 0x82e8fbe0
// body: available
// range: 0x82e8fbe0-0x82e8fc9b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ccf8853d90cae5ebd958ffe6c3463930b1e15c02fff87796222b68db1cc9680
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_gesture_probe/seeds.tsv (sha256 dbd0ce61646c9d40f719b9bc303ca92ea289161b9161aad27ac56e4ec6bb279e: 34 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 33 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e8fbe0(int param_1)

{
  ushort uVar1;
  undefined1 auStack_60 [24];
  undefined4 local_48;
  
  (**(code **)(**(int **)(param_1 + 0x5c) + 0x20c))(auStack_60);
  local_48 = (**(code **)(**(int **)(param_1 + 0x5c) + 0x180))();
  (**(code **)(**(int **)(param_1 + 0x5c) + 0x1fc))(*(int **)(param_1 + 0x5c),auStack_60);
  *(undefined4 *)(param_1 + 0x60) = 0;
  uVar1 = func_0x82ecf7e8(0x10,0);
  *(undefined4 *)(param_1 + 0x68) = 0;
  *(float *)(param_1 + 100) = (float)uVar1 * 1.5259022e-05 - 0.5;
  return;
}

