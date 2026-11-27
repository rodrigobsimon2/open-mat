// rea decompile_all
// name: FUN_82cf25b0
// address: 0x82cf25b0
// body: available
// range: 0x82cf25b0-0x82cf2747 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf25b0(undefined8 param_1,ulonglong param_2)

{
  undefined *local_110 [6];
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  
  FUN_82efc8d4();
  local_110[0] = (undefined *)0x10e6704;
  local_110[1] = (undefined *)0x510a01da;
  local_110[2] = (undefined *)0x4559fa66;
  local_110[3] = (undefined *)0x2b12b567;
  local_110[4] = (undefined *)0x11104def;
  local_110[5] = &DAT_834c83a3;
  local_f8 = 0x4bd70b03;
  local_f4 = 0x21d48adb;
  local_f0 = 0xb324057;
  local_ec = 0x3bc0d6d8;
  local_e8 = 0xa8bde4d3;
  local_e4 = 0x6d072e94;
  local_e0 = 0xb1ddce10;
  local_dc = 0x7555f49f;
  local_d8 = 0xf00246c7;
  local_d4 = 0xd3b465f3;
  local_d0 = 0x1cd60747;
  local_cc = 0xdb2d63cd;
  local_c8 = 0x9a15ab29;
  local_c4 = 0x1b25d834;
  local_c0 = 0xbd91357;
  local_bc = 0xabaecad6;
  local_b8 = 0x897c88f7;
  local_b4 = 0x2bd06f50;
  local_b0 = 0x500573a2;
  local_ac = 0xc5f9ec18;
  local_a8 = 0xe5b52873;
  local_a4 = 0x7b23deb2;
  local_a0 = 0x6ce7bd33;
  if ((param_2 & 0xffffffff) < 0x1d) {
    FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),
                 *(undefined4 *)((int)local_110 + (int)((param_2 & 0xffffffff) << 2)),3);
  }
  return;
}

