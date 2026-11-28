// rea decompile_all
// name: FUN_822d4828
// address: 0x822d4828
// body: available
// range: 0x822d4828-0x822d4893 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822d4828(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  longlong lVar4;
  undefined4 *puVar5;
  
  iVar1 = FUN_82efc90c();
  puVar5 = (undefined4 *)(iVar1 + 0x3ec);
  lVar4 = 8;
  do {
    if (puVar5[-3] == 4) {
      uVar3 = *puVar5;
      uVar2 = func_0x8225d470();
      iVar1 = func_0x8225db90(uVar2,uVar3);
      if ((iVar1 == 0) && (puVar5[2] == 0)) {
        uVar3 = *puVar5;
        uVar2 = func_0x8225d470();
        uVar3 = func_0x8225e000(uVar2,uVar3);
        puVar5[8] = uVar3;
      }
    }
    lVar4 = lVar4 + -1;
    puVar5 = puVar5 + 0x15;
  } while (lVar4 != 0);
  return;
}

