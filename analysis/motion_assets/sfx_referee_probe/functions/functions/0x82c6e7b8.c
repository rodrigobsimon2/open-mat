// rea decompile_all
// name: FUN_82c6e7b8
// address: 0x82c6e7b8
// body: available
// range: 0x82c6e7b8-0x82c6e983 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c6e7b8(void)

{
  int iVar1;
  undefined4 local_110 [68];
  
  iVar1 = FUN_82efc8d8();
  local_110[1] = 0xdaaea647;
  local_110[2] = 0xb2dbf4f2;
  local_110[3] = 0x8fa24cd0;
  local_110[0] = 0x9ff82900;
  local_110[4] = 0xa143fb50;
  local_110[5] = 0x8fc12a10;
  local_110[8] = 0x7c504b7d;
  local_110[9] = 0x86061607;
  local_110[10] = 0x3f9ec594;
  local_110[6] = 0x388e8c70;
  local_110[7] = 0x53572b06;
  local_110[0xb] = 0x53279ad0;
  local_110[0xc] = 0x29dc1054;
  local_110[0xf] = 0xa93e002b;
  local_110[0x10] = 0xd69bf923;
  local_110[0x11] = 0xcd7fc182;
  local_110[0xd] = 0x7413c365;
  local_110[0xe] = 0xb672b18f;
  local_110[0x12] = 0x5126c22a;
  local_110[0x13] = 0x1995c20e;
  local_110[0x16] = 0x930f9c61;
  local_110[0x14] = 0x17b24955;
  local_110[0x15] = 0x14560a1;
  local_110[0x17] = 0xdb4ea215;
  local_110[0x18] = 0x39473ea2;
  local_110[0x19] = 0xa16275bc;
  local_110[0x1a] = 0x73f95cf9;
  local_110[0x1c] = 0xadf721a;
  local_110[0x1b] = 0x3e2ab9ba;
  local_110[0x1d] = 0x73da6a2a;
  local_110[0x1e] = 0xa16fe4e;
  local_110[0x1f] = 0xb6fe033c;
  local_110[0x20] = 0xa1c180e0;
  local_110[0x21] = 0x9ff57e57;
  FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),local_110[iVar1],3);
  return;
}

