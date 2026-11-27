// rea decompile_all
// name: FUN_82ef13d8
// address: 0x82ef13d8
// body: available
// range: 0x82ef13d8-0x82ef148b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8a4a6f7bfc0449b04d0ffaa551343aece06e40296b33f429d0e90f5e7013a9d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wazatbl_probe/seeds.tsv (sha256 bf81b7b256bf937bc1e9619a1416143ea8d3de986cddcfae8831fdfa8a6a6352: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ef13d8(undefined8 param_1,ulonglong param_2,int param_3,int param_4)

{
  ulonglong uVar1;
  ulonglong uVar2;
  int iVar3;
  
  iVar3 = 0;
  uVar2 = param_2 - (((param_2 & 0xffffffff) / 0x2400000) * 0x2400000 & 0xffc00000);
  do {
    uVar1 = uVar2 & 0xf;
    if (iVar3 == 5) {
      uVar1 = uVar2 & 0xfff;
    }
    if (uVar1 < 10) {
      *(char *)((5 - iVar3) + param_3) = (char)uVar1 + '0';
    }
    else {
      *(char *)((5 - iVar3) + param_3) = (char)uVar1 + '7';
    }
    iVar3 = iVar3 + 1;
    uVar2 = (uVar2 & 0xffffffff) >> 4;
  } while (iVar3 < 6);
  if (param_4 == 0) {
    return;
  }
  uVar2 = (param_2 & 0xffffffff) / 0x2400000;
  *(char *)(param_3 + 6) = (char)(uVar2 / 10) + '0';
  *(char *)(param_3 + 7) = (char)uVar2 + (char)(uVar2 / 10) * -10 + '0';
  return;
}

