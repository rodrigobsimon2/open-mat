// rea decompile_all
// name: FUN_822c1d18
// address: 0x822c1d18
// body: available
// range: 0x822c1d18-0x822c1dbf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c1d18(undefined8 param_1,uint *param_2)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = FUN_822c12e0();
  *param_2 = (uVar1 & 0x3ff) << 2 | *param_2 & 0xfffff003;
  uVar1 = FUN_822c1388();
  param_2[5] = (uVar1 & 0xff) << 7 | param_2[5] & 0xffff807f;
  iVar2 = FUN_822c1420();
  param_2[5] = iVar2 << 0x16 | param_2[5] & 0x3fffff;
  uVar1 = FUN_822c1498();
  param_2[6] = param_2[6] & 0xfffffc00 | uVar1 & 0x3ff;
  iVar2 = FUN_822c1510();
  param_2[10] = iVar2 << 0x16 | param_2[10] & 0x3fffff;
  uVar1 = FUN_822c1598();
  param_2[10] = (uVar1 & 0x3ff) << 0xc | param_2[10] & 0xffc00fff;
  uVar1 = FUN_822c1620();
  param_2[10] = (uVar1 & 0x3ff) << 2 | param_2[10] & 0xfffff003;
  uVar1 = FUN_822c16a8();
  param_2[2] = (uVar1 & 0x3f) << 2 | param_2[2] & 0xffffff03;
  return;
}

