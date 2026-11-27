// rea decompile_all
// name: FUN_82e96a70
// address: 0x82e96a70
// body: available
// range: 0x82e96a70-0x82e96b0f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7fa5978f264c8877b98de232f812fc1a9b3a971ec0f7c81c35087bb97f07b987
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_motion_probe/seeds.tsv (sha256 e83328d9cee993d8a308ef8e74c93d9e10e1fe177e7eec21b314d27f5472a248: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82e96a70(undefined8 param_1,longlong param_2,undefined8 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 *puVar5;
  longlong lVar6;
  longlong lVar7;
  
  uVar4 = (uint)param_3;
  uVar3 = (undefined4)((ulonglong)param_3 >> 0x20);
  puVar1 = (undefined4 *)FUN_82efc908();
  puVar1[2] = uVar4;
  lVar7 = CONCAT44(uVar3,uVar4);
  lVar6 = ((ulonglong)uVar4 & 0x3fffffff) << 2;
  if (0x3fffffff < uVar4) {
    lVar6 = -1;
  }
  iVar2 = func_0x8279d3b0();
  if (iVar2 == 0) {
    uVar3 = func_0x8279dd90((lVar6 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar3 = func_0x8279cf88(lVar6);
  }
  puVar1[1] = uVar3;
  lVar6 = param_2 + 4;
  *puVar1 = *(undefined4 *)param_2;
  if (0 < (int)uVar4) {
    iVar2 = 0;
    do {
      puVar5 = (undefined4 *)lVar6;
      lVar6 = lVar6 + 4;
      *(undefined4 *)(puVar1[1] + iVar2) = *puVar5;
      iVar2 = iVar2 + 4;
      lVar7 = lVar7 + -1;
    } while (lVar7 != 0);
  }
  return lVar6;
}

