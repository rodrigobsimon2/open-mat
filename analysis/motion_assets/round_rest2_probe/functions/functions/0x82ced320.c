// rea decompile_all
// name: FUN_82ced320
// address: 0x82ced320
// body: available
// range: 0x82ced320-0x82ced5df inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ced49c to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ced4bc to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ced4dc to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ced52c to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ced54c to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ced56c to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ced59c to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ced5dc to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ced320(undefined8 param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  
  piVar1 = (int *)FUN_82efc8fc();
  iVar2 = FUN_82b7b888(*piVar1);
  if (iVar2 == 0) {
    *(undefined4 *)(*piVar1 + 15000) = 0xffffffff;
    iVar3 = func_0x82eda430(0xffffffff83574900);
    iVar2 = DAT_8344ac48;
    if (((iVar3 != 0) && (piVar1[0x15] != 0)) && (piVar5 = piVar1 + 10, piVar1[0xb] != piVar1[10]))
    {
      if (DAT_8344ac48 != 0) {
        iVar3 = 0;
        do {
          iVar4 = func_0x82b3edf8(iVar2,*piVar5);
          iVar4 = *(int *)(iVar4 + 8);
          if (iVar4 == -1) break;
          if ((iVar4 < 0) || (9 < iVar4)) {
            iVar4 = 0;
          }
          else {
            iVar4 = *(int *)((iVar4 + 0x5f) * 4 + *piVar1);
          }
          if (*(int *)(iVar4 + 0x670) != DAT_8333a048) break;
          iVar3 = iVar3 + 1;
          piVar5 = piVar5 + 1;
        } while (iVar3 < 3);
      }
    }
    piVar1[0x15] = 0;
    if (*(int *)(*piVar1 + 0x3e28) != 0) {
      *(undefined4 *)(*(int *)(*piVar1 + 0x3e28) + 4) = 0;
    }
    func_0x82ce99a8(*piVar1);
    func_0x82d828b0(*piVar1,0);
    if (param_2 == 0x71) {
      iVar3 = func_0x82ed07a8();
      iVar2 = *piVar1;
      *(undefined4 *)(iVar2 + 0x3d14) = 0;
      if (iVar3 != 0) {
        *(undefined4 *)(iVar2 + 0x3d10) = 0x72;
        FUN_82efc94c(0);
        return;
      }
      *(undefined4 *)(iVar2 + 0x3d10) = 0x74;
      iVar2 = func_0x82ecf7c0();
      if (iVar2 == 0) {
        func_0x82eee248(1);
        func_0x82eee258(0);
        func_0x82eee2f8(0);
        func_0x82eee318(0);
      }
    }
    else {
      if (param_2 == 0xd5) {
        iVar3 = func_0x82ed07a8();
        iVar2 = *piVar1;
        if (iVar3 == 0) {
          *(undefined4 *)(iVar2 + 0x3d10) = 0xdb;
          *(undefined4 *)(iVar2 + 0x3d14) = 0;
          FUN_82efc94c(0);
          return;
        }
        if ((*(uint *)(iVar2 + 0x3d70) & 0x1000) != 0) {
          *(uint *)(iVar2 + 0x3d70) = *(uint *)(iVar2 + 0x3d70) & 0xffffefff;
          iVar2 = *piVar1;
          *(undefined4 *)(iVar2 + 0x3d14) = 0;
          *(undefined4 *)(iVar2 + 0x3d10) = 0xd8;
          FUN_82efc94c(0);
          return;
        }
        *(undefined4 *)(iVar2 + 0x3d10) = 0xd6;
        *(undefined4 *)(iVar2 + 0x3d14) = 0;
        FUN_82efc94c(0);
        return;
      }
      if (param_2 == 0x139) {
        iVar3 = func_0x82ed07a8();
        iVar2 = *piVar1;
        if (iVar3 == 0) {
          *(undefined4 *)(iVar2 + 0x3d10) = 0x13f;
          *(undefined4 *)(iVar2 + 0x3d14) = 0;
          FUN_82efc94c(0);
          return;
        }
        if ((*(uint *)(iVar2 + 0x3d70) & 0x1000) != 0) {
          *(uint *)(iVar2 + 0x3d70) = *(uint *)(iVar2 + 0x3d70) & 0xffffefff;
          iVar2 = *piVar1;
          *(undefined4 *)(iVar2 + 0x3d10) = 0x13c;
          *(undefined4 *)(iVar2 + 0x3d14) = 0;
          FUN_82efc94c(0);
          return;
        }
        *(undefined4 *)(iVar2 + 0x3d10) = 0x13a;
        *(undefined4 *)(iVar2 + 0x3d14) = 0;
        FUN_82efc94c(0);
        return;
      }
    }
  }
  FUN_82efc94c(0);
  return;
}

