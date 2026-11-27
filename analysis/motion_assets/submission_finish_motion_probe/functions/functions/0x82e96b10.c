// rea decompile_all
// name: FUN_82e96b10
// address: 0x82e96b10
// body: available
// range: 0x82e96b10-0x82e96c03 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7fa5978f264c8877b98de232f812fc1a9b3a971ec0f7c81c35087bb97f07b987
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e96c00 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_motion_probe/seeds.tsv (sha256 e83328d9cee993d8a308ef8e74c93d9e10e1fe177e7eec21b314d27f5472a248: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e96b10(undefined8 param_1,ulonglong param_2)

{
  uint uVar1;
  undefined4 *puVar3;
  longlong lVar2;
  uint *puVar4;
  ulonglong uVar5;
  uint *puVar6;
  longlong lVar7;
  int iVar8;
  ulonglong uVar9;
  
  puVar3 = (undefined4 *)FUN_82efc904();
  if ((param_2 & 0xffffffff) != 0) {
    lVar7 = param_2 + 8;
    *puVar3 = *(undefined4 *)param_2;
    uVar1 = ((undefined4 *)param_2)[1];
    uVar9 = (ulonglong)uVar1;
    puVar3[1] = uVar1;
    if ((0x15555555 < uVar9) ||
       (uVar5 = (uVar9 + (uVar9 & 0x7fffffff) * 2 & 0x3fffffff) * 4, lVar2 = uVar5 + 4,
       0xfffffffb < uVar5)) {
      lVar2 = -1;
    }
    puVar4 = (uint *)func_0x827a9df0(lVar2);
    iVar8 = 0;
    if (puVar4 == (uint *)0x0) {
      puVar6 = (uint *)0x0;
    }
    else {
      *puVar4 = uVar1;
      puVar6 = puVar4 + 1;
      if (-1 < (longlong)(uVar9 - 1)) {
        do {
          puVar4[1] = 0;
          puVar4[2] = 0;
          puVar4 = puVar4 + 3;
          *puVar4 = 0;
          uVar9 = uVar9 - 1;
        } while (uVar9 != 0);
      }
    }
    puVar3[2] = puVar6;
    if (0 < (int)puVar3[1]) {
      lVar2 = 0;
      do {
        lVar7 = FUN_82e96a70(lVar2 + (ulonglong)(uint)puVar3[2],lVar7,*puVar3);
        iVar8 = iVar8 + 1;
        lVar2 = lVar2 + 0xc;
      } while (iVar8 < (int)puVar3[1]);
    }
  }
  FUN_82efc954();
  return;
}

