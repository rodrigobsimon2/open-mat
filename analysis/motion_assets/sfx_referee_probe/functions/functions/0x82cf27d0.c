// rea decompile_all
// name: FUN_82cf27d0
// address: 0x82cf27d0
// body: available
// range: 0x82cf27d0-0x82cf2923 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf27d0(undefined8 param_1,int param_2)

{
  undefined8 uVar1;
  int iVar2;
  ulonglong uVar3;
  uint local_80 [2];
  undefined8 local_78;
  undefined1 auStack_70 [88];
  
  if (param_2 != 0) {
    FUN_82efcac0(auStack_70,(ulonglong)*(uint *)(param_2 + 0x6ee4) + 0x330,0x50);
    uVar1 = func_0x82b9c870(param_2,auStack_70);
    if (((*(int *)(param_2 + 0x664) == 0) || (*(int *)(param_2 + 0x664) == 1)) &&
       (local_78 = func_0x82ccfe38(uVar1,DAT_8357776c), 0x4000000 < (local_78 & 0xc000000))) {
      if ((*(int *)(param_2 + 0x2c8c) == 0) || (*(int *)(param_2 + 0xfc8) != 0)) {
        uVar3 = 0xffffffffdeb1eed8;
      }
      else {
        local_80[0] = 0xc5afd6d4;
        local_80[1] = 0x3f195f3f;
        uVar3 = (ulonglong)local_80[*(int *)(param_2 + 0x664)];
      }
      func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffdeb1eed8,uVar3);
      local_80[0] = 5;
      local_80[1] = 6;
      iVar2 = func_0x82ccf2a0((int)&local_78 + 4);
      if (iVar2 == 0) {
        uVar1 = 0x1cd60747;
      }
      else {
        if (iVar2 != 2) {
          return;
        }
        uVar1 = 0xffffffffd3b465f3;
      }
      FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),uVar1,local_80[*(int *)(param_2 + 0x664)]);
    }
  }
  return;
}

