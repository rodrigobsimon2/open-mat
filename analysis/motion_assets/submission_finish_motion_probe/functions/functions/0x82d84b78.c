// rea decompile_all
// name: FUN_82d84b78
// address: 0x82d84b78
// body: available
// range: 0x82d84b78-0x82d84c5b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7fa5978f264c8877b98de232f812fc1a9b3a971ec0f7c81c35087bb97f07b987
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d84c4c to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82d84c58 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_motion_probe/seeds.tsv (sha256 e83328d9cee993d8a308ef8e74c93d9e10e1fe177e7eec21b314d27f5472a248: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d84b78(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = (int *)FUN_82efc904();
  if (piVar1[1] != 0) {
    if ((int *)*piVar1 != (int *)0x0) {
      iVar2 = (**(code **)(*(int *)*piVar1 + 0xbc))();
      if ((-1 < iVar2) && (iVar2 < 10)) {
        iVar2 = *(int *)((iVar2 + 0x5f) * 4 + iRam83574a08);
        if ((((iVar2 != 0) &&
             (((iVar3 = func_0x82ba4bd8(iVar2), iVar3 != 0 ||
               (iVar3 = *(int *)(iVar2 + 0x6ee4), iVar3 != 0)) && (-1 < *(int *)(iVar3 + 0x16d8)))))
            && (((*(int *)piVar1[1] != 0 && ((param_2 & 0xffffffff) != 0)) &&
                ((param_3 & 0xffffffff) != 0)))) && ((param_4 & 0xffffffff) != 0)) {
          FUN_82d844f0(*(int *)piVar1[1],*(int *)(iVar3 + 0x16d8),*(undefined4 *)param_3,param_2,
                       param_4);
          FUN_82efc954();
          return;
        }
      }
    }
  }
  FUN_82efc954(0);
  return;
}

