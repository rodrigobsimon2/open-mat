// rea decompile_all
// name: FUN_827a51e8
// address: 0x827a51e8
// body: available
// range: 0x827a51e8-0x827a5313 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7bb623cc2a825b2d05612cc9008058a2653ce900825780e17d109e4106715a94
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/chunk_probe/seeds.tsv (sha256 e2822244b32ac1f746e023128cf0eadbf962ef5db0f29cbc347cf45efab895e2: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827a51e8(void)

{
  undefined4 *puVar1;
  uint *puVar2;
  uint uVar4;
  longlong lVar3;
  uint *puVar5;
  
  puVar2 = (uint *)FUN_82efc908();
  if (puVar2[0x57] != 0) {
    func_0x823c3010(puVar2[0x57],0xffffffffffffffff);
  }
  uVar4 = 0;
  puVar5 = puVar2;
  if (*puVar2 != 0) {
    do {
      puVar1 = (undefined4 *)puVar5[1];
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)(puVar1,1);
      }
      uVar4 = uVar4 + 1;
      puVar5[1] = 0;
      puVar5 = puVar5 + 1;
    } while (uVar4 < *puVar2);
  }
  puVar5 = puVar2 + 0x22;
  lVar3 = 10;
  do {
    if (puVar5[5] != 0) {
      func_0x8279dfd0(puVar5[5],0);
    }
    lVar3 = lVar3 + -1;
    puVar5 = puVar5 + 5;
    *puVar5 = 0;
  } while (lVar3 != 0);
  if (puVar2[0x57] != 0) {
    func_0x823c2bd0();
    puVar2[0x57] = 0;
  }
  if (puVar2[0x56] != 0) {
    func_0x823c2bd0();
    puVar2[0x56] = 0;
  }
  DAT_833deea8 = 0;
  if (puVar2[0x20] != 0) {
    puVar2[0x20] = 0;
    func_0x8324bdb4(puVar2 + 0x19);
  }
  if (puVar2[0x21] != 0) {
    puVar2[0x21] = 0;
  }
  if (puVar2[0x17] != 0) {
    puVar2[0x17] = 0;
    func_0x8324bdb4(puVar2 + 0x10);
  }
  if (puVar2[0x18] != 0) {
    puVar2[0x18] = 0;
  }
  return;
}

