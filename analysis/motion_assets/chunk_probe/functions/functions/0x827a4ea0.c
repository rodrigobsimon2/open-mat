// rea decompile_all
// name: FUN_827a4ea0
// address: 0x827a4ea0
// body: available
// range: 0x827a4ea0-0x827a4fd7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7bb623cc2a825b2d05612cc9008058a2653ce900825780e17d109e4106715a94
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/chunk_probe/seeds.tsv (sha256 e2822244b32ac1f746e023128cf0eadbf962ef5db0f29cbc347cf45efab895e2: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827a4ea0(undefined8 param_1,ulonglong param_2,ulonglong param_3,undefined8 param_4)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = FUN_82efc8f4();
  if ((param_2 & 0xffffffff) != 0) {
    if (*(int *)(iVar1 + 0x158) != 0) {
      func_0x823c3010(*(int *)(iVar1 + 0x158),0xffffffffffffffff);
    }
    iVar4 = iVar1 + 100;
    func_0x8324bda4(iVar4);
    piVar2 = (int *)(iVar1 + 0x90);
    *(undefined4 *)(iVar1 + 0x80) = 1;
    iVar5 = 0;
    do {
      if (*piVar2 == 0) {
        if (-1 < iVar5) {
          if (*(int *)(iVar1 + 0x15c) != 0) {
            func_0x823c2fd8();
          }
          iVar3 = *(int *)(iVar1 + 0x88) + 1;
          *(int *)(iVar1 + 0x88) = iVar3;
          *(int *)(iVar1 + 0x8c) = *(int *)(iVar1 + 0x8c) + 1;
          if ((iVar3 == 10) && (*(int *)(iVar1 + 0x158) != 0)) {
            func_0x823c2fd8();
          }
          iVar3 = iVar5 * 0x14 + iVar1;
          *(int *)(iVar3 + 0x94) = (int)param_2;
          if ((param_3 & 0xffffffff) == 0) {
            *(undefined4 *)(iVar3 + 0x98) = 0;
          }
          else {
            *(undefined4 *)(iVar3 + 0x98) = *(undefined4 *)(iVar3 + 0x9c);
            FUN_82efcac0(*(undefined4 *)(iVar3 + 0x9c),param_3,param_4);
          }
          *(undefined4 *)(iVar3 + 0x90) = 1;
          *(undefined4 *)((iVar5 + 8) * 0x14 + iVar1) = 0xffffffff;
        }
        *(undefined4 *)(iVar1 + 0x80) = 0;
        func_0x8324bdb4(iVar4);
        return;
      }
      iVar5 = iVar5 + 1;
      piVar2 = piVar2 + 5;
    } while (iVar5 < 10);
    *(undefined4 *)(iVar1 + 0x80) = 0;
    func_0x8324bdb4(iVar4);
  }
  return;
}

