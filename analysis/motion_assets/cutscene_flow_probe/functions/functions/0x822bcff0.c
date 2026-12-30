// rea decompile_all
// name: FUN_822bcff0
// address: 0x822bcff0
// body: available
// range: 0x822bcff0-0x822bd0cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_822bcff0(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  if (((param_3 < 10) && (*(int *)(param_1 + 0x4c8) == 5)) && (*(int *)(param_1 + 0x444) != 0)) {
    iVar1 = *(int *)(param_3 * 0xc + param_1 + 0x44c);
    if (iVar1 != 0) {
      FUN_82efcac0(param_2,iVar1,0x3c);
      return 1;
    }
    *(undefined4 *)(param_2 + 0x10) = 0xffffffff;
    *(undefined4 *)(param_2 + 0x18) = 0;
    *(undefined4 *)(param_2 + 0x20) = 0;
    *(undefined4 *)(param_2 + 0xc) = 9999;
    *(undefined4 *)(param_2 + 0x14) = 0xffffffff;
    *(undefined4 *)(param_2 + 0x1c) = 0xfff;
    *(undefined4 *)(param_2 + 0x2c) = 0;
    *(undefined4 *)(param_2 + 0x24) = 0x19;
    *(undefined4 *)(param_2 + 0x28) = 0x20;
    *(undefined4 *)(param_2 + 0x30) = 0xffffffff;
    *(undefined4 *)(param_2 + 0x34) = 0xffffffff;
    *(undefined4 *)(param_2 + 0x38) = 0xffffffff;
    return 0;
  }
  return 0;
}

