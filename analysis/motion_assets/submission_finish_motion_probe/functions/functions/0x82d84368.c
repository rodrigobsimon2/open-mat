// rea decompile_all
// name: FUN_82d84368
// address: 0x82d84368
// body: available
// range: 0x82d84368-0x82d843cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7fa5978f264c8877b98de232f812fc1a9b3a971ec0f7c81c35087bb97f07b987
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_motion_probe/seeds.tsv (sha256 e83328d9cee993d8a308ef8e74c93d9e10e1fe177e7eec21b314d27f5472a248: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d84368(int param_1,int param_2)

{
  undefined4 uVar1;
  undefined1 auStack_20 [16];
  
  if (param_1 != 0) {
    if (param_2 == 0) {
      *(undefined4 *)(param_1 + 4) = 0xffffffff;
      return;
    }
    func_0x82ef11a8(auStack_20);
    uVar1 = func_0x82d82e30(auStack_20);
    *(undefined4 *)(param_1 + 4) = uVar1;
  }
  return;
}

