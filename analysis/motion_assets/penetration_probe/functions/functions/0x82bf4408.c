// rea decompile_all
// name: FUN_82bf4408
// address: 0x82bf4408
// body: available
// range: 0x82bf4408-0x82bf447f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 9da06d3652ae53b5cc0a51b0f474cd2dd33122c3033e09ccb8025e43767025da
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/penetration_probe/seeds.tsv (sha256 3228f7879ae22b636d1429da6281cf3bc021569f1263fa86b1cc61e94a661072: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bf4408(int param_1,undefined8 param_2,int param_3)

{
  func_0x827a4840(param_3 * 0x3f0 + param_1 + 0x100,param_2,0x3f0);
  if (param_3 == 1) {
    *(undefined4 *)(param_1 + 0x1630) = 0x3f800000;
    *(undefined4 *)(param_1 + 0x1634) = 0x3f800000;
    *(undefined4 *)(param_1 + 0x1638) = 0x3f800000;
    *(undefined4 *)(param_1 + 0x163c) = 0x3f800000;
    *(undefined4 *)(param_1 + 0x1640) = 0x3f800000;
    *(undefined4 *)(param_1 + 0x1644) = 0x3f800000;
    *(undefined4 *)(param_1 + 0x1648) = 0x3f800000;
    *(undefined4 *)(param_1 + 0x164c) = 0x3f800000;
  }
  return;
}

