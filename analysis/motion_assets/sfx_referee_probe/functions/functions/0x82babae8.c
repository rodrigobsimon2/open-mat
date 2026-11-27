// rea decompile_all
// name: FUN_82babae8
// address: 0x82babae8
// body: available
// range: 0x82babae8-0x82babc13 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82babae8(void)

{
  uint uVar1;
  undefined8 uVar2;
  undefined4 local_80 [32];
  
  uVar1 = FUN_82efc8fc();
  local_80[0] = 0x6f701ac2;
  local_80[1] = 0x5973c9ce;
  local_80[2] = 0xf3cbfd78;
  local_80[3] = 0x3d065f94;
  local_80[4] = 0x33088ed8;
  local_80[5] = 0x76d70912;
  local_80[9] = 0xb8b3976a;
  local_80[6] = 0x2f088808;
  local_80[7] = 0xe050392;
  local_80[8] = 0xe55b7cf6;
  local_80[10] = 0x6fa00578;
  local_80[0xb] = 0x73025793;
  local_80[0xc] = 0x6d31776;
  uVar2 = 0;
  local_80[0xd] = 0x17dffddd;
  local_80[0xe] = 0x17819ba4;
  if (uVar1 < 0xf) {
    uVar2 = FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),local_80[uVar1],3);
  }
  if (uVar1 == 7) {
    func_0x82b33760();
    func_0x82b39470();
  }
  else if (uVar1 == 8) {
    func_0x82b33760();
    func_0x82b39510();
  }
  return uVar2;
}

