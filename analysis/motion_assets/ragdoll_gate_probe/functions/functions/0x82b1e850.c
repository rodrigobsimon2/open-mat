// rea decompile_all
// name: FUN_82b1e850
// address: 0x82b1e850
// body: available
// range: 0x82b1e850-0x82b1e923 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b1e850(undefined8 param_1,int param_2,int param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  ulonglong uVar4;
  int iVar5;
  
  iVar3 = FUN_82efc90c();
  if (DAT_83574a08 != 0) {
    iVar1 = *(int *)(DAT_83574a08 + 0x3e2c);
    if (iVar1 != 0) {
      piVar2 = *(int **)(iVar1 + 4);
      if (piVar2 != (int *)0x0) {
        if (param_2 != -1) {
          *(int *)(iVar3 + 0x34) = param_2;
        }
        if (param_3 != -1) {
          *(int *)(iVar3 + 0x38) = param_3;
        }
        *(undefined4 *)(iVar3 + 0x1c) = 1;
        *(int *)(iVar3 + 0x3c) = *(int *)(iVar3 + 0x34);
        (**(code **)(*piVar2 + 0xec))((double)(longlong)*(int *)(iVar3 + 0x34));
        *(undefined4 *)(DAT_83574a08 + 0x3df0) = 0;
        *(undefined4 *)(iVar1 + 0x144) = 2;
        *(undefined4 *)(iVar3 + 0x44) = 0;
        uVar4 = (ulonglong)*(uint *)(iVar3 + 0x38) - (ulonglong)*(uint *)(iVar3 + 0x34);
        iVar5 = (int)uVar4;
        FUN_82c95700(iVar1,(ulonglong)*(uint *)(iVar3 + 0x34),(ulonglong)*(uint *)(iVar3 + 0x38),
                     uVar4 + ((longlong)(iVar5 >> 1) + (ulonglong)(iVar5 < 0 && (uVar4 & 1) != 0) &
                             0x7fffffff) * -2 +
                     (longlong)(iVar5 >> 1) + (ulonglong)(iVar5 < 0 && (uVar4 & 1) != 0));
      }
    }
  }
  return;
}

