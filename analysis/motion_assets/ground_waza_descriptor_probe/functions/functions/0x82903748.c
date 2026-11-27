// rea decompile_all
// name: FUN_82903748
// address: 0x82903748
// body: available
// range: 0x82903748-0x829037c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dacfc6ee1495cbdaf89b904a2f3825f5a7299de0a46c8823bf648ee992a7d757
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x829037c4 to 0x82efc950 FUN_82efc950 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_waza_descriptor_probe/seeds.tsv (sha256 4944f4d562097e3e8b0d235d22cba55ac9c84dd473f4688d36f2c33b942c5a0f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82903748(void)

{
  int iVar1;
  longlong lVar2;
  undefined4 *puVar3;
  
  iVar1 = FUN_82efc900();
  puVar3 = (undefined4 *)(iVar1 + 0x1c);
  lVar2 = 0xf;
  do {
    *puVar3 = 0;
    FUN_82efca20(puVar3 + 1,0,0x100);
    FUN_82efca20(puVar3 + 0x41,0,0x80);
    puVar3[0x61] = 0;
    puVar3[0x62] = 10;
    lVar2 = lVar2 + -1;
    puVar3[99] = 0xffffffff;
    puVar3[100] = 0;
    *(undefined1 *)(puVar3 + 0x65) = 0;
    *(undefined1 *)((int)puVar3 + 0x19a) = 0;
    puVar3 = puVar3 + 0x68;
  } while (-1 < lVar2);
  func_0x82902b78(iVar1);
  FUN_82efc950(iVar1);
  return;
}

