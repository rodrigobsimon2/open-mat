// rea decompile_all
// name: FUN_8224ce50
// address: 0x8224ce50
// body: available
// range: 0x8224ce50-0x8224cf13 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8224ce50(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  
  puVar2 = (undefined4 *)FUN_82efc908();
  *puVar2 = &PTR_FUN_820020dc;
  func_0x8224c118();
  iVar3 = 0;
  if (0 < (int)puVar2[0x54]) {
    iVar4 = 0;
    do {
      iVar1 = *(int *)(puVar2[0x53] + iVar4);
      if ((iVar1 != 0) && (iVar1 != 0)) {
        func_0x8279dfd0(iVar1,1);
      }
      iVar3 = iVar3 + 1;
      *(undefined4 *)(puVar2[0x53] + iVar4) = 0;
      iVar4 = iVar4 + 4;
    } while (iVar3 < (int)puVar2[0x54]);
  }
  if (puVar2[0x53] != 0) {
    func_0x8279dfd0(puVar2[0x53],2);
  }
  puVar2[0x53] = 0;
  if (puVar2[0x62] != 0) {
    puVar2[0x62] = 0;
    func_0x8324bdb4(puVar2 + 0x5b);
  }
  if (puVar2[99] != 0) {
    puVar2[99] = 0;
  }
  return;
}

