// rea decompile_all
// name: FUN_82cee870
// address: 0x82cee870
// body: available
// range: 0x82cee870-0x82cee9eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cee870(int *param_1)

{
  int iVar1;
  double dVar2;
  
  iVar1 = *param_1;
  *(undefined4 *)(iVar1 + 0x3d2c) = 0;
  *(undefined4 *)(iVar1 + 0x3d10) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x3d34) = 0;
  *(undefined4 *)(iVar1 + 0x3d30) = 0;
  *(undefined4 *)(iVar1 + 0x3d3c) = 0x43340000;
  *(undefined4 *)(iVar1 + 0x3d28) = 0;
  *(undefined4 *)(iVar1 + 0x3d44) = 0xffffffff;
  dVar2 = 0.0;
  *(undefined4 *)(iVar1 + 0x3d40) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x3d1c) = 0;
  *(undefined4 *)(iVar1 + 0x3d18) = 0;
  *(undefined4 *)(iVar1 + 0x3d14) = 0;
  *(undefined4 *)(iVar1 + 0x3d20) = 0;
  *(undefined4 *)(iVar1 + 0x3d24) = 0;
  *(undefined4 *)(iVar1 + 0x3d38) = 0;
  *(undefined4 *)(iVar1 + 0x3d58) = 0;
  *(undefined4 *)(iVar1 + 0x3d54) = 0;
  *(undefined4 *)(iVar1 + 0x3d50) = 0;
  *(undefined4 *)(iVar1 + 0x3d5c) = 0x3f800000;
  *(undefined4 *)(iVar1 + 0x3d68) = 0;
  *(undefined4 *)(iVar1 + 0x3d64) = 0;
  *(undefined4 *)(iVar1 + 0x3d60) = 0;
  *(undefined4 *)(iVar1 + 0x3d6c) = 0x3f800000;
  *(uint *)(iVar1 + 0x3d70) = *(uint *)(iVar1 + 0x3d70) & 0x7ff;
  iVar1 = *param_1;
  *(undefined4 *)(iVar1 + 0x3d14) = 0;
  *(undefined4 *)(iVar1 + 0x3d10) = 0xffffffff;
  *(undefined4 *)(*param_1 + 0x3d80) = 0;
  *(undefined4 *)(*param_1 + 0x3d84) = 0;
  if (*(int **)(*param_1 + 0x3e28) != (int *)0x0) {
    (**(code **)(**(int **)(*param_1 + 0x3e28) + 0x24))();
  }
  DAT_83541ebc = 1;
  DAT_83541eba = 199;
  *(undefined4 *)(*param_1 + 0x3a48) = 1;
  *(undefined4 *)(*param_1 + 0x3a4c) = 199;
  func_0x82b7b1a8(*param_1);
  FUN_82ce99f8();
  iVar1 = FUN_82b7e158(*param_1);
  if (iVar1 == 0) {
    func_0x82b7de00(*param_1);
  }
  else {
    *(undefined4 *)(*param_1 + 0x2c0) = 1;
    iVar1 = *param_1;
    *(float *)(iVar1 + 0x3d14) = (float)dVar2;
    *(undefined4 *)(iVar1 + 0x3d10) = 400;
    if (param_1[1] != 0) {
      func_0x82cf2010();
    }
  }
  return;
}

