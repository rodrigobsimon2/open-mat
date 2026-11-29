// rea decompile_all
// name: FUN_82b96628
// address: 0x82b96628
// body: available
// range: 0x82b96628-0x82b9669f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a72ebb3fed95d25033fd4be72e108c3200ff5e4c89f642098563921efb778825
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/post_bout2_probe/seeds.tsv (sha256 11730041cae0ab5a6333a1cfb4b7e62da3aab2923da2ddd96599b8acd7bda9e6: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b96628(void)

{
  int *piVar1;
  int iVar2;
  longlong lVar3;
  undefined4 *puVar4;
  
  iVar2 = FUN_82efc904();
  lVar3 = 4;
  puVar4 = (undefined4 *)(iVar2 + 0x5534);
  do {
    piVar1 = (int *)puVar4[1];
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 8))(piVar1,1);
    }
    lVar3 = lVar3 + -1;
    puVar4 = puVar4 + 1;
    *puVar4 = 0;
  } while (lVar3 != 0);
  *(undefined4 *)(iVar2 + 0x554c) = 0;
  *(undefined4 *)(iVar2 + 0x5534) = 0;
  iVar2 = *(int *)(iVar2 + 0x78c);
  if (iVar2 != 0) {
    *(undefined4 *)(iVar2 + 0xb8) = 1;
    *(undefined4 *)(iVar2 + 0xbc) = 1;
    *(undefined4 *)(iVar2 + 0xc0) = 1;
  }
  return;
}

