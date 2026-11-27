// rea decompile_all
// name: FUN_82cb6448
// address: 0x82cb6448
// body: available
// range: 0x82cb6448-0x82cb64cb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 08d48c026bed7e9f6ba85b7781969f726cb50a8107b461d82467043fa1912d07
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_result_probe/seeds.tsv (sha256 e2c45094dd6d9c7b1d5f3a0934430af68b2a9569367e86f909b724a81c6a3139: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cb6448(undefined8 param_1)

{
  int iVar2;
  int iVar3;
  undefined8 uVar1;
  
  iVar2 = func_0x82ecfa28();
  iVar3 = func_0x82ecfa48();
  if ((iVar3 != 0) &&
     ((*(int *)(iVar2 + 0x3c) != 0 || *(int *)(iVar2 + 0x38) != 0 ||
      (iVar2 = func_0x82b7b2f8(uRam83574a08), *(int *)(*(int *)(iVar2 + 0x33c) + 0x94) == 0x11)))) {
    return 0;
  }
  uVar1 = func_0x82b96760(param_1);
  return uVar1;
}

