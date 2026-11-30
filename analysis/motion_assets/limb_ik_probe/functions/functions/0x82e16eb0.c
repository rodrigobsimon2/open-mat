// rea decompile_all
// name: FUN_82e16eb0
// address: 0x82e16eb0
// body: available
// range: 0x82e16eb0-0x82e16efb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0530d65d02b0d1ffc0597cffc97e7f1064e07c598c3304b2d4040188dd9c509e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/limb_ik_probe/seeds.tsv (sha256 46890a32751cea1e9eb32d2e9be911c7f14806accd341b62bb550085465a20d2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82e16eb0(longlong param_1)

{
  uint uVar1;
  int iVar2;
  ulonglong uVar3;
  
  iVar2 = (int)param_1;
  if (iVar2 < 0) {
    return param_1;
  }
  uVar1 = iVar2 / 10 + (iVar2 >> 0x1f);
  uVar3 = (longlong)(int)uVar1 + (ulonglong)(uVar1 >> 0x1f);
  uVar3 = param_1 + (uVar3 + (uVar3 & 0x3fffffff) * 4 & 0x7fffffff) * -2;
  if ((uVar3 != 0) && ((int)uVar3 != 1)) {
    return param_1;
  }
  return ((uVar3 ^ 1) - uVar3) + param_1;
}

