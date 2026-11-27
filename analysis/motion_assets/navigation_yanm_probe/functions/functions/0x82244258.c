// rea decompile_all
// name: FUN_82244258
// address: 0x82244258
// body: available
// range: 0x82244258-0x822442bf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 77fa4e92cdb1c2e9e33cff14d99b878fe5a35717cfa72bf5a8e25cc8518516e2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_yanm_probe/seeds.tsv (sha256 086f1654ff798ccf01f417884ca15830f9df7b034d4cfb566641a87bbe79c1a9: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82244258(undefined8 param_1,uint *param_2,ulonglong param_3,longlong param_4)

{
  uint uVar1;
  undefined8 *puVar2;
  longlong lVar3;
  
  FUN_82efc908();
  uVar1 = param_2[1];
  lVar3 = (param_3 & 0x3fffffff) * 4 + (ulonglong)*param_2;
  func_0x8223edc8(param_4,lVar3);
  if ((int)param_3 + 1 < (int)uVar1) {
    func_0x8223edc8(param_4 + 0x10,lVar3 + 4);
  }
  else {
    puVar2 = (undefined8 *)param_4;
    puVar2[2] = *puVar2;
    puVar2[3] = puVar2[1];
  }
  return;
}

