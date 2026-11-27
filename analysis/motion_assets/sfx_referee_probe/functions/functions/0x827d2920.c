// rea decompile_all
// name: FUN_827d2920
// address: 0x827d2920
// body: available
// range: 0x827d2920-0x827d2a07 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827d2920(undefined8 param_1,undefined8 param_2,int param_3)

{
  int iVar3;
  longlong lVar1;
  undefined8 uVar2;
  int iVar4;
  
  iVar3 = FUN_82efc90c();
  func_0x827d65b0(*(undefined4 *)(iVar3 + 0x48));
  if (param_3 == 0) {
    func_0x82b33760();
    func_0x82b33830();
    lVar1 = func_0x82b33760();
    func_0x82c361d8(lVar1 + 0x214);
  }
  lVar1 = func_0x82b33760();
  FUN_82c362e8(lVar1 + 0x214,param_2);
  if (*(int *)(iVar3 + 0x48) != 0) {
    FUN_827d68e0(*(int *)(iVar3 + 0x48),0xffffffffc3fc8305,3);
  }
  func_0x82babc18();
  FUN_82bac0c0();
  func_0x82babc18();
  func_0x82bac110();
  uVar2 = func_0x82babc18();
  func_0x82babd08(uVar2,0x10);
  if (DAT_8344ad8c != 0) {
    func_0x82bc8ef8();
  }
  iVar4 = FUN_827d6650(0xffffffffd51f3a76);
  if (iVar4 != 0) {
    FUN_827d68e0(*(undefined4 *)(iVar3 + 0x48),0x52704664,3);
  }
  FUN_827d66f0(*(undefined4 *)(iVar3 + 0x48),0xa16fe4e);
  FUN_827d66f0(*(undefined4 *)(iVar3 + 0x48),0xffffffffb6fe033c);
  return;
}

