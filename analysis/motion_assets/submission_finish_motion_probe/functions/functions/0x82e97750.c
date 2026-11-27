// rea decompile_all
// name: FUN_82e97750
// address: 0x82e97750
// body: available
// range: 0x82e97750-0x82e9783b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7fa5978f264c8877b98de232f812fc1a9b3a971ec0f7c81c35087bb97f07b987
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_motion_probe/seeds.tsv (sha256 e83328d9cee993d8a308ef8e74c93d9e10e1fe177e7eec21b314d27f5472a248: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82e97750(undefined8 param_1,int param_2)

{
  short sVar1;
  undefined8 uVar2;
  int iVar3;
  
  if (*(int *)(param_2 + 4) == 3) {
    uVar2 = func_0x82b9c7e8();
    iVar3 = func_0x82b97330(param_1,uVar2);
  }
  else {
    uVar2 = func_0x82b994e8();
    iVar3 = func_0x82b99578(param_1,uVar2);
  }
  if (iVar3 != 0) {
    sVar1 = *(short *)(iVar3 + 2);
    if (sVar1 == 7) {
      return 2;
    }
    if ((sVar1 == 6) || (sVar1 == 7)) {
      return 1;
    }
    if ((sVar1 == 8) || (((sVar1 == 9 || (sVar1 == 0xe)) || (sVar1 == 0xf)))) {
      return 3;
    }
  }
  return 0;
}

