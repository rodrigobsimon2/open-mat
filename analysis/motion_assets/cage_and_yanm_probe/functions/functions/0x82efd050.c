// rea decompile_all
// name: FUN_82efd050
// address: 0x82efd050
// body: available
// range: 0x82efd050-0x82efd133 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e8955c3b604cc04a2a6585b056d4fe12790b60984f0e3690192c9bb1b210905a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/cage_and_yanm_probe/seeds.tsv (sha256 2a37ddcaeb963077828c787af6c8a87ba6114f8a8d56323462b74dd9ab03ebd4: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_82efd050(void)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 *puVar3;
  int iVar4;
  uint uVar5;
  undefined4 uStack_60;
  
  uStack_60 = FUN_82efc8f4();
  func_0x82f015c0();
  puVar1 = puRam835ac550;
  puVar3 = puRam835ac54c;
  if (puRam835ac550 <= puRam835ac54c) {
    iVar4 = (int)puRam835ac54c - (int)puRam835ac550;
    uVar5 = iVar4 + 4;
    if (3 < uVar5) {
      uVar2 = func_0x82f07de8(puRam835ac550);
      if (uVar2 < uVar5) {
        uVar5 = uVar2;
        if (0x7ff < uVar2) {
          uVar5 = 0x800;
        }
        if (((uVar5 + uVar2 < uVar2) ||
            (puVar3 = (undefined4 *)func_0x82f07cf8(puVar1), puVar3 == (undefined4 *)0x0)) &&
           ((uVar2 + 0x10 < uVar2 ||
            (puVar3 = (undefined4 *)func_0x82f07cf8(puVar1), puVar3 == (undefined4 *)0x0))))
        goto LAB_82efd114;
        puRam835ac550 = puVar3;
        puVar3 = puRam835ac550 + (iVar4 >> 2);
      }
      puRam835ac54c = puVar3 + 1;
      *puVar3 = uStack_60;
      goto LAB_82efc944;
    }
  }
LAB_82efd114:
  uStack_60 = 0;
LAB_82efc944:
  FUN_82efd134();
  return uStack_60;
}

