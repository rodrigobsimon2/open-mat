// rea decompile_all
// name: FUN_82b31e08
// address: 0x82b31e08
// body: available
// range: 0x82b31e08-0x82b31f3b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b31e08(void)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined4 local_b0 [44];
  
  FUN_82efc8f0();
  local_b0[0] = 0x9b439284;
  local_b0[9] = 0xd51f3a76;
  local_b0[1] = 0x84ceee2b;
  local_b0[2] = 0x138e8fb3;
  local_b0[3] = 0xa6e90f60;
  local_b0[4] = 0xdb192b4;
  local_b0[5] = 0x1bfea6d6;
  local_b0[6] = 0x9f300389;
  local_b0[7] = 0x9741d351;
  local_b0[8] = 0x24df3138;
  local_b0[10] = 0x8df567a;
  local_b0[0xb] = 0x29f6dab7;
  local_b0[0xc] = 0x9838d0a6;
  local_b0[0xd] = 0xb259fcf0;
  local_b0[0xe] = 0xf9807364;
  local_b0[0xf] = 0x957b5e95;
  local_b0[0x10] = 0x7bae2ef8;
  local_b0[0x11] = 0xe7357d8c;
  local_b0[0x12] = 0xe40a12cc;
  uVar3 = 0;
  puVar2 = local_b0;
  do {
    iVar1 = FUN_827d6650(*puVar2);
    if (iVar1 != 0) {
      return 1;
    }
    uVar3 = uVar3 + 1;
    puVar2 = puVar2 + 1;
  } while (uVar3 < 0x13);
  return 0;
}

