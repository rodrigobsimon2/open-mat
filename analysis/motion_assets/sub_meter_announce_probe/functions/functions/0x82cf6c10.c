// rea decompile_all
// name: FUN_82cf6c10
// address: 0x82cf6c10
// body: available
// range: 0x82cf6c10-0x82cf6e2b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82cf6c10(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_82cf3ef8();
  *(undefined4 *)(iVar1 + 0xd4) = 3;
  *(undefined4 *)(iVar1 + 0xd8) = 3;
  *(undefined4 *)(iVar1 + 0xa8) = 0;
  *(undefined4 *)(iVar1 + 0xac) = 0;
  param_1[0x2c] = 0;
  param_1[0x2d] = 0;
  param_1[0x2e] = 0;
  param_1[0x2f] = 0;
  param_1[0x30] = 0;
  param_1[0x31] = 0;
  param_1[0x32] = 0;
  param_1[0x33] = 0;
  param_1[0x34] = 0;
  param_1[0x42] = 3;
  param_1[0x43] = 3;
  param_1[0x37] = 0;
  param_1[0x38] = 0;
  param_1[0x39] = 0;
  param_1[0x3a] = 0;
  param_1[0x3b] = 0;
  param_1[0x3c] = 0;
  param_1[0x3d] = 0;
  param_1[0x3e] = 0;
  param_1[0x3f] = 0;
  param_1[0x40] = 0;
  param_1[0x41] = 0;
  param_1[0x49] = 0;
  param_1[0x44] = 0;
  param_1[0x45] = 0;
  param_1[0x46] = 0;
  param_1[0x47] = 0;
  param_1[0x48] = 0;
  *param_1 = &DAT_82143e28;
  param_1[0x52] = 0;
  param_1[0x4a] = param_2;
  param_1[0x53] = 0;
  param_1[0x4b] = 8;
  param_1[0x54] = 0;
  param_1[0x4c] = 0;
  param_1[0x4d] = 0;
  param_1[0x4e] = 0;
  param_1[0x4f] = 0;
  param_1[0x50] = 0;
  param_1[0x51] = 0;
  param_1[0x55] = 0;
  param_1[0x5a] = 0;
  param_1[0x5d] = 0;
  param_1[0x56] = 0;
  param_1[0x57] = 0;
  param_1[0x58] = 0;
  param_1[0x59] = 0xffffffff;
  param_1[0x5b] = 0;
  param_1[0x5c] = 0;
  param_1[0x5e] = 8;
  param_1[0x5f] = 1;
  param_1[0x60] = 0;
  param_1[0x61] = 0xffffffff;
  param_1[0x62] = 0;
  param_1[99] = 0;
  param_1[100] = 0;
  param_1[0x65] = 0xffffffff;
  param_1[0x66] = 0xffffffff;
  param_1[0x67] = 0xffffffff;
  param_1[0x68] = 0;
  param_1[0x69] = 0;
  param_1[0x6e] = 0;
  param_1[0x71] = 0;
  param_1[0x6a] = 0;
  param_1[0x6b] = 0;
  param_1[0x6d] = 0xffffffff;
  param_1[0x75] = 0xffffffff;
  param_1[0x79] = 0xffffffff;
  param_1[0x7a] = 0xffffffff;
  param_1[0x7b] = 0xffffffff;
  param_1[0x6c] = 0;
  param_1[0x6f] = 0;
  param_1[0x70] = 0;
  param_1[0x72] = 8;
  param_1[0x73] = 1;
  param_1[0x74] = 0;
  param_1[0x76] = 0;
  param_1[0x77] = 0;
  param_1[0x78] = 0;
  param_1[0x7c] = 0;
  param_1[0x7d] = 0;
  param_1[0x84] = 0;
  param_1[0x7e] = 0;
  param_1[0x82] = 0;
  param_1[0x83] = 0;
  param_1[0x81] = 0x3ea;
  param_1[0x86] = 0;
  param_1[0x87] = 0;
  param_1[0x85] = 0;
  param_1[0x88] = 0;
  param_1[0x8a] = 0;
  param_1[0x89] = 0;
  param_1[0x8f] = 0;
  param_1[0x8b] = 0;
  param_1[0x8c] = 0;
  param_1[0x8d] = 0;
  param_1[0x8e] = 0;
  param_1[0x7f] = 0;
  param_1[0x90] = 6;
  param_1[0x91] = 6;
  param_1[0x92] = 10;
  if (*(int *)(param_1[0x4a] + 0x664) == 0) {
    FUN_82cf63d0(iVar1 + 0xa8);
  }
  return param_1;
}

