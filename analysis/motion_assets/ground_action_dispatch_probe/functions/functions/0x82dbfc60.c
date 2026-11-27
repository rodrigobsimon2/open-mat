// rea decompile_all
// name: entry
// address: 0x82dbfc60
// body: available
// range: 0x82dbfc60-0x82dbfcef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 664c325d7d5728f5b5a884a7f867376f37603bc6075abf63684c8455aaf139b0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_action_dispatch_probe/seeds.tsv (sha256 b3ec1602aa97b661d71d62ed2ebfdee315c9fcc6b7aa8a768681afb6a413310d: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 entry(undefined8 param_1,int param_2)

{
  undefined8 uVar1;
  int iVar2;
  undefined1 auStack_60 [80];
  
  if (*(int *)(param_2 + 0x6c38) != 0) {
    uVar1 = func_0x82b9a478(param_2,0);
    return uVar1;
  }
  FUN_82efcac0(auStack_60,(ulonglong)*(uint *)(param_2 + 0x6ee4) + 0x330,0x50);
  iVar2 = func_0x822c1278(param_2,auStack_60);
  if ((iVar2 == 0) || (uVar1 = 1, *(short *)(iVar2 + 4) != 0x1f5)) {
    uVar1 = 0;
  }
  return uVar1;
}

