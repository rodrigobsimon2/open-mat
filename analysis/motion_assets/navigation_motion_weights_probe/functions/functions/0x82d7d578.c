// rea decompile_all
// name: FUN_82d7d578
// address: 0x82d7d578
// body: available
// range: 0x82d7d578-0x82d7d61f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 51c90e607454e6e1c2aa41673657ca07efe5c92eeb320b030becc2fc75ceb184
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_weights_probe/seeds.tsv (sha256 0d29c2fc7e4289891e26c675512f04299e241d195f247e1a57e9ab2560a363fa: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d7d578(undefined8 param_1,ulonglong param_2,int param_3)

{
  int iVar1;
  int iVar3;
  undefined8 uVar2;
  char cVar4;
  int iVar5;
  
  iVar3 = FUN_82efc90c();
  if (*(int *)(iVar3 + 0x78c) == 0) {
LAB_82d7d598:
    uVar2 = 0;
  }
  else {
    iVar5 = 0x10;
    if ((param_2 & 0xffffffff) != 0) {
      iVar1 = *(int *)(*(int *)(iVar3 + 0x78c) + 0xdc);
      iVar5 = *(int *)((int)param_2 + 0x4c4);
      if ((iVar1 != 0x10) && (iVar5 == 0x10)) {
        cVar4 = func_0x82904660(iVar1 * 0x50 + iVar3 + 0x56b4);
        if (cVar4 != '\0') goto LAB_82d7d598;
      }
    }
    func_0x82bf3c48(*(undefined4 *)(*(int *)(iVar3 + 0x78c) + 0xf8),0xfffffffffffffffd);
    func_0x82b57b50(*(undefined4 *)(iVar3 + 0x78c),*(undefined4 *)(param_3 + 4),iVar5,0,1);
    uVar2 = 1;
  }
  return uVar2;
}

