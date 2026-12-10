// rea decompile_all
// name: FUN_82c48d80
// address: 0x82c48d80
// body: available
// range: 0x82c48d80-0x82c48e37 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fe2ba02461b74a62f24140ac6efa9dae9546ff3271985f80a529fdc46f11b1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony3_probe/seeds.tsv (sha256 0ffff83ca71440801dcb31c7811f6b9fd7430c270f4df386006e64dec8708524: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82c48d80(void)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  
  iVar1 = FUN_82efc908();
  (**(code **)(*(int *)(iVar1 + 4) + 4))(iVar1 + 4);
  puVar2 = (undefined4 *)(iVar1 + 0x3a0);
  (**(code **)(*(int *)(iVar1 + 0x3a0) + 4))(puVar2);
  piVar3 = (int *)(iVar1 + 0x4ac);
  (**(code **)(*piVar3 + 4))(piVar3);
  *piVar3 = (int)&DAT_8213a384;
  if (*(int *)(iVar1 + 0x4b4) != 0) {
    func_0x827e4be0();
    *(undefined4 *)(iVar1 + 0x4b4) = 0;
  }
  *piVar3 = (int)&DAT_8213a33c;
  *puVar2 = &PTR_FUN_8213a360;
  FUN_82c47a20(puVar2);
  func_0x82c47208(puVar2);
  *puVar2 = &DAT_8213a33c;
  func_0x82c48c40(iVar1 + 4);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

