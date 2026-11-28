// rea decompile_all
// name: FUN_82cee528
// address: 0x82cee528
// body: available
// range: 0x82cee528-0x82cee71f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cee528(void)

{
  int *piVar1;
  int iVar2;
  double dVar3;
  
  piVar1 = (int *)FUN_82efc90c();
  iVar2 = *piVar1;
  *(undefined4 *)(iVar2 + 0x3d2c) = 0;
  *(undefined4 *)(iVar2 + 0x3d10) = 0xffffffff;
  *(undefined4 *)(iVar2 + 0x3d34) = 0;
  *(undefined4 *)(iVar2 + 0x3d30) = 0;
  *(undefined4 *)(iVar2 + 0x3d3c) = 0x43340000;
  *(undefined4 *)(iVar2 + 0x3d28) = 0;
  *(undefined4 *)(iVar2 + 0x3d44) = 0xffffffff;
  dVar3 = 0.0;
  *(undefined4 *)(iVar2 + 0x3d40) = 0xffffffff;
  *(undefined4 *)(iVar2 + 0x3d1c) = 0;
  *(undefined4 *)(iVar2 + 0x3d18) = 0;
  *(undefined4 *)(iVar2 + 0x3d14) = 0;
  *(undefined4 *)(iVar2 + 0x3d20) = 0;
  *(undefined4 *)(iVar2 + 0x3d24) = 0;
  *(undefined4 *)(iVar2 + 0x3d38) = 0;
  *(undefined4 *)(iVar2 + 0x3d58) = 0;
  *(undefined4 *)(iVar2 + 0x3d54) = 0;
  *(undefined4 *)(iVar2 + 0x3d50) = 0;
  *(undefined4 *)(iVar2 + 0x3d5c) = 0x3f800000;
  *(undefined4 *)(iVar2 + 0x3d68) = 0;
  *(undefined4 *)(iVar2 + 0x3d64) = 0;
  *(undefined4 *)(iVar2 + 0x3d60) = 0;
  *(undefined4 *)(iVar2 + 0x3d6c) = 0x3f800000;
  *(uint *)(iVar2 + 0x3d70) = *(uint *)(iVar2 + 0x3d70) & 0x7ff;
  iVar2 = *piVar1;
  *(undefined4 *)(iVar2 + 0x3d14) = 0;
  *(undefined4 *)(iVar2 + 0x3d10) = 0xffffffff;
  *(undefined4 *)(*piVar1 + 0x3d80) = 0;
  *(undefined4 *)(*piVar1 + 0x3d84) = 0;
  if (*(int **)(*piVar1 + 0x3e28) != (int *)0x0) {
    (**(code **)(**(int **)(*piVar1 + 0x3e28) + 0x24))();
  }
  *(undefined4 *)(*piVar1 + 0x3a68) = 0xffffffff;
  iVar2 = DAT_8344ac48;
  if ((*(int *)(*piVar1 + 0x3e30) != 0) && (DAT_8344ac48 != 0)) {
    func_0x82b3ee10(DAT_8344ac48);
    func_0x82b3ed38(iVar2,2);
  }
  *(float *)(*piVar1 + 0x3dd8) = (float)dVar3;
  *(undefined4 *)(*piVar1 + 0x3de8) = *(undefined4 *)(*piVar1 + 0x3dd8);
  *(undefined4 *)(*piVar1 + 0x3a84) = 0;
  if (*(int *)(*piVar1 + 700) == 0) {
    *(undefined4 *)(*piVar1 + 0x2b8) = 1;
  }
  *(undefined4 *)(*piVar1 + 0x3a80) = 1;
  *(undefined4 *)(*piVar1 + 0x2f8) = 1;
  if (DAT_8353280c != 0) {
    func_0x82ce7208(DAT_8353280c,0);
  }
  iVar2 = func_0x82ecfb38();
  if (iVar2 != 0) {
    func_0x8231b448(uRam8335d5b0);
  }
  if (DAT_8344ac98 != 0) {
    func_0x82b91b10();
  }
  if (DAT_8344ac7c != 0) {
    func_0x82b6de30();
  }
  if (DAT_8335e8a8 != 0) {
    func_0x82347378();
  }
  piVar1[3] = 0;
  piVar1[4] = 0;
  piVar1[5] = 0;
  if (DAT_83574a00 != 0) {
    func_0x82eea638();
  }
  return;
}

