// rea decompile_all
// name: FUN_828d58e0
// address: 0x828d58e0
// body: available
// range: 0x828d58e0-0x828d5967 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_828d58e0(undefined8 param_1,int param_2)

{
  undefined4 *puVar1;
  undefined2 *puVar2;
  undefined4 *apuStack_20 [2];
  
  func_0x82868cc0(4);
  puVar1 = (undefined4 *)func_0x82868cd0(0x18);
  apuStack_20[0] = puVar1;
  func_0x82868cc0(0);
  func_0x828d56a8(param_2);
  *puVar1 = *(undefined4 *)(param_2 + 4);
  puVar2 = (undefined2 *)func_0x828930d8(param_2 + 8);
  *(undefined2 *)(puVar1 + 1) = *puVar2;
  func_0x8289ef58(0xffffffff8332476c,apuStack_20);
  return puVar1;
}

