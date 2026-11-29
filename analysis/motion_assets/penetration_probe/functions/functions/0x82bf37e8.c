// rea decompile_all
// name: FUN_82bf37e8
// address: 0x82bf37e8
// body: available
// range: 0x82bf37e8-0x82bf383b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 9da06d3652ae53b5cc0a51b0f474cd2dd33122c3033e09ccb8025e43767025da
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/penetration_probe/seeds.tsv (sha256 3228f7879ae22b636d1429da6281cf3bc021569f1263fa86b1cc61e94a661072: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_82bf37e8(int param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  if (param_1 == 0) {
    return 0;
  }
  uVar1 = 0xffffffff;
  iVar3 = 0;
  while( true ) {
    iVar2 = param_1 * 6 + iVar3;
    if (*(uint *)(&DAT_83334158 + iVar2 * 4) == 0xffffffff) break;
    iVar3 = iVar3 + 1;
    uVar1 = uVar1 & ~(1 << (*(uint *)(&DAT_83334158 + iVar2 * 4) & 0x3f));
  }
  return uVar1;
}

