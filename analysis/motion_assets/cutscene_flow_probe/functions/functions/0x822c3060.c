// rea decompile_all
// name: FUN_822c3060
// address: 0x822c3060
// body: available
// range: 0x822c3060-0x822c3163 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_822c3060(int param_1,int param_2)

{
  int iVar3;
  longlong lVar1;
  uint uVar4;
  ulonglong uVar2;
  uint uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  int iVar8;
  bool bVar9;
  
  iVar3 = func_0x82b33760();
  if (((iVar3 == 0) || (lVar1 = func_0x82b33760(), lVar1 == -500)) ||
     (lVar1 = func_0x82b33760(), param_2 != 0x5f0)) {
    uVar2 = 0;
  }
  else {
    bVar9 = *(int *)(param_1 + 0xf4) != 0;
    uVar4 = func_0x82c4b5c8(lVar1 + 500,bVar9);
    uVar7 = (ulonglong)!bVar9 + 5;
    uVar2 = func_0x82ecf7e8(0x16,0);
    iVar8 = (int)uVar7;
    uVar2 = uVar2 - (longlong)(int)((uVar2 & 0xffffffff) / uVar7) * (longlong)iVar8;
    trapWord(6,uVar7,0);
    uVar5 = (uint)uVar2;
    uVar6 = uVar2;
    for (iVar3 = 1; ((1 << (uVar5 & 0x3f) & uVar4) != 0 && (uVar6 = uVar6 + 1, iVar3 < iVar8));
        iVar3 = iVar3 + 1) {
      uVar2 = uVar6 - (longlong)((int)uVar6 / iVar8) * (longlong)iVar8;
      uVar5 = (uint)uVar2;
      trapWord(6,uVar7,0);
      trapWord(5,uVar7 & ~(((uVar6 & 0x7fffffff) << 1 | (uVar6 & 0xffffffff) >> 0x1f) - 1),0xffff);
    }
  }
  return uVar2;
}

