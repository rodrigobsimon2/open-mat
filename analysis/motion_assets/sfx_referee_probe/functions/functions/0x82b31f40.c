// rea decompile_all
// name: FUN_82b31f40
// address: 0x82b31f40
// body: available
// range: 0x82b31f40-0x82b31fdf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b31f40(undefined8 param_1)

{
  int iVar1;
  undefined8 uVar2;
  
  iVar1 = FUN_827d6650(0xffffffff957b5e95);
  if (iVar1 == 0) {
    iVar1 = FUN_827d6650(0xfffffffff9807364);
    if (iVar1 == 0) {
      iVar1 = FUN_827d6650(0x8df567a);
      if (iVar1 == 0) {
        iVar1 = FUN_827d6650(0xffffffffd51f3a76);
        uVar2 = 0xe;
        if (iVar1 == 0) {
          uVar2 = 0;
        }
      }
      else {
        uVar2 = 0x10;
      }
    }
    else {
      uVar2 = 0x15;
    }
  }
  else {
    uVar2 = 0x18;
  }
  FUN_82b31be8(param_1,uVar2);
  return;
}

