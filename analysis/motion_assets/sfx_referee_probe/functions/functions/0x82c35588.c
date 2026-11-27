// rea decompile_all
// name: FUN_82c35588
// address: 0x82c35588
// body: available
// range: 0x82c35588-0x82c356ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c35588(void)

{
  int iVar2;
  longlong lVar1;
  undefined8 uVar3;
  
  if ((DAT_8335c890 != 0) && (iVar2 = func_0x822b50a0(DAT_8335c890,0), iVar2 == 0xf)) {
    func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0x52f776b2,0x3b7751c1);
    FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffe7e1ec93,3);
    FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x6227d289,3);
    if (((ulonglong)DAT_8344add0 != 0) && (lVar1 = (ulonglong)DAT_8344add0 + 0x3c, lVar1 != 0)) {
      func_0x82bdde60(lVar1,500);
    }
    func_0x82b33760();
    func_0x82b38738();
    return;
  }
  iVar2 = func_0x82228d58(0xffffffff83541fe0);
  if (iVar2 == 1) {
    uVar3 = 0x3b7751c1;
  }
  else {
    if (iVar2 != 2) {
      if (iVar2 == 3) {
        func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0x52f776b2,0x47661b1b);
      }
      goto LAB_82c356cc;
    }
    uVar3 = 0x6b772515;
  }
  func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0x52f776b2,uVar3);
  FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffe7e1ec93,3);
LAB_82c356cc:
  FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x6f2ab7a,3);
  func_0x82b33760();
  func_0x82b38778();
  return;
}

