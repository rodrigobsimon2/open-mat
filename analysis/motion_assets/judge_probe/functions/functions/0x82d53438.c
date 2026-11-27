// rea decompile_all
// name: FUN_82d53438
// address: 0x82d53438
// body: available
// range: 0x82d53438-0x82d53513 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d53438(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar2;
  int iVar3;
  undefined8 uVar1;
  longlong lVar4;
  
  iVar2 = FUN_82efc900();
  *(undefined4 *)(iVar2 + 0xa0) = 1;
  iVar3 = func_0x82efb700(DAT_83576fec);
  if (((int)param_2 < iVar3) && ((int)param_3 < iVar3)) {
    iVar3 = func_0x82edb578(DAT_83576fec,param_2);
    lVar4 = 0;
    if (0 < iVar3) {
      do {
        uVar1 = func_0x82edb5a0(DAT_83576fec,lVar4,param_2);
        if (-1 < (int)uVar1) {
          func_0x82d52890(iVar2,uVar1);
        }
        lVar4 = lVar4 + 1;
      } while ((int)lVar4 < iVar3);
    }
    iVar3 = func_0x82edb578(DAT_83576fec,param_3);
    lVar4 = 0;
    if (0 < iVar3) {
      do {
        uVar1 = func_0x82edb5a0(DAT_83576fec,lVar4,param_3);
        if (-1 < (int)uVar1) {
          FUN_82d52940(iVar2,uVar1);
        }
        lVar4 = lVar4 + 1;
      } while ((int)lVar4 < iVar3);
    }
  }
  return;
}

