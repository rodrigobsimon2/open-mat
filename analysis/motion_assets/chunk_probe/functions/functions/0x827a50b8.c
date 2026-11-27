// rea decompile_all
// name: FUN_827a50b8
// address: 0x827a50b8
// body: available
// range: 0x827a50b8-0x827a518b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7bb623cc2a825b2d05612cc9008058a2653ce900825780e17d109e4106715a94
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/chunk_probe/seeds.tsv (sha256 e2822244b32ac1f746e023128cf0eadbf962ef5db0f29cbc347cf45efab895e2: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_827a50b8(undefined8 param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = FUN_82efc908();
  iVar6 = 0;
  func_0x8324bda4(iVar2 + 100);
  *(undefined4 *)(iVar2 + 0x80) = 1;
  if (*(int *)(iVar2 + 0x8c) != 0) {
    uVar1 = *(uint *)(param_2 + 0x1c);
    iVar5 = 0;
    piVar3 = (int *)(iVar2 + 0xa0);
    do {
      if ((piVar3[-4] != 0) && (*piVar3 == -1)) {
        if (iVar5 != -1) {
          iVar4 = iVar5 * 0x14 + iVar2;
          iVar6 = iVar4 + 0x90;
          *(uint *)(iVar4 + 0xa0) = uVar1;
          *(int *)((uVar1 + 10) * 4 + iVar2) = iVar5;
          *(int *)(iVar2 + 0x8c) = *(int *)(iVar2 + 0x8c) + -1;
          *(uint *)(iVar2 + 0x24) = 1 << (uVar1 & 0x3f) | *(uint *)(iVar2 + 0x24);
        }
        break;
      }
      iVar5 = iVar5 + 1;
      piVar3 = piVar3 + 5;
    } while (iVar5 < 10);
  }
  *(undefined4 *)(iVar2 + 0x80) = 0;
  func_0x8324bdb4(iVar2 + 100);
  return iVar6;
}

