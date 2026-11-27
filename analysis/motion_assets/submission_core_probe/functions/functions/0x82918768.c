// rea decompile_all
// name: entry
// address: 0x82918768
// body: available
// range: 0x82918768-0x82918a27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5bddfc65c9c829554d0f454a7476fdf6990794f1cf807269ce391dd526303e42
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82918a10 to 0x82efc950 FUN_82efc950 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82918a24 to 0x82efc950 FUN_82efc950 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_core_probe/seeds.tsv (sha256 7ab18741b8e8c57afdd364d5e2dd4530d63483067789b8238eb6dc15af09ef3d: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,ulonglong param_2,ulonglong param_3,undefined8 param_4,
          undefined8 param_5)

{
  longlong lVar1;
  longlong lVar2;
  int iVar4;
  ulonglong uVar3;
  uint uVar5;
  uint uVar6;
  undefined8 uVar7;
  int iVar8;
  int iVar9;
  
  lVar1 = FUN_82efc900();
  lVar1 = lVar1 + 0xb0;
  lVar2 = func_0x82a77658(lVar1);
  iVar4 = 0;
  iVar8 = (int)param_4;
  iVar9 = (int)param_2;
  if ((iVar8 == 0) || (iVar8 == 1)) {
    if (iVar9 == 1000) {
      uVar7 = 0xffffffff820faef4;
    }
    else {
      uVar7 = 0xffffffff820faee0;
    }
  }
  else if ((iVar8 == 2) || (iVar8 == 3)) {
    if (iVar9 == 1000) {
      uVar7 = 0xffffffff820faf1c;
    }
    else {
      uVar7 = 0xffffffff820faf08;
    }
  }
  else if ((iVar8 == 4) || (iVar8 == 5)) {
    if (iVar9 == 1000) {
      uVar7 = 0xffffffff820faf44;
    }
    else {
      uVar7 = 0xffffffff820faf30;
    }
  }
  else if ((iVar8 == 6) || (iVar8 == 7)) {
    if (iVar9 == 1000) {
      uVar7 = 0xffffffff820faf6c;
    }
    else {
      uVar7 = 0xffffffff820faf58;
    }
  }
  else if ((iVar8 == 8) || (iVar8 == 9)) {
    if (iVar9 == 1000) {
      uVar7 = 0xffffffff820faf94;
    }
    else {
      uVar7 = 0xffffffff820faf80;
    }
  }
  else if ((iVar8 == 10) || (iVar8 == 0xb)) {
    if (iVar9 == 1000) {
      uVar7 = 0xffffffff820fafb4;
    }
    else {
      uVar7 = 0xffffffff820fafa8;
    }
  }
  else if ((iVar8 == 0xc) || (iVar8 == 0xd)) {
    if (iVar9 == 1000) {
      uVar7 = 0xffffffff820fafd8;
    }
    else {
      uVar7 = 0xffffffff820fafc0;
    }
  }
  else if ((iVar8 == 0xe) || (iVar8 == 0xf)) {
    if (iVar9 == 1000) {
      uVar7 = 0xffffffff820fb00c;
    }
    else {
      uVar7 = 0xffffffff820faff0;
    }
  }
  else {
    if ((iVar8 != 0x10) && (iVar8 != 0x11)) goto LAB_82918968;
    if (iVar9 == 1000) {
      uVar7 = 0xffffffff820fb034;
    }
    else {
      uVar7 = 0xffffffff820fb028;
    }
  }
  iVar4 = func_0x82956908(lVar2 + 0x36e4,uVar7);
LAB_82918968:
  if (iVar9 == 1000) {
    uVar3 = (ulonglong)*(uint *)(*(int *)(iRam8335d4a0 + 0x14) + 4);
  }
  else {
    uVar3 = (param_2 + (param_2 & 0x1fffffff) * 8 & 0xfffffff) * 0x10 +
            (ulonglong)*(uint *)(*(int *)(iRam8335d4a0 + 0x14) + 8);
  }
  uVar5 = func_0x822f3860(uVar3,param_4);
  if ((int)param_3 == 1000) {
    uVar3 = (ulonglong)*(uint *)(*(int *)(iRam8335d4a0 + 0x14) + 4);
  }
  else {
    uVar3 = (ulonglong)*(uint *)(*(int *)(iRam8335d4a0 + 0x14) + 8) +
            (param_3 + (param_3 & 0x1fffffff) * 8 & 0xfffffff) * 0x10;
  }
  uVar6 = func_0x822f3860(uVar3,param_4);
  if (uVar6 < uVar5) {
    func_0x828fedd0(0,0x3ff0000000000000,lVar1,0xffffffff820fae5c,*(undefined4 *)(iVar4 + 0x20),
                    *(undefined4 *)(iVar4 + 0x24),param_5,0xffffffff82100000,0);
    FUN_82efc950();
    return;
  }
  func_0x828fedd0(0,0x3ff0000000000000,lVar1,0xffffffff820fae50,*(undefined4 *)(iVar4 + 0x20),
                  *(undefined4 *)(iVar4 + 0x24),param_5,0xffffffff82100000,0);
  FUN_82efc950();
  return;
}

