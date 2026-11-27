// rea decompile_all
// name: FUN_82d55738
// address: 0x82d55738
// body: available
// range: 0x82d55738-0x82d5576f inclusive
// range: 0x82d55798-0x82d558cb inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82d55738(int param_1,undefined8 param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  ulonglong uVar4;
  
  iVar3 = (int)param_2;
  uVar2 = (undefined4)((ulonglong)param_2 >> 0x20);
  uVar4 = 0xffffffffffffffff;
  uVar1 = func_0x82d555e8();
  switch(uVar1) {
  case 0:
    uVar4 = (ulonglong)*(uint *)(param_1 + 0x14);
    if (iVar3 < 0x15) {
      if ((iVar3 < 9) && (iVar3 != 0)) {
        return uVar4;
      }
      goto LAB_82d557cc;
    }
    break;
  default:
    if (*(int **)(param_1 + 0x18) == (int *)0x0) {
      return uVar4;
    }
    uVar4 = (**(code **)(**(int **)(param_1 + 0x18) + 0xc))();
    return uVar4;
  case 3:
    uVar4 = (ulonglong)*(uint *)(param_1 + 0x14);
    if (iVar3 < 0x1d) {
      if ((iVar3 < 0x15) && (iVar3 != 0)) {
        return uVar4;
      }
      goto LAB_82d557cc;
    }
    break;
  case 4:
    uVar4 = (ulonglong)*(uint *)(param_1 + 0x14);
    if (iVar3 < 0x23) {
      if ((iVar3 != 0x22) && (iVar3 != 0)) {
        if (iVar3 < 0x1e) {
          return uVar4;
        }
        if (0x1f < iVar3) {
          return uVar4;
        }
      }
      goto LAB_82d557cc;
    }
    break;
  case 9:
    if (iVar3 != 0x25) {
      return -(ulonglong)(CONCAT44(uVar2,iVar3) == 0x24) & 0x24;
    }
    return 0x25;
  }
  if (iVar3 != 0x25) {
    return uVar4;
  }
LAB_82d557cc:
  if (iVar3 <= (int)uVar4) {
    return uVar4;
  }
  return CONCAT44(uVar2,iVar3);
}

