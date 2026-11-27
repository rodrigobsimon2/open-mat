// rea decompile_all
// name: FUN_82b99e90
// address: 0x82b99e90
// body: available
// range: 0x82b99e90-0x82b99fe7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aab63a7b9ba5a95f68241363faa767dd0eba164c6bb0653ddb9521f5fd2e35f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_query_probe/seeds.tsv (sha256 c63c61d36c683e6376aec40bcf3f5c550e155b5b31f3ad7d8d9c3ebad6bc1c3d: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b99e90(undefined8 param_1,int param_2,undefined8 param_3,undefined8 param_4)

{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  undefined4 uVar6;
  double dVar7;
  
  iVar3 = (int)param_4;
  uVar6 = (undefined4)((ulonglong)param_4 >> 0x20);
  piVar5 = (int *)param_3;
  uVar4 = (undefined4)((ulonglong)param_3 >> 0x20);
  iVar2 = FUN_82efc90c();
  if (iVar3 == 0) {
    return;
  }
  if (*(int *)(iVar3 + 0x14) == 0) {
    return;
  }
  if (piVar5 == (int *)0x0) {
    return;
  }
  if (*(int *)(*(int *)(iVar3 + 0x14) + 8) == 1) {
    if (param_2 == 0x10) {
LAB_82b99f60:
      if (*(float *)(iVar2 + 0x664c) < 0.0) {
        return;
      }
      dVar7 = (double)(**(code **)(*piVar5 + 0x30))(CONCAT44(uVar4,piVar5),0x10);
      *(float *)(iVar2 + 0x664c) = (float)dVar7;
      *(int *)(iVar2 + 0x6650) = piVar5[0x131];
      return;
    }
    if (param_2 != 0xf4) {
      if (param_2 != 0x70) {
        return;
      }
      if (*(float *)(iVar2 + 0x665c) < 0.0) {
        return;
      }
      dVar7 = (double)(**(code **)(*piVar5 + 0x30))(CONCAT44(uVar4,piVar5));
      *(float *)(iVar2 + 0x665c) = (float)dVar7;
      *(int *)(iVar2 + 0x6660) = piVar5[0x131];
      return;
    }
  }
  else {
    iVar3 = FUN_82b99578(iVar2,CONCAT44(uVar6,iVar3));
    if (iVar3 == 0) {
      return;
    }
    sVar1 = *(short *)(iVar3 + 8);
    if (((sVar1 != 0x201) && (sVar1 != 0x209)) && (sVar1 != 0x202)) {
      return;
    }
    if (param_2 == 0x10) goto LAB_82b99f60;
    if (param_2 != 0xf4) {
      return;
    }
  }
  if (0.0 <= *(float *)(iVar2 + 0x6654)) {
    dVar7 = (double)(**(code **)(*piVar5 + 0x30))(CONCAT44(uVar4,piVar5),0xf4);
    *(float *)(iVar2 + 0x6654) = (float)dVar7;
    *(int *)(iVar2 + 0x6658) = piVar5[0x131];
  }
  return;
}

