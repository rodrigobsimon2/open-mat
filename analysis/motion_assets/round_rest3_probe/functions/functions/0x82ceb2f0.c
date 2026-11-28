// rea decompile_all
// name: FUN_82ceb2f0
// address: 0x82ceb2f0
// body: available
// range: 0x82ceb2f0-0x82ceb3ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ceb2f0(int *param_1)

{
  int iVar1;
  
  iVar1 = -1;
  if (0 < param_1[7]) {
    iVar1 = param_1[10];
  }
  param_1[6] = iVar1;
  if (((0 < param_1[7]) && (iVar1 != -1)) && (*(int *)(*param_1 + 0x3e28) != 0)) {
    *(undefined4 *)(*(int *)(*param_1 + 0x3e28) + 0x14) = 0x42480000;
    *(undefined4 *)(*(int *)(*param_1 + 0x3e28) + 0xc) = 0;
    if (DAT_8344ac48 != 0) {
      func_0x829f93f0(*(undefined4 *)(*param_1 + 0x3e28),
                      *(undefined4 *)((param_1[6] + 6) * 4 + DAT_8344ac48));
      *(undefined4 *)(*(int *)(*param_1 + 0x3e28) + 0x4c) = 0;
      (**(code **)(**(int **)(*param_1 + 0x3e28) + 0x28))();
      param_1[9] = 0;
    }
    if (DAT_8344ac84 != 0) {
      func_0x82b74a08(DAT_8344ac84,1);
    }
  }
  iVar1 = *param_1;
  *(undefined4 *)(iVar1 + 0x3d10) = 0x7d2;
  *(undefined4 *)(iVar1 + 0x3d14) = 0;
  return 0;
}

