// rea decompile_all
// name: FUN_82c369f0
// address: 0x82c369f0
// body: available
// range: 0x82c369f0-0x82c36ac7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c369f0(void)

{
  undefined4 *puVar1;
  int iVar2;
  ulonglong uVar3;
  longlong lVar4;
  int *piVar5;
  ulonglong uVar6;
  
  puVar1 = (undefined4 *)FUN_82efc904();
  *puVar1 = &PTR_FUN_82139e80;
  uVar3 = 0;
  if ((uint *)puVar1[1] != (uint *)0x0) {
    uVar3 = (ulonglong)*(uint *)puVar1[1];
  }
  piVar5 = puVar1 + 0xc;
  lVar4 = 2;
  do {
    if (0 < (int)uVar3) {
      iVar2 = 0;
      uVar6 = uVar3;
      do {
        *(undefined4 *)(piVar5[-2] + iVar2) = 0;
        *(undefined4 *)(*piVar5 + iVar2) = 0;
        *(undefined4 *)(iVar2 + piVar5[-4]) = 0;
        iVar2 = iVar2 + 4;
        uVar6 = uVar6 - 1;
      } while (uVar6 != 0);
    }
    if (piVar5[-2] != 0) {
      func_0x8279dfd0(piVar5[-2],2);
    }
    piVar5[-2] = 0;
    if (*piVar5 != 0) {
      func_0x8279dfd0(*piVar5,2);
    }
    *piVar5 = 0;
    if (piVar5[-4] != 0) {
      func_0x8279dfd0(piVar5[-4],2);
    }
    piVar5[-8] = 0;
    lVar4 = lVar4 + -1;
    piVar5[-6] = 0;
    piVar5[-10] = 0;
    piVar5[-4] = 0;
    piVar5 = piVar5 + 1;
  } while (lVar4 != 0);
  puVar1[1] = 0;
  return;
}

