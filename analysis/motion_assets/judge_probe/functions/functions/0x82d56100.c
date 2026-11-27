// rea decompile_all
// name: FUN_82d56100
// address: 0x82d56100
// body: available
// range: 0x82d56100-0x82d5614b inclusive
// range: 0x82d56174-0x82d561db inclusive
// range: 0x82d56204-0x82d56247 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d56100(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined8 uVar5;
  
  iVar1 = FUN_82d55328();
  if (iVar1 == 0) {
    if (*(int *)(param_1 + 0x10) != 0x25) {
      return;
    }
    if (*(int *)(param_1 + 0x14) != -1) {
      return;
    }
    uVar4 = 0xffffffff;
    uVar2 = func_0x82d555e8(param_1);
    switch(uVar2) {
    case 0:
    case 3:
    case 4:
    case 9:
      uVar4 = 0;
      goto LAB_82d56230;
    default:
      piVar3 = *(int **)(param_1 + 0x18);
      if (piVar3 == (int *)0x0) goto LAB_82d56230;
      uVar5 = 0;
    }
LAB_82d5621c:
    uVar4 = (**(code **)(*piVar3 + 0xc))(piVar3,uVar5);
  }
  else {
    uVar4 = 0xffffffff;
    uVar2 = func_0x82d555e8(param_1);
    switch(uVar2) {
    case 0:
    case 3:
    case 4:
      uVar4 = *(undefined4 *)(param_1 + 0x14);
      break;
    default:
      piVar3 = *(int **)(param_1 + 0x18);
      if (piVar3 == (int *)0x0) break;
      uVar5 = 0x24;
      goto LAB_82d5621c;
    case 9:
      uVar4 = 0x24;
    }
  }
LAB_82d56230:
  *(undefined4 *)(param_1 + 0x14) = uVar4;
  return;
}

