// rea decompile_all
// name: FUN_827a49e0
// address: 0x827a49e0
// body: available
// range: 0x827a49e0-0x827a4b27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6c44eab37c2dee01acfce773da5ba586597ab25a888effc73941977a22fd4c18
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x827a4b0c to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x827a4b24 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/yanm_refine_probe/seeds.tsv (sha256 9f111a933462ae1d92d8a7f59b428e9cab6ccd99a7f33b0364a199212393312a: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827a49e0(undefined8 param_1,ulonglong param_2,ulonglong param_3,int *param_4)

{
  int iVar1;
  int iVar3;
  int iVar4;
  undefined8 uVar2;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar3 = FUN_82efc8f0();
  iVar7 = 0;
  if (param_4 != (int *)0x0) {
    iVar7 = *param_4;
  }
  iVar8 = iVar7 + iVar3;
  iVar4 = FUN_827a4860(iVar8);
  iVar6 = *(int *)(iVar8 + 4);
  while (iVar4 == -1) {
    iVar6 = iVar6 + iVar8;
    iVar8 = iVar6 + 8;
    iVar4 = FUN_827a4860(iVar8);
    iVar6 = *(int *)(iVar6 + 0xc);
  }
  iVar1 = iVar6 + 0xf >> 4;
  uVar2 = func_0x8279df38(iVar1 << 4,0x10,0);
  FUN_82efcac0(uVar2,iVar8 + 8,*(undefined4 *)(iVar8 + 4));
  iVar8 = iVar8 + *(int *)(iVar8 + 4);
  iVar9 = iVar8 + 8;
  iVar6 = *(int *)(iVar8 + 0xc);
  uVar5 = FUN_827a4860(iVar9);
  if (uVar5 == 1) {
    FUN_827a48d0(iVar8 + 0x10,iVar6,uVar2);
    iVar7 = (iVar6 - iVar3) + iVar9 + 8;
  }
  else if (uVar5 == 7) {
    iVar7 = (iVar6 - iVar3) + iVar9 + 8;
  }
  else if ((uVar5 == 0) || (7 < uVar5)) {
    func_0x8279dfd0(uVar2,0);
    FUN_82efc940(0);
    return;
  }
  if ((param_2 & 0xffffffff) != 0) {
    *(int *)param_2 = iVar4;
  }
  if ((param_3 & 0xffffffff) != 0) {
    *(int *)param_3 = iVar1;
  }
  if (param_4 != (int *)0x0) {
    *param_4 = iVar7;
  }
  FUN_82efc940(uVar2);
  return;
}

