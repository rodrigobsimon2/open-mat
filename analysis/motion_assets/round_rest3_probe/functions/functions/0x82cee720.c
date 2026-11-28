// rea decompile_all
// name: FUN_82cee720
// address: 0x82cee720
// body: available
// range: 0x82cee720-0x82cee86b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cee720(int *param_1)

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
  func_0x82b7b1a8(*param_1);
  func_0x82ce99f8();
  iVar1 = func_0x82b7e158(*param_1);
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

