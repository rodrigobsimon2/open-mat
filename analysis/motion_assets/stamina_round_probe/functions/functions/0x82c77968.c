// rea decompile_all
// name: FUN_82c77968
// address: 0x82c77968
// body: available
// range: 0x82c77968-0x82c77a07 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c77968(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  longlong lVar4;
  undefined8 uVar5;
  
  iVar1 = FUN_82efc908();
  puVar3 = (undefined4 *)(iVar1 + 0x724c);
  puVar2 = (undefined4 *)(iVar1 + 0xdb0);
  lVar4 = 5;
  *(undefined4 *)(iVar1 + 0xdb0) = *(undefined4 *)(iVar1 + 0x724c);
  do {
    puVar3 = puVar3 + 1;
    puVar2 = puVar2 + 1;
    *puVar2 = *puVar3;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  uVar5 = FUN_82ee1068(iVar1 + 0xdb0);
  func_0x82c75560(iVar1 + 0xdb0);
  func_0x82c755f0(uVar5,iVar1 + 0xdb4);
  puVar3 = (undefined4 *)(iVar1 + 0xdb0);
  lVar4 = 5;
  puVar2 = (undefined4 *)(iVar1 + 0x7264);
  *(undefined4 *)(iVar1 + 0x7264) = *(undefined4 *)(iVar1 + 0xdb0);
  do {
    puVar3 = puVar3 + 1;
    puVar2 = puVar2 + 1;
    *puVar2 = *puVar3;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  return;
}

