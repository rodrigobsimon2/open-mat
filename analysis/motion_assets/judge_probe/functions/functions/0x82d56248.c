// rea decompile_all
// name: FUN_82d56248
// address: 0x82d56248
// body: available
// range: 0x82d56248-0x82d564ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d56248(undefined8 param_1,int param_2,int param_3)

{
  float fVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  bool bVar7;
  uint uVar6;
  undefined8 uVar8;
  double extraout_f1;
  double dVar9;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  
  iVar3 = FUN_82efc908();
  *(int *)(iVar3 + 0x30) = param_3;
  dVar9 = extraout_f1;
  FUN_82d56100();
  if (*(int *)(iVar3 + 0xc) != 0) {
    if (param_2 == 0) {
      return;
    }
    iVar4 = *(int *)(iVar3 + 4);
    if (*(char *)(iVar4 + 3) <= *(char *)(iVar4 + 4)) {
      fVar1 = (float)((double)*(float *)(iVar4 + 0xc) - dVar9);
      if (fVar1 < 0.0) {
        fVar1 = 0.0;
      }
      *(float *)(iVar4 + 0xc) = fVar1;
      return;
    }
    fVar1 = (float)((double)*(float *)(iVar4 + 0x14) - dVar9);
    *(char *)(iVar4 + 4) = *(char *)(iVar4 + 4) + '\x01';
    if (fVar1 < 0.0) {
      fVar1 = 0.0;
    }
    *(float *)(*(int *)(iVar3 + 4) + 0x14) = fVar1;
    return;
  }
  if (*(int *)(iVar3 + 0x18) != 0) {
    func_0x82e8ba90();
  }
  bVar7 = false;
  if (param_2 != 0) {
    iVar4 = *(int *)(iVar3 + 4);
    *(float *)(iVar4 + 0xc) = (float)((double)*(float *)(iVar4 + 0xc) + dVar9);
    if (*(char *)(iVar4 + 4) < *(char *)(iVar4 + 3)) {
      bVar7 = true;
      *(char *)(iVar4 + 4) = *(char *)(iVar4 + 4) + '\x01';
    }
  }
  if (0 < *(int *)(iVar3 + 0x38)) {
    *(int *)(iVar3 + 0x38) = *(int *)(iVar3 + 0x38) + -1;
  }
  uVar8 = 0xffffffffffffffff;
  if (((!bVar7) && (*(int *)(iVar3 + 0x14) != -1)) &&
     (uVar8 = FUN_82d55f20(iVar3), (int)uVar8 != -1)) {
    *(undefined4 *)(iVar3 + 0x14) = 0xffffffff;
  }
  uVar6 = (uint)(param_3 != 0);
  if (((int)uVar8 != -1) && ((int)uVar8 != *(int *)(iVar3 + 0x10))) {
    uVar6 = (uint)(param_3 != 0);
    iVar4 = FUN_82d556d0(iVar3,uVar8);
    iVar5 = (int)uVar8;
    if (iVar4 != 0) goto LAB_82d56358;
  }
  iVar5 = (int)uVar8;
  if (uVar6 == 0) {
    return;
  }
LAB_82d56358:
  iVar4 = *(int *)(iVar3 + 0x10);
  *(undefined4 *)(iVar3 + 0x34) = 0;
  if (iVar5 == -1) {
    iVar5 = FUN_82d55f20(iVar3,0);
    if (iVar5 != -1) {
      *(int *)(iVar3 + 0x10) = iVar5;
    }
  }
  else {
    piVar2 = *(int **)(iVar3 + 0x18);
    *(int *)(iVar3 + 0x10) = iVar5;
    if (piVar2 != (int *)0x0) {
      piVar2[6] = piVar2[5];
      (**(code **)(*piVar2 + 0x1c))();
    }
  }
  if (*(int *)(iVar3 + 0x10) != -1) {
    FUN_82d55e18(&local_40,iVar3);
    if (-1 < local_40) {
      dVar9 = (double)FUN_82d55d30(iVar3,&local_40);
      *(undefined4 *)(*(int *)(iVar3 + 4) + 0x18) = *(undefined4 *)(*(int *)(iVar3 + 4) + 0x10);
      *(undefined4 *)(*(int *)(iVar3 + 4) + 0x14) = *(undefined4 *)(*(int *)(iVar3 + 4) + 0xc);
      *(int *)(*(int *)(iVar3 + 4) + 0x10) = (int)local_40._0_2_;
      *(float *)(*(int *)(iVar3 + 4) + 0xc) = (float)dVar9;
      if (*(int *)(iVar3 + 0x28) == 0) {
        *(undefined1 *)(*(int *)(iVar3 + 4) + 3) = 0;
        *(undefined1 *)(*(int *)(iVar3 + 4) + 4) = 0;
      }
      else {
        *(undefined1 *)(*(int *)(iVar3 + 4) + 3) = local_40._2_1_;
        *(undefined1 *)(*(int *)(iVar3 + 4) + 4) = 0;
      }
      *(int *)(iVar3 + 0x24) = local_40;
      *(undefined4 *)(iVar3 + 0x28) = local_3c;
      *(undefined4 *)(iVar3 + 0x2c) = local_38;
    }
    if (iVar4 != *(int *)(iVar3 + 0x10)) {
      *(undefined4 *)(iVar3 + 0x38) = 0x3c;
    }
  }
  return;
}

