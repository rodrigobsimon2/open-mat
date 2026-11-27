// rea decompile_all
// name: FUN_82ef1268
// address: 0x82ef1268
// body: available
// range: 0x82ef1268-0x82ef13d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8a4a6f7bfc0449b04d0ffaa551343aece06e40296b33f429d0e90f5e7013a9d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wazatbl_probe/seeds.tsv (sha256 bf81b7b256bf937bc1e9619a1416143ea8d3de986cddcfae8831fdfa8a6a6352: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82ef1268(undefined8 param_1,int param_2,int param_3)

{
  char cVar1;
  longlong lVar2;
  int iVar3;
  ulonglong uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  longlong lVar8;
  
  uVar4 = 0x100000;
  lVar2 = 0;
  iVar3 = 0;
  lVar8 = 2;
  do {
    cVar1 = *(char *)(iVar3 + param_2);
    if ((cVar1 < 'A') || ('Z' < cVar1)) {
      if ((cVar1 < 'a') || ('z' < cVar1)) {
        iVar5 = cVar1 + -0x30;
      }
      else {
        iVar5 = cVar1 + -0x57;
      }
    }
    else {
      iVar5 = cVar1 + -0x37;
    }
    cVar1 = *(char *)(param_2 + 1 + iVar3);
    if ((cVar1 < 'A') || ('Z' < cVar1)) {
      if ((cVar1 < 'a') || ('z' < cVar1)) {
        iVar6 = cVar1 + -0x30;
      }
      else {
        iVar6 = cVar1 + -0x57;
      }
    }
    else {
      iVar6 = cVar1 + -0x37;
    }
    cVar1 = *(char *)(param_2 + 2 + iVar3);
    if ((cVar1 < 'A') || ('Z' < cVar1)) {
      if ((cVar1 < 'a') || ('z' < cVar1)) {
        iVar7 = cVar1 + -0x30;
      }
      else {
        iVar7 = cVar1 + -0x57;
      }
    }
    else {
      iVar7 = cVar1 + -0x37;
    }
    lVar2 = (longlong)iVar7 * (longlong)(int)(uVar4 >> 8) +
            (longlong)iVar6 * (longlong)(int)(uVar4 >> 4) +
            (longlong)iVar5 * (longlong)(int)uVar4 + lVar2;
    uVar4 = uVar4 >> 0xc;
    iVar3 = iVar3 + 3;
    lVar8 = lVar8 + -1;
  } while (lVar8 != 0);
  if (param_3 == 0) {
    return lVar2;
  }
  cVar1 = *(char *)(param_2 + 6);
  uVar4 = 0;
  if (('/' < cVar1) && (cVar1 < ':')) {
    uVar4 = (((longlong)cVar1 - 0x30U) + ((longlong)cVar1 - 0x30U & 0x3fffffff) * 4 & 0x7fffffff) <<
            1;
  }
  cVar1 = *(char *)(param_2 + 7);
  if (('/' < cVar1) && (cVar1 < ':')) {
    uVar4 = ((longlong)cVar1 + uVar4) - 0x30;
  }
  if ((int)uVar4 < 1) {
    return lVar2;
  }
  return (uVar4 + (uVar4 & 0x1fffffff) * 8 & 0x3ff) * 0x400000 + lVar2;
}

