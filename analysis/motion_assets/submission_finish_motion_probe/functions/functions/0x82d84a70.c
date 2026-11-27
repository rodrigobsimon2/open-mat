// rea decompile_all
// name: FUN_82d84a70
// address: 0x82d84a70
// body: available
// range: 0x82d84a70-0x82d84b73 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7fa5978f264c8877b98de232f812fc1a9b3a971ec0f7c81c35087bb97f07b987
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_motion_probe/seeds.tsv (sha256 e83328d9cee993d8a308ef8e74c93d9e10e1fe177e7eec21b314d27f5472a248: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d84a70(undefined8 param_1,longlong param_2,int param_3)

{
  bool bVar1;
  short sVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  piVar3 = (int *)FUN_82efc908();
  iVar4 = func_0x82d70ff0(param_2);
  if (iVar4 != 0) {
    return 1;
  }
  uVar5 = func_0x82dbc680(*(undefined4 *)(*piVar3 + 0x5528),param_2);
  if (param_3 == 0) {
    uVar5 = -(uint)(param_2 != 0x3f4) & uVar5;
    iVar4 = func_0x822c2840(*piVar3);
    if (iVar4 == 0) goto LAB_82d84b4c;
    bVar1 = *(short *)(iVar4 + 4) == 0x1a;
  }
  else {
    if (param_3 != 1) goto LAB_82d84b4c;
    iVar4 = func_0x822c2840(*piVar3);
    iVar6 = (int)param_2;
    if (((iVar6 == 0x3f4) || (iVar6 == 0x3f6)) || (iVar6 == 0x3f5)) {
      uVar5 = 0;
    }
    if ((iVar4 != 0) &&
       (((sVar2 = *(short *)(iVar4 + 8), sVar2 == 0x201 || (sVar2 == 0x209)) || (sVar2 == 0x202))))
    {
      uVar5 = 0;
    }
    bVar1 = iVar6 == 0x3fd;
  }
  if (bVar1) {
    return 0;
  }
LAB_82d84b4c:
  if ((uVar5 != 0) && (*(int *)(*piVar3 + 0x3084) != -1)) {
    return 1;
  }
  return 0;
}

