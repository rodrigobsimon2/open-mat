// rea decompile_all
// name: FUN_82d56f40
// address: 0x82d56f40
// body: available
// range: 0x82d56f40-0x82d56fc3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d56f40(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  longlong lVar5;
  ulonglong uVar6;
  
  iVar2 = FUN_82efc90c();
  uVar1 = *(uint *)(iVar2 + 4);
  uVar6 = (ulonglong)uVar1;
  lVar5 = ((ulonglong)uVar1 & 0x3fffffff) << 2;
  if (0x3fffffff < uVar6) {
    lVar5 = -1;
  }
  iVar3 = func_0x8279d3b0();
  if (iVar3 == 0) {
    uVar4 = func_0x8279dd90((lVar5 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar4 = func_0x8279cf88(lVar5);
  }
  *(undefined4 *)(iVar2 + 0x1c) = uVar4;
  if (0 < (int)uVar1) {
    iVar3 = 0;
    do {
      *(undefined4 *)(iVar3 + *(int *)(iVar2 + 0x1c)) = 0;
      iVar3 = iVar3 + 4;
      uVar6 = uVar6 - 1;
    } while (uVar6 != 0);
  }
  return;
}

