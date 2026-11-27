// rea decompile_all
// name: FUN_82e96f10
// address: 0x82e96f10
// body: available
// range: 0x82e96f10-0x82e96fe3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7fa5978f264c8877b98de232f812fc1a9b3a971ec0f7c81c35087bb97f07b987
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e96fa0 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e96fe0 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_motion_probe/seeds.tsv (sha256 e83328d9cee993d8a308ef8e74c93d9e10e1fe177e7eec21b314d27f5472a248: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e96f10(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  undefined4 uVar1;
  uint *puVar3;
  int iVar4;
  ulonglong uVar2;
  int *piVar5;
  uint uVar6;
  undefined1 auStack_60 [96];
  
  puVar3 = (uint *)FUN_82efc904();
  uVar1 = uRam835749f0;
  iVar4 = func_0x8224a5b8(uRam835749f0,0xffffffff82159b90,auStack_60);
  if ((iVar4 != 0) && (uVar2 = func_0x8224c598(uVar1,auStack_60,0), (uVar2 & 0xffffffff) != 0)) {
    piVar5 = (int *)func_0x82249e18();
    uVar6 = -(uint)(*piVar5 == 1) & (uint)piVar5;
    func_0x8224bc88(uRam835749f0,uVar2);
    if (uVar6 != 0) {
      iVar4 = *(int *)(uVar6 + 0xc);
      if (puVar3 != (uint *)0x0) {
        *puVar3 = uVar6;
      }
      if ((param_2 & 0xffffffff) != 0) {
        *(int *)param_2 = uVar6 + 0x14;
      }
      if ((param_3 & 0xffffffff) != 0) {
        *(int *)param_3 = iVar4 * 4 + uVar6 + 0x14;
      }
      FUN_82efc954(1);
      return;
    }
  }
  FUN_82efc954(0);
  return;
}

