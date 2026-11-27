// rea decompile_all
// name: FUN_82d56990
// address: 0x82d56990
// body: available
// range: 0x82d56990-0x82d56a43 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d56990(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  ulonglong uVar5;
  int iVar6;
  
  iVar3 = FUN_82efc904();
  if ((((*(int *)(iVar3 + 0x1c) != 0) && (-1 < (int)param_2)) &&
      ((int)param_2 < *(int *)(iVar3 + 4))) &&
     (iVar2 = (int)((param_2 & 0xffffffff) << 2), 0 < *(int *)(iVar2 + *(int *)(iVar3 + 0x1c)))) {
    FUN_82efca20(iVar3 + 0x118,0,0x80);
    uVar5 = (ulonglong)*(uint *)(iVar3 + 0xc);
    if (0 < (int)*(uint *)(iVar3 + 0xc)) {
      iVar6 = 0;
      do {
        iVar1 = *(int *)(iVar2 + *(int *)(iVar3 + 0x38));
        if (iVar1 != 0) {
          iVar1 = *(int *)(iVar1 + iVar6);
          if (iVar1 != 0) {
            uVar4 = func_0x8236c5b8(iVar1,0,0,0);
            *(undefined4 *)(iVar6 + iVar3 + 0x118) = uVar4;
          }
        }
        uVar5 = uVar5 - 1;
        iVar6 = iVar6 + 4;
      } while (uVar5 != 0);
    }
  }
  return;
}

