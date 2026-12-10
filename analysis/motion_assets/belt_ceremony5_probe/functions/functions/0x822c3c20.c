// rea decompile_all
// name: FUN_822c3c20
// address: 0x822c3c20
// body: available
// range: 0x822c3c20-0x822c3dab inclusive
// range: 0x822c3e38-0x822c3e43 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 20ef01729c8cbbc0a14e64cb0ec53f800fffafbb88150e01c0ce2f9ce5313c9c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony5_probe/seeds.tsv (sha256 83ebfa96be2c29bc104f32ff3b844468f7cb08dee8703c37d99532b03614f58a: 17 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 16 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_822c3c20(void)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  iVar1 = FUN_82efc90c();
  if (*(int *)(iVar1 + 0x164) == 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  iVar3 = 0;
  bVar2 = false;
  if (DAT_8344ac98 != 0) {
    iVar3 = *(int *)(*(int *)(iVar1 + 0x15c) * 0x1b8 + DAT_8344ac98 + 0x4840);
  }
  if ((*(int *)(iVar1 + 0x160) == 4) && ((iVar3 == 0x10 || (*(int *)(iVar1 + 0x184) != 0)))) {
    bVar2 = true;
  }
  if (((*(int *)(iVar1 + 0x168) == 0) && (*(int *)(iVar1 + 0x170) < *(int *)(iVar1 + 0x174))) &&
     (!bVar2)) {
    func_0x82ecf7e8(0x16,0);
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

