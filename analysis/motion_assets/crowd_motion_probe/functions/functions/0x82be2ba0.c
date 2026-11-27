// rea decompile_all
// name: FUN_82be2ba0
// address: 0x82be2ba0
// body: available
// range: 0x82be2ba0-0x82be2c4b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82be2ba0(void)

{
  int iVar1;
  undefined4 *puVar2;
  longlong lVar3;
  int iVar4;
  double dVar5;
  
  iVar1 = FUN_82efc908();
  func_0x82be1e48();
  func_0x82be1e48(iVar1 + 0x508);
  iVar4 = iVar1 + 0xa14;
  lVar3 = 6;
  dVar5 = 0.0;
  do {
    func_0x82be1e48(iVar4);
    FUN_82efca20(iVar4,0,0x508);
    FUN_82efca20(iVar4 + 0x508,0,0x5c);
    *(float *)(iVar4 + 0x570) = (float)dVar5;
    *(float *)(iVar4 + 0x574) = (float)dVar5;
    *(undefined4 *)(iVar4 + 0x564) = 0;
    *(float *)(iVar4 + 0x578) = (float)dVar5;
    *(undefined4 *)(iVar4 + 0x568) = 0;
    *(undefined4 *)(iVar4 + 0x56c) = 0;
    lVar3 = lVar3 + -1;
    iVar4 = iVar4 + 0x57c;
  } while (-1 < lVar3);
  *(float *)(iVar1 + 0xa10) = (float)dVar5;
  puVar2 = (undefined4 *)(iVar1 + 0x3074);
  lVar3 = 7;
  do {
    puVar2 = puVar2 + 1;
    *puVar2 = 0;
    lVar3 = lVar3 + -1;
  } while (lVar3 != 0);
  return iVar1;
}

