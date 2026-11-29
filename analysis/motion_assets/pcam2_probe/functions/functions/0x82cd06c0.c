// rea decompile_all
// name: entry
// address: 0x82cd06c0
// body: available
// range: 0x82cd06c0-0x82cd0a03 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 737627bb57122d4426fb292faee46e117c34f7c5bf77480ce60d5c042943aa06
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cd08e8 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cd0914 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cd0940 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cd096c to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cd09ac to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cd09bc to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cd09f0 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cd0a00 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam2/seeds.tsv (sha256 45db74bb7b93003870adca6a570e7227843cabae00259b6685655c588e08da08: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,int param_2,int param_3)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  
  iVar3 = FUN_82efc8f0();
  piVar4 = (int *)func_0x82ecfa28();
  piVar1 = *(int **)(DAT_83574a08 + 0x17c);
  if (((((piVar1 == (int *)0x0) || (piVar1[0xbbe] == 0)) ||
       (iVar5 = (**(code **)(*piVar1 + 0xb8))(piVar1), iVar5 != 0)) ||
      ((iVar5 = (**(code **)(*piVar1 + 0xbc))(piVar1), iVar5 < 0 || (9 < iVar5)))) ||
     ((piVar2 = *(int **)((iVar5 + 0x5f) * 4 + DAT_83574a08), piVar2 == (int *)0x0 ||
      ((piVar2[0xbbe] == 0 || (iVar5 = (**(code **)(*piVar2 + 0xb8))(piVar2), iVar5 != 0))))))
  goto LAB_82cd09f8;
  iVar5 = func_0x82ecfa48();
  if (iVar5 == 0) {
    if (*(int *)(iVar3 + 0x358) == 0) {
      iVar5 = func_0x82b33120((int)piVar1 + 0x563e);
      iVar7 = func_0x82b33120((int)piVar2 + 0x563e);
      uVar6 = *(uint *)(iVar3 + 0x934);
      if (iVar5 == 0) {
        if (iVar7 == 0) {
          *(uint *)(iVar3 + 0x934) = uVar6 & 0xfff003ff;
        }
        else {
          *(uint *)(iVar3 + 0x934) = uVar6 & 0xfff003ff | 0x800;
        }
      }
      else if (iVar7 == 0) {
        *(uint *)(iVar3 + 0x934) = uVar6 & 0xfff003ff | 0x400;
      }
      else {
        *(uint *)(iVar3 + 0x934) = uVar6 & 0xfff003ff | 0xc00;
      }
      goto LAB_82cd0840;
    }
  }
  else {
    uVar6 = (**(code **)(*piVar4 + 0x88))(piVar4);
    *(uint *)(iVar3 + 0x934) = (uVar6 & 0x3ff) << 10 | *(uint *)(iVar3 + 0x934) & 0xfff003ff;
LAB_82cd0840:
    *(undefined4 *)(iVar3 + 0x358) = 1;
  }
  iVar5 = DAT_8333b348;
  if (param_2 == 3) {
LAB_82cd0898:
    if (iVar5 != 0) {
      *(uint *)(iVar3 + 0x934) = *(uint *)(iVar3 + 0x934) & 0xfff003ff;
    }
  }
  else if (param_2 == 2) {
    iVar5 = DAT_8333b34c;
    if (param_3 == 1) goto LAB_82cd0898;
  }
  else if ((param_2 == 1) && (iVar5 = DAT_8333b350, param_3 == 0)) goto LAB_82cd0898;
  iVar5 = func_0x82ecfa48();
  uVar6 = (*(int *)(iVar3 + 0x934) << 0xc) >> 0x16;
  if (iVar5 == 0) {
    if (uVar6 < 4) {
      if (uVar6 == 0) {
LAB_82cd08e0:
        FUN_82efc940(1);
        return;
      }
      if (uVar6 == 1) {
        iVar5 = func_0x82b33120((int)piVar1 + 0x563e);
        if (iVar5 != 0) {
          *(undefined4 *)(iVar3 + 0x944) = 1;
          FUN_82efc940(0);
          return;
        }
LAB_82cd09a0:
        *(undefined4 *)(iVar3 + 0x944) = 0;
        FUN_82efc940(1);
        return;
      }
      if (uVar6 != 2) {
        iVar5 = func_0x82b33120((int)piVar1 + 0x563e);
        if (iVar5 == 0) goto LAB_82cd09a0;
        *(undefined4 *)(iVar3 + 0x944) = 1;
      }
      iVar5 = func_0x82b33120((int)piVar2 + 0x563e);
      if (iVar5 == 0) {
        *(undefined4 *)(iVar3 + 0x948) = 0;
        FUN_82efc940(1);
        return;
      }
      *(undefined4 *)(iVar3 + 0x948) = 1;
    }
  }
  else if (uVar6 < 4) {
    if (uVar6 == 1) {
      iVar3 = (**(code **)(*piVar4 + 0x8c))(piVar4,0);
      if (iVar3 == 0) {
        FUN_82efc940(1);
        return;
      }
    }
    else {
      if (uVar6 != 2) {
        if (uVar6 == 0) goto LAB_82cd08e0;
        iVar3 = (**(code **)(*piVar4 + 0x8c))(piVar4,0);
        if (iVar3 == 0) {
          FUN_82efc940(1);
          return;
        }
      }
      iVar3 = (**(code **)(*piVar4 + 0x8c))(piVar4,1);
      if (iVar3 == 0) {
        FUN_82efc940(1);
        return;
      }
    }
  }
LAB_82cd09f8:
  FUN_82efc940(0);
  return;
}

