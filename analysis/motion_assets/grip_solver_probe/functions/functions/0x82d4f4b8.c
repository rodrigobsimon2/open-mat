// rea decompile_all
// name: FUN_82d4f4b8
// address: 0x82d4f4b8
// body: available
// range: 0x82d4f4b8-0x82d4f5b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d4f4b8(int param_1,int param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  longlong lVar3;
  int iVar4;
  ulonglong uVar5;
  int iVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  int iVar9;
  longlong lVar10;
  
  iVar6 = param_1 + 0x10;
  iVar9 = 0;
  uVar5 = 1;
  iVar4 = param_2 + 0x70;
  lVar3 = 9;
  do {
    if ((*(uint *)(((iVar9 >> 5) + 0x148) * 4 + param_2) & (uint)uVar5) != 0) {
      puVar7 = (undefined8 *)(iVar6 + -8);
      puVar8 = (undefined8 *)((param_2 - param_1) + iVar6 + -8);
      lVar10 = 6;
      do {
        puVar8 = puVar8 + 1;
        puVar7 = puVar7 + 1;
        *puVar7 = *puVar8;
        lVar10 = lVar10 + -1;
      } while (lVar10 != 0);
    }
    uVar1 = uVar5 << 1;
    uVar5 = uVar5 >> 0x1f;
    if ((*(uint *)(((iVar9 + 1 >> 5) + 0x148) * 4 + param_2) & ((uint)uVar1 | (uint)uVar5)) != 0) {
      puVar8 = (undefined8 *)(iVar4 + -0x38);
      puVar7 = (undefined8 *)(iVar6 + 0x28);
      lVar10 = 6;
      do {
        puVar8 = puVar8 + 1;
        puVar7 = puVar7 + 1;
        *puVar7 = *puVar8;
        lVar10 = lVar10 + -1;
      } while (lVar10 != 0);
    }
    uVar2 = (uVar1 & 0xffffffff) >> 0x1f;
    if ((*(uint *)(((iVar9 + 2 >> 5) + 0x148) * 4 + param_2) &
        ((uint)((uVar1 & 0xffffffff | uVar5) << 1) | (uint)uVar2)) != 0) {
      puVar7 = (undefined8 *)(iVar6 + 0x58);
      puVar8 = (undefined8 *)(iVar4 + -8);
      lVar10 = 6;
      do {
        puVar8 = puVar8 + 1;
        puVar7 = puVar7 + 1;
        *puVar7 = *puVar8;
        lVar10 = lVar10 + -1;
      } while (lVar10 != 0);
    }
    lVar3 = lVar3 + -1;
    uVar5 = ((uVar1 & 0x3fffffff | uVar5) << 1 | uVar2) << 1 | (uVar1 & 0x7fffffff) >> 0x1e;
    iVar9 = iVar9 + 3;
    iVar4 = iVar4 + 0x90;
    iVar6 = iVar6 + 0x90;
  } while (lVar3 != 0);
  return;
}

