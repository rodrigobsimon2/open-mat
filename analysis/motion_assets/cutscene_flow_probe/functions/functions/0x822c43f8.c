// rea decompile_all
// name: FUN_822c43f8
// address: 0x822c43f8
// body: available
// range: 0x822c43f8-0x822c45a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_822c43f8(int param_1)

{
  ulonglong uVar1;
  int iVar2;
  
  iVar2 = func_0x82eda418(0xffffffff83574900);
  if (iVar2 == 0) {
    iVar2 = func_0x82ecf7c0();
    if ((iVar2 == 0) || ((DAT_83574960 & 4) == 0)) {
      if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
        if ((((((DAT_835748f4 != 0) && (DAT_835748f4 != 3)) && (DAT_835748f4 != 5)) &&
             ((DAT_835748f4 != 6 && (DAT_835748f4 != 7)))) && (DAT_835748f4 != 1)) &&
           (DAT_835748f4 != 2)) {
          return 7;
        }
        iVar2 = *(int *)(param_1 + 0xec);
        if (5 < iVar2 + 1U) {
          return 7;
        }
        if (iVar2 == -1) {
LAB_822c4558:
          return (ulonglong)(*(int *)(param_1 + 0xcc) == 0) + 0x20;
        }
        if (iVar2 != 0) {
          if ((iVar2 == 1) || (iVar2 == 2)) goto LAB_822c4558;
          if (iVar2 == 3) {
            uVar1 = -(ulonglong)(*(int *)(param_1 + 0xcc) != 0);
            return ((uVar1 & 0x1f) << 0x20 | uVar1 & 0x19) + 7;
          }
        }
        return (ulonglong)(*(int *)(param_1 + 0xcc) == 0);
      }
      if ((0x13 < DAT_835748f4) && (DAT_835748f4 < 0x1e)) {
        return 0x31;
      }
    }
    else if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
      return 7;
    }
  }
  else if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
    return 0x15;
  }
  return 0x34;
}

