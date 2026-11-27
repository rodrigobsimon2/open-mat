// rea decompile_all
// name: FUN_82b11788
// address: 0x82b11788
// body: available
// range: 0x82b11788-0x82b1187f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b11788(void)

{
  int iVar1;
  
  *(undefined4 *)(DAT_8335d4a0 + 0x54) = 0;
  *(undefined4 *)(DAT_8335d4a0 + 0x58) = 6;
  iVar1 = *(int *)(DAT_8335d4a0 + 0x10);
  *(undefined4 *)(iVar1 + 8) = *(undefined4 *)(iVar1 + 4);
  *(undefined4 *)(iVar1 + 4) = 0x259;
  func_0x828efa48(DAT_834458f8);
  func_0x828f2d98(DAT_834458f8,0xffffffffc1de1d8b,0xffffffffffffffff,2,0);
  iVar1 = *(int *)(*(int *)(DAT_8335d4a0 + 8) + 0xb4);
  *(byte *)(iVar1 + 0x4b) = *(byte *)(iVar1 + 0x4b) | 2;
  iVar1 = *(int *)(*(int *)(DAT_8335d4a0 + 8) + 0xb4);
  *(byte *)(iVar1 + 0x4b) = *(byte *)(iVar1 + 0x4b) | 4;
  iVar1 = *(int *)(*(int *)(DAT_8335d4a0 + 8) + 0xb4);
  *(byte *)(iVar1 + 0x4b) = *(byte *)(iVar1 + 0x4b) | 8;
  if (DAT_83574a00 != 0) {
    func_0x82ee9bb0(DAT_83574a00,0xffffffffffffffff,0,0x1b,0);
  }
  return 1;
}

