// rea decompile_all
// name: FUN_827d2d18
// address: 0x827d2d18
// body: available
// range: 0x827d2d18-0x827d2ea3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827d2d18(int param_1)

{
  int iVar2;
  ulonglong uVar1;
  uint uVar3;
  undefined8 uVar4;
  
  if ((*(int *)(param_1 + 0x48) == 0) ||
     (iVar2 = func_0x827d5f58(*(int *)(param_1 + 0x48),0), iVar2 == 0)) goto LAB_827d2e70;
  FUN_827d6970(*(undefined4 *)(param_1 + 0x48));
  func_0x827d5e50(*(undefined4 *)(param_1 + 0x48));
  func_0x827d8c90((ulonglong)*(uint *)(param_1 + 0x48) + 0x848);
  uVar3 = 0;
  uVar4 = 0x4059000000000000;
  do {
    func_0x827d25e0(uVar4,param_1);
    uVar3 = uVar3 + 1;
  } while (uVar3 < 0xd);
  uVar4 = 0;
  func_0x827d5c88(0,*(undefined4 *)(param_1 + 0x48),0x39707898);
  func_0x827d5c88(uVar4,*(undefined4 *)(param_1 + 0x48),0xffffffffbdcd4b47);
  func_0x827d5c88(uVar4,*(undefined4 *)(param_1 + 0x48),0xd6f2682);
  uVar1 = func_0x82ecf450();
  if (8 < (uVar1 & 0xffffffff)) goto LAB_827d2e70;
  if ((int)uVar1 == 0) {
LAB_827d2e5c:
    uVar4 = 0xffffffffc9a81c07;
  }
  else if (uVar1 == 1) {
    uVar4 = 0xffffffffbabf3b35;
  }
  else if (uVar1 == 2) {
    uVar4 = 0x49d84887;
  }
  else if (uVar1 == 3) {
    uVar4 = 0xffffffffffb9e71b;
  }
  else if (uVar1 == 4) {
    uVar4 = 0xfffffffff0c7d887;
  }
  else {
    if (uVar1 != 5) {
      if ((uVar1 == 6) || (uVar1 == 7)) goto LAB_827d2e70;
      goto LAB_827d2e5c;
    }
    uVar4 = 0x77ba6750;
  }
  FUN_827d6f10(*(undefined4 *)(param_1 + 0x48),0x58,uVar4);
LAB_827d2e70:
  func_0x82b33760();
  func_0x82b33770();
  func_0x82babc18();
  func_0x82babc88();
  FUN_827d32b0(*(undefined4 *)(param_1 + 0x38));
  return;
}

