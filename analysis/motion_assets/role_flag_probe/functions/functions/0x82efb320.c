// rea decompile_all
// name: FUN_82efb320
// address: 0x82efb320
// body: available
// range: 0x82efb320-0x82efb567 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62fceea403996ab7176db317392efe8192c49c846b799aa09a5f9680c7d21747
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82efb3f8 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82efb410 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82efb43c to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82efb468 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82efb488 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82efb4a0 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82efb4c0 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82efb4e0 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82efb500 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82efb518 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82efb538 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82efb558 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82efb564 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decom
// limitations_truncated: true; decompile-index.json keeps the complete list
// pseudocode: provider-specific; not original source


void FUN_82efb320(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int *piVar8;
  ulonglong uVar9;
  
  piVar8 = (int *)param_3;
  uVar7 = (undefined4)((ulonglong)param_3 >> 0x20);
  iVar3 = (int)param_2;
  uVar6 = (undefined4)((ulonglong)param_2 >> 0x20);
  iVar2 = FUN_82efc908();
  if ((((*(int *)(iVar2 + 4) == 0) || (iVar3 == 0)) || (piVar8 == (int *)0x0)) ||
     (iVar3 = FUN_82efb280(CONCAT44(uVar6,iVar3)), iVar3 == -1)) {
    FUN_82efc958(0xffffffffffffffff);
    return;
  }
  iVar4 = (**(code **)(*piVar8 + 0x180))(CONCAT44(uVar7,piVar8));
  iVar5 = func_0x822c2840(CONCAT44(uVar7,piVar8));
  uVar9 = 0xffffffffffffffff;
  iVar2 = iVar3 * 0x30 + *(int *)(iVar2 + 4);
  if (iVar5 != 0) {
    sVar1 = *(short *)(iVar5 + 4);
    if ((sVar1 == 0x1a) || (sVar1 == 0x1d)) {
      sVar1 = *(short *)(iVar5 + 6);
      if (sVar1 == 0x15) {
        FUN_82efc958(*(undefined4 *)(iVar2 + 8));
        return;
      }
      if (sVar1 == 0x19) {
        FUN_82efc958(*(undefined4 *)(iVar2 + 0x14));
        return;
      }
      if (sVar1 == 0x1b) {
        if (iVar4 == 0) {
LAB_82efb52c:
          FUN_82efc958(*(undefined4 *)(iVar2 + 0xc));
          return;
        }
      }
      else {
        if (sVar1 != 0x17) goto LAB_82efb550;
        if (iVar4 != 0) goto LAB_82efb52c;
      }
      uVar9 = (ulonglong)*(uint *)(iVar2 + 0x10);
    }
    else {
      if ((sVar1 == 8) || (sVar1 == 0x1c)) {
        sVar1 = *(short *)(iVar5 + 6);
        if (sVar1 == 0x15) {
          FUN_82efc958(*(undefined4 *)(iVar2 + 0x18));
          return;
        }
        if (sVar1 == 0x19) {
          FUN_82efc958(*(undefined4 *)(iVar2 + 0x24));
          return;
        }
        if (sVar1 == 0x1b) {
          if (iVar4 == 0) {
LAB_82efb4d4:
            FUN_82efc958(*(undefined4 *)(iVar2 + 0x1c));
            return;
          }
        }
        else {
          if (sVar1 != 0x17) goto LAB_82efb550;
          if (iVar4 != 0) goto LAB_82efb4d4;
        }
        FUN_82efc958(*(undefined4 *)(iVar2 + 0x20));
        return;
      }
      if ((*(short *)(iVar5 + 2) == 3) || (sVar1 == 0xcc)) {
        if (sVar1 == 200) {
          FUN_82efc958(*(undefined4 *)(iVar2 + 0x28));
          return;
        }
        if (sVar1 == 0xc9) {
          FUN_82efc958(*(undefined4 *)(iVar2 + 0x34));
          return;
        }
        if (sVar1 == 0xca) {
          if (iVar4 != 0) {
LAB_82efb45c:
            FUN_82efc958(*(undefined4 *)(iVar2 + 0x30));
            return;
          }
        }
        else {
          if (sVar1 != 0xcb) goto LAB_82efb550;
          if (iVar4 == 0) goto LAB_82efb45c;
        }
        FUN_82efc958(*(undefined4 *)(iVar2 + 0x2c));
        return;
      }
    }
  }
LAB_82efb550:
  FUN_82efc958(uVar9);
  return;
}

