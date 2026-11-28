// rea decompile_all
// name: FUN_82b7ed60
// address: 0x82b7ed60
// body: available
// range: 0x82b7ed60-0x82b7ee37 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b7ed60(void)

{
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  ulonglong uVar1;
  ulonglong uVar5;
  int iVar6;
  
  iVar2 = FUN_82efc908();
  uVar3 = func_0x82ecf7e8(0x15,0);
  *(undefined4 *)(iVar2 + 0xa0) = uVar3;
  if (*(int *)(iVar2 + 0x90) != 0) {
    func_0x82cd8908(*(int *)(iVar2 + 0x90),0);
  }
  if (*(int *)(iVar2 + 0x94) != 0) {
    func_0x82cd8908(*(int *)(iVar2 + 0x94),1);
  }
  if (*(int *)(iVar2 + 0x98) != 0) {
    func_0x82cd8908(*(int *)(iVar2 + 0x98),0);
  }
  if (*(int *)(iVar2 + 0x9c) != 0) {
    func_0x82cd8908(*(int *)(iVar2 + 0x9c),1);
  }
  iVar4 = func_0x82ed0768();
  iVar6 = 0x24;
  uVar5 = (ulonglong)*(uint *)((iVar4 + (*(int *)(iVar2 + 0xa4) + 0x12) * 2) * 4 + iVar2);
  do {
    iVar4 = 0;
    do {
      uVar1 = (ulonglong)*(uint *)((iVar6 + iVar4) * 4 + iVar2);
      if ((uVar1 != 0) && (uVar1 != uVar5)) {
        func_0x82cd2228(uVar1,uVar5 + 0x380);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < 2);
    iVar6 = iVar6 + 2;
  } while (iVar6 < 0x28);
  return;
}

