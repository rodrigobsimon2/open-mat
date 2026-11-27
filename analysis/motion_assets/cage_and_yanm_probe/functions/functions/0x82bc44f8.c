// rea decompile_all
// name: FUN_82bc44f8
// address: 0x82bc44f8
// body: available
// range: 0x82bc44f8-0x82bc457f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e8955c3b604cc04a2a6585b056d4fe12790b60984f0e3690192c9bb1b210905a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/cage_and_yanm_probe/seeds.tsv (sha256 2a37ddcaeb963077828c787af6c8a87ba6114f8a8d56323462b74dd9ab03ebd4: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bc44f8(void)

{
  int iVar1;
  longlong lVar2;
  int *piVar3;
  
  iVar1 = FUN_82efc90c();
  piVar3 = (int *)(iVar1 + 0x40);
  lVar2 = 4;
  do {
    if (*piVar3 != 0) {
      func_0x82755568();
      (**(code **)(*(int *)*piVar3 + 0x10))();
    }
    lVar2 = lVar2 + -1;
    piVar3 = piVar3 + 1;
  } while (lVar2 != 0);
  piVar3 = (int *)(iVar1 + 0x90);
  lVar2 = 8;
  do {
    if (*piVar3 != 0) {
      func_0x82755568();
      (**(code **)(*(int *)*piVar3 + 0x10))();
    }
    lVar2 = lVar2 + -1;
    piVar3 = piVar3 + 1;
  } while (lVar2 != 0);
  return;
}

