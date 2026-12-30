// rea decompile_all
// name: FUN_822c3b40
// address: 0x822c3b40
// body: available
// range: 0x822c3b40-0x822c3c1b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_822c3b40(int param_1,int param_2)

{
  bool bVar1;
  bool bVar2;
  ulonglong uVar3;
  longlong lVar4;
  
  if (((param_2 == 0) && (*(int *)(param_1 + 0x168) == 0)) &&
     (*(int *)(param_1 + 0x170) < *(int *)(param_1 + 0x174))) {
LAB_822c3c00:
    lVar4 = -1;
  }
  else {
    if (*(int *)(param_1 + 0x15c) == 0) {
      bVar2 = true;
    }
    else {
      if (*(int *)(param_1 + 0x15c) != 1) goto LAB_822c3c00;
      bVar2 = false;
    }
    bVar1 = *(int *)(param_1 + 0x178) == 0;
    uVar3 = func_0x82ecf7e8(0x16,0);
    lVar4 = 0;
    if (((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) && ((!bVar1 && (!bVar2)))) {
      lVar4 = 10;
    }
    lVar4 = (ulonglong)bVar1 * 2 + lVar4 + (uVar3 & 1);
  }
  return lVar4;
}

