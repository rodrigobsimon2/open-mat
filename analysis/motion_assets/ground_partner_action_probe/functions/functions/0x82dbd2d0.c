// rea decompile_all
// name: FUN_82dbd2d0
// address: 0x82dbd2d0
// body: available
// range: 0x82dbd2d0-0x82dbd357 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ebd6aa937fdd359da0966df0e2d0501091cae76db3549f63e4702db59174561
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_partner_action_probe/seeds.tsv (sha256 6468b79e381d3e8d1365d1d5d5818579435c92401bec75ced0799f671d36bae5: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82dbd2d0(undefined8 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = func_0x8279d3b0();
  if (iVar1 == 0) {
    puVar2 = (undefined4 *)func_0x8279dd90(0x25,1);
  }
  else {
    puVar2 = (undefined4 *)func_0x8279cf88(0x244);
  }
  if (puVar2 == (undefined4 *)0x0) {
    puVar2 = (undefined4 *)0x0;
  }
  else {
    func_0x82dc0228(puVar2,param_1);
    puVar2[0x90] = 0;
    *puVar2 = &UNK_82152848;
  }
  return puVar2;
}

