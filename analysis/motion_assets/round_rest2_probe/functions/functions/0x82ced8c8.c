// rea decompile_all
// name: FUN_82ced8c8
// address: 0x82ced8c8
// body: available
// range: 0x82ced8c8-0x82ced9b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ced8c8(int *param_1)

{
  int iVar1;
  double dVar2;
  
  *(float *)(*param_1 + 0x3d18) = -(DAT_833c80f0 * DAT_8333a044 - *(float *)(*param_1 + 0x3d18));
  dVar2 = 0.0;
  if (*(float *)(*param_1 + 0x3d18) <= 0.0) {
    *(undefined4 *)(*param_1 + 0x3d18) = 0;
    iVar1 = *param_1;
    if (((*(int *)(iVar1 + 0x3a7c) == 0) && (*(int *)(iVar1 + 0x3e28) != 0)) &&
       (*(int *)(*(int *)(iVar1 + 0x3e28) + 0x54) != 0)) {
      FUN_82b46bb0(iVar1,0);
    }
  }
  if ((-1 < param_1[6]) && (param_1[9] != 0)) {
    if (*(int **)(*param_1 + 0x3e28) != (int *)0x0) {
      (**(code **)(**(int **)(*param_1 + 0x3e28) + 0x2c))();
    }
    iVar1 = *param_1;
    *(float *)(iVar1 + 0x3d14) = (float)dVar2;
    *(undefined4 *)(iVar1 + 0x3d10) = 0x193;
  }
  return 0;
}

