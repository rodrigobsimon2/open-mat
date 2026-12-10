// rea decompile_all
// name: entry
// address: 0x82bd1838
// body: available
// range: 0x82bd1838-0x82bd18d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fe2ba02461b74a62f24140ac6efa9dae9546ff3271985f80a529fdc46f11b1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony3_probe/seeds.tsv (sha256 0ffff83ca71440801dcb31c7811f6b9fd7430c270f4df386006e64dec8708524: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void entry(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  
  puVar1 = (undefined4 *)FUN_82efc908();
  *puVar1 = &DAT_82135be8;
  func_0x82bcef10();
  func_0x82bce068(puVar1);
  func_0x82bd05e8(puVar1);
  iVar2 = 3;
  puVar3 = puVar1 + 0x251;
  do {
    puVar3[-3] = 0;
    if (puVar3[-2] != 0) {
      func_0x8279dfd0(puVar3[-2],0);
      puVar3[-2] = 0;
    }
    iVar2 = iVar2 + -1;
    puVar3 = puVar3 + -3;
  } while (-1 < iVar2);
  FUN_82c48d80(puVar1 + 0xff);
  if (puVar1[0xf9] != 0) {
    puVar1[0xf9] = 0;
    func_0x8324bdb4(puVar1 + 0xf2);
  }
  if (puVar1[0xfa] != 0) {
    puVar1[0xfa] = 0;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

