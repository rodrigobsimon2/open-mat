// rea decompile_all
// name: FUN_82eb13a8
// address: 0x82eb13a8
// body: available
// range: 0x82eb13a8-0x82eb143f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 942ebbcf1a5ab41cce315fcd996b5bcbeda9ec1023765540973b41b3d9443aab
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_combat_probe/seeds.tsv (sha256 d64b20a8f839b4a45300b542d90bb1517f299274d98f0109a5977f2de52923b9: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82eb13a8(int param_1)

{
  int iVar1;
  int iVar2;
  
  if ((DAT_83532b84 != 0) &&
     (iVar1 = *(int *)(param_1 + 0x664), iVar2 = func_0x829f68d8(), iVar2 == iVar1)) {
    *(undefined4 *)(param_1 + 0x3cbc) = 0;
    *(undefined4 *)(param_1 + 0x3cc0) = 0;
    *(undefined4 *)(param_1 + 0x3cc4) = 0;
    *(undefined4 *)(param_1 + 0x3cd8) = 0;
    *(undefined4 *)(param_1 + 0x3cc8) = 0;
    *(undefined4 *)(param_1 + 0x3cdc) = 0;
    *(undefined4 *)(param_1 + 0x3ccc) = 0;
    *(undefined4 *)(param_1 + 0x3cd0) = 0;
    *(undefined4 *)(param_1 + 0x3cd4) = 0;
    *(undefined4 *)(param_1 + 0x3ce0) = 0;
    *(undefined4 *)(param_1 + 0x3ce4) = 0;
    func_0x82c61318(param_1);
  }
  FUN_82e74ee0(param_1);
  return;
}

