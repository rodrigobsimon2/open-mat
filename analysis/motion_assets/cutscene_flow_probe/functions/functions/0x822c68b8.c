// rea decompile_all
// name: FUN_822c68b8
// address: 0x822c68b8
// body: available
// range: 0x822c68b8-0x822c6983 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c68b8(void)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 local_30 [12];
  
  piVar2 = (int *)FUN_82efc90c();
  iVar5 = piVar2[1];
  local_30[0] = 0x822c9428;
  local_30[1] = 0x822c94f0;
  local_30[2] = 0x822c9588;
  if (iVar5 < 3) {
    puVar4 = local_30 + iVar5;
    do {
      if (((code *)*puVar4 != (code *)0x0) && (iVar3 = (*(code *)*puVar4)(), iVar3 == 0)) {
        return;
      }
      uVar1 = piVar2[2];
      piVar2[1] = piVar2[1] + 1;
      if ((uVar1 & 0x400000) != 0) goto LAB_822c6968;
      iVar5 = iVar5 + 1;
      puVar4 = puVar4 + 1;
    } while (iVar5 < 3);
  }
  uVar1 = piVar2[2];
  *piVar2 = *piVar2 + 1;
  if ((uVar1 & 0x400000) != 0) {
LAB_822c6968:
    *piVar2 = 0x18;
    piVar2[2] = uVar1 & 0xffafffff;
  }
  return;
}

