// rea decompile_all
// name: FUN_82be2e80
// address: 0x82be2e80
// body: available
// range: 0x82be2e80-0x82be2f9f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be2e80(void)

{
  undefined4 uVar1;
  int iVar3;
  undefined8 uVar2;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 auStack_40 [64];
  
  iVar3 = FUN_82efc904();
  if (((*(int *)(iVar3 + 0xc) != 0) && (iVar4 = **(int **)(*(int *)(iVar3 + 0xc) + 8), iVar4 != 0))
     && (*(int *)(iVar4 + 8) != 0)) {
    uVar1 = *(undefined4 *)(DAT_833564a8 + 0x100);
    uVar2 = func_0x824b6360(0xffffffff833b5e8c);
    iVar4 = func_0x824eb2d8(*(undefined4 *)(iVar3 + 8),uVar2,0);
    iVar6 = 0;
    iVar4 = **(int **)(iVar4 + 0xc);
    if (0 < *(int *)(iVar4 + 0x18)) {
      iVar7 = 0;
      do {
        iVar5 = (**(code **)(**(int **)(*(int *)(iVar4 + 0x14) + iVar7) + 0x18))();
        if (iVar5 == 1) {
          func_0x8259dc78(auStack_40,uVar1,*(undefined4 *)(*(int *)(iVar4 + 0x14) + iVar7));
        }
        iVar6 = iVar6 + 1;
        iVar7 = iVar7 + 4;
      } while (iVar6 < *(int *)(iVar4 + 0x18));
    }
    func_0x82649828(*(undefined4 *)(iVar3 + 0xc));
    iVar3 = *(int *)(iVar3 + 0xc);
    iVar4 = 0;
    if (0 < *(int *)(iVar3 + 0xc)) {
      iVar6 = 0;
      do {
        (**(code **)(**(int **)(iVar6 + *(int *)(iVar3 + 8)) + 0x18))();
        iVar4 = iVar4 + 1;
        iVar6 = iVar6 + 4;
      } while (iVar4 < *(int *)(iVar3 + 0xc));
    }
  }
  return;
}

