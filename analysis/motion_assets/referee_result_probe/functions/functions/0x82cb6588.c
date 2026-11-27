// rea decompile_all
// name: FUN_82cb6588
// address: 0x82cb6588
// body: available
// range: 0x82cb6588-0x82cb664b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 08d48c026bed7e9f6ba85b7781969f726cb50a8107b461d82467043fa1912d07
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cb6620 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cb663c to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cb6648 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_result_probe/seeds.tsv (sha256 e2c45094dd6d9c7b1d5f3a0934430af68b2a9569367e86f909b724a81c6a3139: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cb6588(undefined8 param_1,undefined8 param_2,undefined8 *param_3,ulonglong param_4)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  
  iVar2 = FUN_82efc908();
  func_0x82e7cef0(*(undefined4 *)(iVar2 + 0x7728),5);
  iVar2 = *(int *)(*(int *)(iVar2 + 0x7728) + 0x20);
  iVar1 = *(int *)(iVar2 + 0x10);
  if (iVar1 < 0) {
    FUN_82efc958(0);
    return;
  }
  if (iVar1 < *(int *)(iVar2 + 0xc)) {
    iVar2 = iVar1 * 0x40 + *(int *)(iVar2 + 8);
  }
  else {
    iVar2 = 0;
  }
  *param_3 = *(undefined8 *)(iVar2 + 0x10);
  param_3[1] = *(undefined8 *)(iVar2 + 0x18);
  if ((param_4 & 0xffffffff) != 0) {
    puVar3 = (undefined4 *)param_4;
    *puVar3 = 4;
    if (iVar1 < 5) {
      *puVar3 = 2;
      FUN_82efc958(1);
      return;
    }
    if (iVar1 < 10) {
      *puVar3 = 3;
    }
  }
  FUN_82efc958(1);
  return;
}

