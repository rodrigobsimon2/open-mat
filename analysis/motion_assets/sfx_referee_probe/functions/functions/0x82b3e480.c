// rea decompile_all
// name: FUN_82b3e480
// address: 0x82b3e480
// body: available
// range: 0x82b3e480-0x82b3e5f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b3e480(void)

{
  longlong lVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  char cVar6;
  undefined8 uVar7;
  
  lVar1 = FUN_82efc900();
  func_0x82b35aa8();
  if (DAT_83574a08 == 0) {
    return;
  }
  if (*(int *)(DAT_83574a08 + 0x2dc) != 0) {
    if (*(int *)(DAT_83574a08 + 0x2dc) != 1) {
      return;
    }
    if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
      FUN_827d7440(*(undefined4 *)(DAT_833dfa84 + 0x48),0x44f0f675,0);
      return;
    }
    FUN_827d7440(*(undefined4 *)(DAT_833dfa84 + 0x48),0xfffffffffcad8b8e,0);
    return;
  }
  FUN_827d26f8(DAT_833dfa84,0xfffffffff73d6511,3);
  iVar2 = func_0x82b35a08(lVar1);
  iVar3 = func_0x82b3d2a0(lVar1);
  iVar4 = func_0x82b356a8(lVar1);
  iVar5 = func_0x82b34398(lVar1);
  cVar6 = func_0x82ccef20(lVar1 + 0x1f0,lVar1);
  if (cVar6 == '\x01') {
    func_0x82c40fa8(lVar1);
    uVar7 = 0x66204c09;
  }
  else {
    if (cVar6 != '\x02') goto LAB_82b3e5bc;
    func_0x82c40fa8(lVar1);
    uVar7 = 0x28d0301b;
  }
  FUN_827d7440(*(undefined4 *)(DAT_833dfa84 + 0x48),uVar7,0);
LAB_82b3e5bc:
  if ((((iVar2 == 0) && (iVar3 == 0)) && (iVar4 == 0)) && (iVar5 == 0)) {
    func_0x82b383c8(lVar1);
    func_0x82b38428(lVar1);
  }
  return;
}

