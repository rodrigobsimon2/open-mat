// rea decompile_all
// name: FUN_8222b0e0
// address: 0x8222b0e0
// body: available
// range: 0x8222b0e0-0x8222b227 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_8222b0e0(void)

{
  int iVar2;
  undefined8 uVar1;
  
  func_0x82b33760();
  func_0x82b33f30();
  iVar2 = func_0x82ed0808();
  if (iVar2 == 0) {
    if (DAT_83574900 == 5) {
      FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffb2459618,3);
    }
  }
  else {
    FUN_827d26f8(DAT_833dfa84,0x19152bad,3);
    iVar2 = func_0x82b47fc8(DAT_83574a08);
    if (iVar2 != 0) {
      func_0x82b33760();
      func_0x82b3b2b0();
      func_0x82b33760();
      func_0x82b3b300();
    }
    func_0x82babc18();
    func_0x828d5820();
    if (DAT_83574a08[0x5f] != 0) {
      func_0x82b622f8(DAT_83574a08[0x5f],5,0,1);
    }
    if (DAT_83574a08[0x60] != 0) {
      func_0x82b622f8(DAT_83574a08[0x60],5,0,1);
    }
    (**(code **)(*DAT_83574a08 + 0x60))(DAT_83574a08,0,0xffffffffffffffff,0xffffffffffffffff,0);
    DAT_83574a08[0xeac] = DAT_83574a08[0xeac] | 8;
    uVar1 = func_0x82b31bd8();
    FUN_82b31be8(uVar1,7);
  }
  func_0x82babc18();
  FUN_82bac060();
  return 0x13;
}

