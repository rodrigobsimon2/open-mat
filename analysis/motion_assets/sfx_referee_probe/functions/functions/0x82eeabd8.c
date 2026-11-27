// rea decompile_all
// name: FUN_82eeabd8
// address: 0x82eeabd8
// body: available
// range: 0x82eeabd8-0x82eeacaf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82eeabd8(undefined8 param_1,undefined4 param_2,undefined8 param_3)

{
  int iVar2;
  undefined8 uVar1;
  int iVar3;
  undefined1 auStack_50 [80];
  
  iVar2 = FUN_82efc908();
  uVar1 = func_0x823424a0();
  func_0x823424a0();
  iVar3 = func_0x823426a0(uVar1,0xffffffffffffffff);
  if (iVar3 == 0) {
    func_0x823424a0();
    func_0x82342a30(auStack_50,uVar1);
    iVar3 = func_0x828098a8(auStack_50,param_3);
    if (iVar3 == 0) {
      if (DAT_833dfa84 != 0) {
        FUN_827d26f8(DAT_833dfa84,0xadf721a,3);
      }
      func_0x828d5820(auStack_50);
      goto LAB_82eeac5c;
    }
    func_0x828d5820(auStack_50);
  }
  if (*(int *)(iVar2 + 0x90) == 0) {
    func_0x828099a8(iVar2 + 0x68,param_3);
    *(undefined4 *)(iVar2 + 0x94) = param_2;
    *(undefined4 *)(iVar2 + 0x90) = 1;
    func_0x828d5820(param_3);
    return 1;
  }
LAB_82eeac5c:
  func_0x828d5820(param_3);
  return 0;
}

