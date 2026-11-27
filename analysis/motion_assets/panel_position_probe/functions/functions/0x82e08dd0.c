// rea decompile_all
// name: FUN_82e08dd0
// address: 0x82e08dd0
// body: available
// range: 0x82e08dd0-0x82e08e43 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 55eeb93764e121c8085cc5025c4e69b6178cfb2c30ff719a9cc8fa8cca355c89
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/panel_position_probe/seeds.tsv (sha256 6068aaf2733a0ebe0ec136a3f8f5c7cd0a4e2dfd6e26914505a88a798dda0c81: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82e08dd0(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  int iVar2;
  
  if (*(int *)(param_1 + 8) != 1) {
    uVar1 = func_0x82e08928(param_2,param_3,param_4);
    *(int *)(param_1 + 0x68) = (int)uVar1;
    if ((((int)uVar1 != -1) && (*(int *)(param_1 + 0x28) != 0)) &&
       (iVar2 = func_0x82e089f8(uVar1,*(undefined4 *)(param_1 + 100)), iVar2 != 0)) {
      return 1;
    }
  }
  return 0;
}

