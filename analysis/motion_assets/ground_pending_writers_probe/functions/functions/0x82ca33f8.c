// rea decompile_all
// name: FUN_82ca33f8
// address: 0x82ca33f8
// body: available
// range: 0x82ca33f8-0x82ca351f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 529f524722dbab06ec36f21c643d05da7dbcbef2cc9c2b2c4bd9883fe7aa10e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_pending_writers_probe/seeds.tsv (sha256 559ba5c3030904fb7ac322df8819dddad5ffa6987ae2acfcf49e7efa7b66c325: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ca33f8(void)

{
  int iVar1;
  undefined4 *puVar2;
  longlong lVar3;
  undefined4 *puVar4;
  
  puVar2 = (undefined4 *)FUN_82efc90c();
  *puVar2 = &DAT_8213c2b8;
  func_0x82c9b268();
  puVar4 = (undefined4 *)puVar2[0x109b];
  if (puVar4 != (undefined4 *)0x0) {
    (**(code **)*puVar4)(puVar4,1);
  }
  puVar2[0x109b] = 0;
  if (puVar2[0x1992] != 0) {
    if (puVar2[0x1991] != 0) {
      func_0x8279dfd0(puVar2[0x1991],2);
    }
    puVar2[0x1991] = 0;
    puVar2[0x1992] = 0;
  }
  func_0x82b96628(puVar2);
  if (puVar2[0x1c92] != 0) {
    func_0x8279dfd0(puVar2[0x1c92],2);
  }
  iVar1 = puVar2[0x154b];
  puVar2[0x1c92] = 0;
  if (iVar1 != 0) {
    func_0x82d88100(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  puVar4 = (undefined4 *)puVar2[0x154a];
  puVar2[0x154b] = 0;
  if (puVar4 != (undefined4 *)0x0) {
    (**(code **)*puVar4)(puVar4,1);
  }
  puVar2[0x154a] = 0;
  puVar4 = puVar2 + 0x1968;
  lVar3 = 0xf;
  do {
    puVar4 = puVar4 + -0xe;
    func_0x82e6a318(puVar4);
    lVar3 = lVar3 + -1;
  } while (-1 < lVar3);
  puVar4 = puVar2 + 0x14a9;
  lVar3 = 2;
  do {
    puVar4 = puVar4 + -0xb;
    func_0x82e67ac0(puVar4);
    lVar3 = lVar3 + -1;
  } while (-1 < lVar3);
  func_0x828d5820(puVar2 + 0x10a0);
  func_0x82b64b10(puVar2);
  return;
}

