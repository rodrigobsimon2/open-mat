// rea decompile_all
// name: FUN_82d52940
// address: 0x82d52940
// body: available
// range: 0x82d52940-0x82d52a73 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d52940(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  
  iVar1 = (**(code **)(**(int **)(param_1 + 0x90) + 0xbc))();
  if ((iVar1 < 0) || (9 < iVar1)) {
    iVar1 = 0;
  }
  else {
    iVar1 = *(int *)((iVar1 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar3 = 0;
  if (0 < *(int *)(param_1 + 0x21c)) {
    piVar5 = (int *)(param_1 + 0x11c);
    do {
      if (*piVar5 == param_2) {
        return;
      }
      iVar3 = iVar3 + 1;
      piVar5 = piVar5 + 1;
    } while (iVar3 < *(int *)(param_1 + 0x21c));
  }
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = *(int *)(iVar1 + 0x7234);
  }
  if ((iVar1 != 0) && (iVar3 = *(int *)(iVar1 + 0x98), iVar3 != 0)) {
    iVar4 = 0;
    if (0 < *(int *)(iVar1 + 0x94)) {
      iVar6 = 0;
      iVar2 = iVar3;
      do {
        if (*(int *)(iVar2 + 4) == param_2) {
          if (iVar4 * 0x40 + iVar3 == 0) {
            return;
          }
          *(int *)((*(int *)(param_1 + 0x21c) + 0x47) * 4 + param_1) = param_2;
          *(int *)(param_1 + 0x21c) = *(int *)(param_1 + 0x21c) + 1;
          return;
        }
        iVar4 = iVar4 + 1;
        iVar6 = iVar6 + 0x40;
        iVar2 = iVar6 + iVar3;
      } while (iVar4 < *(int *)(iVar1 + 0x94));
    }
  }
  return;
}

