// rea decompile_all
// name: FUN_82c36ac8
// address: 0x82c36ac8
// body: available
// range: 0x82c36ac8-0x82c36ca3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c36ac8(undefined8 param_1,undefined4 param_2)

{
  uint *puVar1;
  int iVar3;
  undefined8 uVar2;
  int iVar4;
  undefined4 uVar5;
  uint *puVar6;
  ulonglong uVar7;
  longlong lVar8;
  longlong lVar9;
  undefined4 *puVar10;
  ulonglong uVar11;
  
  iVar3 = FUN_82efc8f0();
  uVar2 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  *(undefined4 *)(iVar3 + 4) = param_2;
  puVar10 = (undefined4 *)(iVar3 + 0x1c);
  lVar8 = 2;
  do {
    if (puVar10[3] != 0) {
      func_0x8279dfd0(puVar10[3],2);
    }
    puVar10[3] = 0;
    if (puVar10[5] != 0) {
      func_0x8279dfd0(puVar10[5],2);
    }
    puVar10[5] = 0;
    puVar10[-3] = 0;
    puVar10[-1] = 0;
    if (puVar10[1] != 0) {
      func_0x8279dfd0(puVar10[1],2);
    }
    lVar8 = lVar8 + -1;
    puVar10 = puVar10 + 1;
    *puVar10 = 0;
  } while (lVar8 != 0);
  puVar1 = *(uint **)(iVar3 + 4);
  uVar7 = 0;
  if (puVar1 != (uint *)0x0) {
    uVar7 = (ulonglong)*puVar1;
  }
  puVar10 = (undefined4 *)(iVar3 + 4);
  lVar8 = 2;
  do {
    lVar9 = (uVar7 & 0x3fffffff) << 2;
    if (0x3fffffff < uVar7) {
      lVar9 = -1;
    }
    iVar4 = func_0x8279d3b0();
    if (iVar4 == 0) {
      uVar5 = func_0x8279dd90((lVar9 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar5 = func_0x8279cf88(lVar9);
    }
    puVar10[7] = uVar5;
    lVar9 = (uVar7 & 0x3fffffff) << 2;
    if (0x3fffffff < uVar7) {
      lVar9 = -1;
    }
    iVar4 = func_0x8279d3b0();
    if (iVar4 == 0) {
      uVar5 = func_0x8279dd90((lVar9 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar5 = func_0x8279cf88(lVar9);
    }
    puVar10[9] = uVar5;
    lVar9 = (uVar7 & 0x3fffffff) << 2;
    if (0x3fffffff < uVar7) {
      lVar9 = -1;
    }
    iVar4 = func_0x8279d3b0();
    if (iVar4 == 0) {
      uVar5 = func_0x8279dd90((lVar9 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar5 = func_0x8279cf88(lVar9);
    }
    puVar10[0xb] = uVar5;
    if (0 < (int)uVar7) {
      iVar4 = 0;
      uVar11 = uVar7;
      puVar6 = puVar1;
      do {
        puVar6 = puVar6 + 0x10;
        *(undefined4 *)(iVar4 + puVar10[7]) = 0;
        if (*(uint *)(iVar3 + 0x48) < *puVar6) {
          *(uint *)(iVar3 + 0x48) = *puVar6;
        }
        *(undefined4 *)(iVar4 + puVar10[9]) = 0;
        *(undefined4 *)(iVar4 + puVar10[0xb]) = 0;
        iVar4 = iVar4 + 4;
        uVar11 = uVar11 - 1;
      } while (uVar11 != 0);
    }
    puVar10[3] = 0;
    lVar8 = lVar8 + -1;
    puVar10[5] = 0;
    puVar10 = puVar10 + 1;
    *puVar10 = 0;
  } while (lVar8 != 0);
  func_0x8279d358(uVar2);
  return;
}

