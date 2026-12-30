// rea decompile_all
// name: FUN_822bed88
// address: 0x822bed88
// body: available
// range: 0x822bed88-0x822bee2f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bed88(undefined8 param_1,ulonglong param_2,longlong param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  longlong lVar4;
  
  iVar3 = FUN_82efc908();
  if (((param_2 & 0xffffffff) != 0) && (-1 < (int)param_3)) {
    iVar2 = (int)param_3 * 0x88;
    iVar1 = (int)param_2;
    *(undefined1 *)(iVar1 + 0x778) = *(undefined1 *)(*(int *)(iVar3 + 0x18) + iVar2 + 0x4c);
    *(uint *)(iVar1 + 0x76c) =
         (uint)(*(int *)(*(int *)(iVar3 + 0x18) + iVar2 + 0x54) != 0) << 4 |
         *(uint *)(iVar1 + 0x76c) & 0xffffffef;
    if (*(char *)(*(int *)(iVar3 + 0x18) + iVar2 + 0x4c) == '\x03') {
      lVar4 = 0;
      do {
        func_0x822a3de8(param_2,*(undefined4 *)
                                 ((int)((param_3 * 0x22 + 0x18 + lVar4 & 0xffffffffU) << 2) +
                                 *(int *)(iVar3 + 0x18)),lVar4);
        lVar4 = lVar4 + 1;
      } while ((int)lVar4 < 4);
    }
  }
  return;
}

