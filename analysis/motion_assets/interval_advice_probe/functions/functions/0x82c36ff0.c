// rea decompile_all
// name: FUN_82c36ff0
// address: 0x82c36ff0
// body: available
// range: 0x82c36ff0-0x82c3703f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c3703c to 0x82c36d30 FUN_82c36d30 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c36ff0(int param_1)

{
  ulonglong uVar1;
  longlong lVar2;
  undefined4 *puVar3;
  int iVar4;
  ulonglong uVar5;
  
  uVar1 = 0;
  if (*(uint **)(param_1 + 4) != (uint *)0x0) {
    uVar1 = (ulonglong)**(uint **)(param_1 + 4);
  }
  puVar3 = (undefined4 *)(param_1 + 4);
  lVar2 = 2;
  do {
    if (0 < (int)uVar1) {
      iVar4 = 0;
      uVar5 = uVar1;
      do {
        *(undefined4 *)(puVar3[7] + iVar4) = 0;
        iVar4 = iVar4 + 4;
        uVar5 = uVar5 - 1;
      } while (uVar5 != 0);
    }
    lVar2 = lVar2 + -1;
    puVar3 = puVar3 + 1;
    *puVar3 = 0;
  } while (lVar2 != 0);
  FUN_82c36d30();
  return;
}

