// rea decompile_all
// name: FUN_82b7fe00
// address: 0x82b7fe00
// body: available
// range: 0x82b7fe00-0x82b7fe7f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: deb6270f9a8fabb44af109ee7162433fa9167b436133dbc9147f4fed4699be30
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/announce_place_probe/seeds.tsv (sha256 a162a8d62a0191a6bd8935a84f9326e021026bfd5540421e2c95d595b9b66354: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b7fe00(undefined8 param_1,undefined4 *param_2,undefined4 param_3)

{
  *param_2 = param_3;
  param_2[2] = 0;
  param_2[3] = 0xffffffff;
  param_2[1] = 2;
  param_2[4] = 0;
  param_2[10] = 0;
  param_2[7] = 0;
  param_2[0xd] = 0;
  param_2[0xb] = 0xffffffff;
  param_2[0xc] = 0;
  param_2[0xe] = 0;
  param_2[0xf] = 0xffffffff;
  param_2[0x10] = 0xffffffff;
  param_2[0x11] = 0xffffffff;
  FUN_82efcac0(param_1,param_2,0x50);
  return param_1;
}

