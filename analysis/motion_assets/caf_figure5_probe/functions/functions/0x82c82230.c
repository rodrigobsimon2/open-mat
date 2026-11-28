// rea decompile_all
// name: FUN_82c82230
// address: 0x82c82230
// body: available
// range: 0x82c82230-0x82c822ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d680e79d1741ff043af3a98328a276d877a4fec44e6ba2e162ef9132df8a9cd5
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c822a8 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure5_probe/seeds.tsv (sha256 64303da7d92f5d22a6da864b1bac51356795ddeb9f41e44f7b51c229494881bc: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c82230(void)

{
  int iVar2;
  undefined8 uVar1;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined **ppuVar5;
  
  iVar2 = FUN_82efc904();
  func_0x82c81d80();
  ppuVar5 = &PTR_DAT_83335c70;
  puVar4 = (undefined4 *)(iVar2 + 0x58c);
  do {
    if (*ppuVar5 == (undefined *)0x0) {
      uVar3 = 0xffffffff;
    }
    else {
      uVar1 = func_0x82754e18();
      uVar3 = func_0x82754e90(iVar2,uVar1);
    }
    ppuVar5 = ppuVar5 + 1;
    puVar4 = puVar4 + 1;
    *puVar4 = uVar3;
  } while ((int)ppuVar5 < -0x7ccca320);
  if (*(int *)(iVar2 + 0x590) == -1) {
    *(int *)(iVar2 + 0x590) = 0;
  }
  FUN_82efc954();
  return;
}

