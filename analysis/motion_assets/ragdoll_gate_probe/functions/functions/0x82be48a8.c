// rea decompile_all
// name: FUN_82be48a8
// address: 0x82be48a8
// body: available
// range: 0x82be48a8-0x82be496f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be48a8(int param_1,ulonglong param_2)

{
  int iVar1;
  int *piVar2;
  
  if ((*(int *)(param_1 + 0xc) != 0) &&
     ((iVar1 = **(int **)(*(int *)(param_1 + 0xc) + 8), iVar1 == 0 || (*(int *)(iVar1 + 8) == 0))))
  {
    if ((param_2 & 0xffffffff) == 0) {
      param_2 = (ulonglong)*(uint *)(DAT_833564a8 + 0x100);
    }
    func_0x82be2d90(param_1,param_2);
    piVar2 = *(int **)(param_1 + 0xd3f0);
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 8))(piVar2,param_2);
    }
    *(int *)(&DAT_83532b00 + *(int *)(*(int *)(param_1 + 0xe0) + 0x664) * 4) = param_1 + 0xbb90;
  }
  return;
}

