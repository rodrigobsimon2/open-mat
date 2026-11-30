// rea decompile_all
// name: FUN_82ee6308
// address: 0x82ee6308
// body: available
// range: 0x82ee6308-0x82ee638b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 175a53b2fc4bfe54f477f67159b847f3707254aa823333f5507da532d5dc1e84
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter2_probe/seeds.tsv (sha256 321791dcb4a2dcab2007bad8a87a577d41f50b11468be88d9289d17b5262aa66: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82ee6308(int param_1,int param_2)

{
  ulonglong uVar1;
  
  uVar1 = (ulonglong)*(byte *)(param_1 + 0xdc5);
  if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
    return uVar1;
  }
  if ((*(uint *)(param_1 + 0xddc) & 1) == 0) {
    return uVar1;
  }
  if (param_2 == 0) {
    return uVar1;
  }
  if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
    return *(uint *)(*DAT_83576fd0 + 0xe98) + uVar1;
  }
  return *(uint *)(DAT_83576fd0[1] + 0xe98) + uVar1;
}

