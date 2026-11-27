// rea decompile_all
// name: FUN_82d55100
// address: 0x82d55100
// body: available
// range: 0x82d55100-0x82d55327 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d55100(undefined8 param_1,int param_2,int param_3)

{
  float fVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  double extraout_f1;
  short local_30 [24];
  
  iVar4 = FUN_82efc90c();
  if (*(int *)(iVar4 + 0xc) != 0) {
    if (param_2 == 0) {
      return;
    }
    fVar1 = (float)((double)*(float *)(*(int *)(iVar4 + 4) + 0xc) - extraout_f1);
    if (fVar1 < 0.0) {
      fVar1 = 0.0;
    }
    *(float *)(*(int *)(iVar4 + 4) + 0xc) = fVar1;
    return;
  }
  if (param_2 != 0) {
    *(float *)(*(int *)(iVar4 + 4) + 0xc) =
         (float)(extraout_f1 + (double)*(float *)(*(int *)(iVar4 + 4) + 0xc));
  }
  if (((param_3 == 0) && (*(int *)(iVar4 + 0x20) == 0)) && (*(int *)(iVar4 + 0x28) == 0)) {
    return;
  }
  iVar2 = *(int *)(iVar4 + 0x14);
  *(undefined4 *)(iVar4 + 0x20) = 0;
  if (iVar2 == -1) {
    if ((-1 < *(int *)(iVar4 + 0x10)) && (*(int *)(iVar4 + 0x10) < 5)) {
      uVar3 = *(undefined4 *)(&DAT_83336bb4 + *(int *)(iVar4 + 0x1c) * 4);
      *(undefined4 *)(iVar4 + 0x14) = 0xffffffff;
      *(undefined4 *)(iVar4 + 0x10) = uVar3;
    }
  }
  else {
    if (((iVar2 == 6) || (iVar2 == 8)) && (*(int *)(iVar4 + 0x18) == 0)) {
      *(undefined4 *)(iVar4 + 0x18) = 1;
      if (*(int *)(iVar4 + 0x28) == 0) {
        *(undefined4 *)(iVar4 + 0x10) = 9;
        goto LAB_82d5521c;
      }
    }
    else if ((iVar2 == 10) || (iVar2 == 0xb)) {
      *(undefined4 *)(iVar4 + 0x18) = 0;
      *(int *)(iVar4 + 0x10) = iVar2;
      *(undefined4 *)(iVar4 + 0x14) = *(undefined4 *)(&DAT_83336bb4 + *(int *)(iVar4 + 0x1c) * 4);
      goto LAB_82d5521c;
    }
    *(int *)(iVar4 + 0x10) = iVar2;
    *(undefined4 *)(iVar4 + 0x14) = 0xffffffff;
  }
LAB_82d5521c:
  *(undefined4 *)(iVar4 + 0x28) = 0;
  if (((*(int *)(iVar4 + 0x10) != -1) && (*(int *)(iVar4 + 0x24) != 0)) &&
     (piVar5 = (int *)(*(int *)(*(int *)(iVar4 + 0x24) + 8) + *(int *)(iVar4 + 0x10) * 0x10),
     *piVar5 != piVar5[1])) {
    FUN_82d54fa8(local_30,iVar4);
    if (-1 < local_30[0]) {
      *(undefined4 *)(*(int *)(iVar4 + 4) + 0x18) = *(undefined4 *)(*(int *)(iVar4 + 4) + 0x10);
      *(undefined4 *)(*(int *)(iVar4 + 4) + 0x14) = *(undefined4 *)(*(int *)(iVar4 + 4) + 0xc);
      *(int *)(*(int *)(iVar4 + 4) + 0x10) = (int)local_30[0];
      iVar2 = *(int *)(iVar4 + 0x10);
      if (iVar2 == 9) {
        *(undefined4 *)(iVar4 + 0x18) = 1;
      }
      else if ((iVar2 == 10) || (iVar2 == 0xb)) {
        *(undefined4 *)(iVar4 + 0x18) = 0;
      }
    }
    *(float *)(*(int *)(iVar4 + 4) + 0xc) = (float)(longlong)*(int *)(iVar4 + 0x2c);
    *(undefined1 *)(*(int *)(iVar4 + 4) + 3) = 0;
    *(undefined1 *)(*(int *)(iVar4 + 4) + 4) = 0;
    *(undefined4 *)(iVar4 + 0x2c) = 0;
  }
  return;
}

