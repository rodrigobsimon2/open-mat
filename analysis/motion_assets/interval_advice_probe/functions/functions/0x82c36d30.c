// rea decompile_all
// name: FUN_82c36d30
// address: 0x82c36d30
// body: available
// range: 0x82c36d30-0x82c36d8f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c36d30(int param_1)

{
  uint uVar1;
  longlong lVar2;
  ulonglong uVar3;
  undefined4 *puVar4;
  int iVar5;
  
  puVar4 = (undefined4 *)(param_1 + 0x3c);
  lVar2 = 2;
  do {
    if ((*(uint **)(param_1 + 4) != (uint *)0x0) &&
       (uVar1 = **(uint **)(param_1 + 4), uVar3 = (ulonglong)uVar1, 0 < (int)uVar1)) {
      iVar5 = 0;
      do {
        *(undefined4 *)(puVar4[-5] + iVar5) = 0;
        *(undefined4 *)(puVar4[-3] + iVar5) = 0;
        iVar5 = iVar5 + 4;
        uVar3 = uVar3 - 1;
      } while (uVar3 != 0);
    }
    puVar4[-0xb] = 0;
    lVar2 = lVar2 + -1;
    puVar4[-9] = 0;
    puVar4[-1] = 0;
    puVar4 = puVar4 + 1;
    *puVar4 = 0;
  } while (lVar2 != 0);
  return;
}

