// rea decompile_all
// name: FUN_82be0af8
// address: 0x82be0af8
// body: available
// range: 0x82be0af8-0x82be0bab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be0af8(void)

{
  uint uVar1;
  undefined4 *puVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  longlong lVar5;
  undefined4 *puVar6;
  
  puVar2 = (undefined4 *)FUN_82efc904();
  puVar6 = puVar2 + 5;
  lVar5 = 0x50;
  do {
    if (puVar6[1] != 0) {
      func_0x8279dfd0(puVar6[1],2);
    }
    lVar5 = lVar5 + -1;
    puVar6 = puVar6 + 1;
    *puVar6 = 0;
  } while (lVar5 != 0);
  uVar3 = (ulonglong)(uint)puVar2[1];
  puVar2[0x56] = 0;
  if (uVar3 != 0) {
    uVar1 = *(uint *)(puVar2[1] - 0x10);
    uVar4 = (ulonglong)uVar1;
    lVar5 = (uVar4 + ((ulonglong)uVar1 & 0x7fffffff) * 2 & 0xffffff) * 0x100 + uVar3;
    while (uVar4 = uVar4 - 1, -1 < (longlong)uVar4) {
      lVar5 = lVar5 + -0x300;
      func_0x82236e78(lVar5);
    }
    func_0x8279dfd0(uVar3 - 0x10,2);
  }
  puVar2[1] = 0;
  if (puVar2[3] != 0) {
    func_0x8279dfd0(puVar2[3],2);
  }
  puVar2[3] = 0;
  *puVar2 = 0;
  return;
}

