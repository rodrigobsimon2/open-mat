// rea decompile_all
// name: FUN_82dc0228
// address: 0x82dc0228
// body: available
// range: 0x82dc0228-0x82dc038f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cbd60f5649f6c469191a9c7a691f627da6f6edf8b02aabd95b37a8d1029af878
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_cond2_probe/seeds.tsv (sha256 cafb3306804a5b5dffa73176a84fba8dfe8f934fed8880337579cac6fc0a3131: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82dc0228(undefined4 *param_1)

{
  func_0x82e39b40();
  *param_1 = &UNK_82153db0;
  param_1[0x4d] = 0;
  param_1[0x4e] = 0;
  param_1[0x51] = 0;
  param_1[0x4f] = 0;
  param_1[0x54] = 0;
  param_1[0x50] = 0xffffffff;
  param_1[0x52] = 0;
  param_1[0x53] = 0;
  param_1[0x55] = 8;
  param_1[0x56] = 1;
  param_1[0x57] = 0;
  param_1[0x58] = 0xffffffff;
  param_1[0x59] = 0;
  param_1[0x5a] = 0;
  param_1[0x5b] = 0;
  param_1[0x5c] = 0xffffffff;
  param_1[0x5d] = 0xffffffff;
  param_1[0x5e] = 0xffffffff;
  param_1[0x5f] = 0;
  param_1[0x60] = 0;
  param_1[0x65] = 0;
  param_1[0x68] = 0;
  param_1[0x61] = 0;
  param_1[0x62] = 0;
  param_1[99] = 0;
  param_1[100] = 0xffffffff;
  param_1[0x66] = 0;
  param_1[0x67] = 0;
  param_1[0x69] = 8;
  param_1[0x6a] = 1;
  param_1[0x6b] = 0;
  param_1[0x6c] = 0xffffffff;
  param_1[0x6d] = 0;
  param_1[0x6e] = 0;
  param_1[0x6f] = 0;
  param_1[0x70] = 0xffffffff;
  param_1[0x71] = 0xffffffff;
  param_1[0x72] = 0xffffffff;
  param_1[0x73] = 0;
  param_1[0x74] = 0;
  param_1[0x75] = 0x3f800000;
  param_1[0x76] = 0;
  param_1[0x77] = 0;
  param_1[0x78] = 0;
  param_1[0x79] = 1;
  param_1[0x7a] = 0;
  param_1[0x7b] = 0xffffffff;
  param_1[0x80] = 0;
  param_1[0x83] = 0;
  param_1[0x7c] = 0;
  param_1[0x7d] = 0;
  param_1[0x7e] = 0;
  param_1[0x7f] = 0xffffffff;
  param_1[0x81] = 0;
  param_1[0x82] = 0;
  param_1[0x84] = 8;
  param_1[0x85] = 1;
  param_1[0x86] = 0;
  param_1[0x87] = 0xffffffff;
  param_1[0x88] = 0;
  param_1[0x89] = 0;
  param_1[0x8a] = 0;
  param_1[0x8b] = 0xffffffff;
  param_1[0x8c] = 0xffffffff;
  param_1[0x8d] = 0xffffffff;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  return param_1;
}

