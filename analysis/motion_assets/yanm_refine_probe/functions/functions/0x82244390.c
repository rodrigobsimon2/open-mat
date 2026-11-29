// rea decompile_all
// name: FUN_82244390
// address: 0x82244390
// body: available
// range: 0x82244390-0x822443f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6c44eab37c2dee01acfce773da5ba586597ab25a888effc73941977a22fd4c18
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x822443dc to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x822443f4 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/yanm_refine_probe/seeds.tsv (sha256 9f111a933462ae1d92d8a7f59b428e9cab6ccd99a7f33b0364a199212393312a: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82244390(undefined8 param_1,uint *param_2,ulonglong param_3,longlong param_4)

{
  uint uVar1;
  undefined8 *puVar2;
  longlong lVar3;
  
  FUN_82efc908();
  uVar1 = param_2[1];
  lVar3 = (param_3 & 0x3fffffff) * 4 + (ulonglong)*param_2;
  FUN_8223ef48(param_4,lVar3);
  if ((int)param_3 + 1 < (int)uVar1) {
    FUN_8223ef48(param_4 + 0x10,lVar3 + 4);
    FUN_82efc958();
    return;
  }
  puVar2 = (undefined8 *)param_4;
  puVar2[2] = *puVar2;
  puVar2[3] = puVar2[1];
  FUN_82efc958();
  return;
}

