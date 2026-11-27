// rea decompile_all
// name: FUN_82c5f870
// address: 0x82c5f870
// body: available
// range: 0x82c5f870-0x82c5f943 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ef31c75ba320ef8b356ba0255e39e92f8d89692246157c5969f13deca712b778
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c5f8ac to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c5f940 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_to_action_probe/seeds.tsv (sha256 d5569d5c7c702f93ebebf0cac29265b6640170145220ae1c935136e02ca12b80: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c5f870(undefined8 param_1,uint param_2,undefined4 *param_3,int param_4,int param_5)

{
  int iVar2;
  undefined8 uVar1;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = FUN_82efc8f8();
  if (param_3 == (undefined4 *)0x0) {
    param_3 = *(undefined4 **)(iVar2 + 0x6ee4);
  }
  iVar2 = param_3[9];
  if (iVar2 == 0) {
    FUN_82efc948(0);
    return;
  }
  iVar4 = 0;
  iVar3 = 0;
  if (0 < *(int *)(iVar2 + 4)) {
    iVar5 = 0;
    do {
      if ((*(byte *)(*(int *)(iVar2 + 8) + iVar5) == param_2) &&
         (param_4 <= (int)(uint)*(ushort *)(*(int *)(iVar2 + 8) + iVar5 + 2))) {
        (**(code **)*param_3)(param_3);
        iVar4 = iVar4 + 1;
        if ((0 < param_5) && (param_5 <= iVar4)) break;
      }
      iVar3 = iVar3 + 1;
      iVar5 = iVar5 + 0x10;
    } while (iVar3 < *(int *)(iVar2 + 4));
  }
  if ((param_5 < 1) || (uVar1 = 0, param_5 == iVar4)) {
    uVar1 = 1;
  }
  FUN_82efc948(uVar1);
  return;
}

