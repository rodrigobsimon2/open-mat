// rea decompile_all
// name: FUN_82c9a748
// address: 0x82c9a748
// body: available
// range: 0x82c9a748-0x82c9a8bb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c9a748(int param_1)

{
  int iVar2;
  int *piVar3;
  longlong lVar1;
  double dVar4;
  double dVar5;
  
  iVar2 = func_0x82ba4bd8();
  if ((((iVar2 != 0) && (*(int *)(param_1 + 0xbb4) != 0)) &&
      (*(int *)(*(int *)(param_1 + 0xbb4) + 0xbb78) != 0)) &&
     (iVar2 = func_0x82b97648(param_1), iVar2 != 0)) {
    piVar3 = (int *)func_0x82ba4bd8(param_1);
    dVar4 = (double)(**(code **)(*piVar3 + 0x30))(piVar3,0x20);
    piVar3 = (int *)func_0x82ba4bd8(param_1);
    dVar5 = (double)(**(code **)(*piVar3 + 0x30))(piVar3,0x21);
    iVar2 = func_0x82ba4bd8(param_1);
    if ((dVar4 <= (double)*(float *)(iVar2 + 0x30)) && ((double)*(float *)(iVar2 + 0x30) < dVar5)) {
      func_0x822c1278(param_1,(ulonglong)*(uint *)(param_1 + 0x6ee4) + 0x330);
      iVar2 = func_0x82b7ac40();
      if (iVar2 != 0) {
        lVar1 = func_0x82ba4bd8(param_1);
        iVar2 = func_0x82b9c870(param_1,lVar1 + 0x330);
        if ((iVar2 != 0) && ((*(byte *)(iVar2 + 0x24) & 0x1f) == 0x12)) {
          if (DAT_8333ac7c <= *(float *)(*(int *)(*(int *)(param_1 + 0xbb4) + 0xbb78) + 4)) {
            func_0x82be6c68(0,0,*(int *)(param_1 + 0xbb4),3,0,0,0,0);
          }
        }
      }
    }
  }
  return;
}

