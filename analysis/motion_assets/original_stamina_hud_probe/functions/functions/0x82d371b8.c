// rea decompile_all
// name: FUN_82d371b8
// address: 0x82d371b8
// body: available
// range: 0x82d371b8-0x82d37253 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 54c635a1776c357a5c0e1cca02a16ab5b349e84b7f3f6134df8f2ab6e05a86ba
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/original_stamina_hud_probe/seeds.tsv (sha256 a68c9fdafd8cf02aef128c144bdcdc03b28593dea3706154225c5c81858bb42b: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82d371b8(void)

{
  ulonglong uVar1;
  int iVar3;
  longlong lVar2;
  
  uVar1 = func_0x82b4cb68();
  if ((int)uVar1 == 0) {
    return uVar1;
  }
  uVar1 = 1;
  iVar3 = func_0x82ecf7c0();
  if (iVar3 == 0) {
    uVar1 = -(ulonglong)((*(uint *)(DAT_83577434 + 0x80) & 0x2000000) != 0) & 1;
  }
  else if (*(int *)(DAT_83577434 + 0xc4) == 1) {
    uVar1 = 0;
  }
  lVar2 = func_0x82ee8cc0(DAT_83574a00);
  return -(ulonglong)(lVar2 == 0) & uVar1;
}

