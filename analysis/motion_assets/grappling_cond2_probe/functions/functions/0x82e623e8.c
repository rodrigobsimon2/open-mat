// rea decompile_all
// name: FUN_82e623e8
// address: 0x82e623e8
// body: available
// range: 0x82e623e8-0x82e62463 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cbd60f5649f6c469191a9c7a691f627da6f6edf8b02aabd95b37a8d1029af878
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_cond2_probe/seeds.tsv (sha256 cafb3306804a5b5dffa73176a84fba8dfe8f934fed8880337579cac6fc0a3131: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82e623e8(ulonglong param_1)

{
  ulonglong uVar1;
  int iVar2;
  
  uVar1 = func_0x82edbf90(uRam83576fd0,0x3f7);
  iVar2 = func_0x82edbf90(uRam83576fd0,0x3f8);
  if ((int)param_1 < iVar2) {
    uVar1 = ((uVar1 & 0xffffffff) >> 0x1f) -
            (((param_1 & 0xffffffff) >> 0x1f) + (ulonglong)(param_1 < uVar1)) & 3;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

