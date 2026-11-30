// rea decompile_all
// name: thunk_FUN_82e17568
// address: 0x82e18118
// body: available
// range: 0x82e18118-0x82e1811b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void thunk_FUN_82e17568(void)

{
  int *piVar1;
  int iVar2;
  longlong lVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int iVar6;
  
  iVar2 = FUN_82efc8fc();
  puVar5 = (undefined4 *)(iVar2 + -4);
  puVar4 = (undefined4 *)(iVar2 + 0x58);
  lVar3 = 5;
  do {
    iVar6 = 0;
    do {
      piVar1 = *(int **)(puVar5[1] + iVar6);
      if ((piVar1 != (int *)0x0) && (piVar1 != (int *)0x0)) {
        (**(code **)(*piVar1 + 4))(piVar1,1);
      }
      *(undefined4 *)(puVar5[1] + iVar6) = 0;
      iVar6 = iVar6 + 4;
      puVar5[0x12] = 0;
      puVar4[1] = 0xffffffff;
      *puVar4 = 0xffffffff;
    } while (iVar6 < 0xc);
    if (puVar5[1] != 0) {
      func_0x8279dfd0(puVar5[1],2);
    }
    lVar3 = lVar3 + -1;
    puVar5 = puVar5 + 1;
    *puVar5 = 0;
    puVar4 = puVar4 + 2;
  } while (lVar3 != 0);
  *(undefined4 *)(iVar2 + 0x38) = 0;
  *(undefined4 *)(iVar2 + 0x34) = 0;
  if (*(int *)(iVar2 + 0x28) != 0) {
    func_0x8279dfd0(*(int *)(iVar2 + 0x28),2);
  }
  *(undefined4 *)(iVar2 + 0x28) = 0;
  if (*(int *)(iVar2 + 0x2c) != 0) {
    func_0x8279dfd0(*(int *)(iVar2 + 0x2c),2);
  }
  *(undefined4 *)(iVar2 + 0x2c) = 0;
  *(undefined4 *)(iVar2 + 0x30) = 0;
  return;
}

