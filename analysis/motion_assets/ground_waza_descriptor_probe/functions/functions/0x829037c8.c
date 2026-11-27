// rea decompile_all
// name: FUN_829037c8
// address: 0x829037c8
// body: available
// range: 0x829037c8-0x82903893 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dacfc6ee1495cbdaf89b904a2f3825f5a7299de0a46c8823bf648ee992a7d757
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_waza_descriptor_probe/seeds.tsv (sha256 4944f4d562097e3e8b0d235d22cba55ac9c84dd473f4688d36f2c33b942c5a0f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_829037c8(void)

{
  int iVar1;
  longlong lVar2;
  undefined4 *puVar3;
  
  iVar1 = FUN_82efc908();
  puVar3 = (undefined4 *)(iVar1 + 0xc);
  lVar2 = 0xff;
  do {
    *puVar3 = 0;
    puVar3[1] = 0;
    *(undefined1 *)(puVar3 + 2) = 0;
    FUN_82efca20(puVar3 + 3,0,0x80);
    FUN_82efca20(puVar3 + 0x23,0,0xa0);
    FUN_82efca20(puVar3 + 0x4b,0xff,0x80);
    FUN_82efca20(puVar3 + 0x6b,0,0x80);
    FUN_82efca20(puVar3 + 0x8b,0,0xa0);
    FUN_82efca20(puVar3 + 0xb3,0xff,0x80);
    puVar3[0xd3] = 0;
    puVar3[0xd4] = 0;
    lVar2 = lVar2 + -1;
    puVar3 = puVar3 + 0xd5;
  } while (-1 < lVar2);
  FUN_82903748(iVar1 + 0x3540c);
  func_0x82902c08(iVar1);
  *(undefined4 *)(iVar1 + 0x36e28) = 0;
  *(undefined4 *)(iVar1 + 0x36e2c) = 0;
  return iVar1;
}

