// rea decompile_all
// name: FUN_82b82e08
// address: 0x82b82e08
// body: available
// range: 0x82b82e08-0x82b831ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82b82e60 to 0x82efc928 FUN_82efc928 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82b82e7c to 0x82efc928 FUN_82efc928 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82b82ea8 to 0x82efc928 FUN_82efc928 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82b82e08(void)

{
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined8 uVar1;
  undefined4 uVar5;
  int *piVar6;
  longlong lVar7;
  int *piVar8;
  
  iVar2 = FUN_82efc8d8();
  iVar3 = *(int *)(iVar2 + 0x3d10);
  if (iVar3 < 0x1f8) {
    if (iVar3 < 500) {
      if (iVar3 < 0xcc) {
        if ((iVar3 < 200) && (iVar3 != -1)) {
          if (iVar3 < 100) {
            halt_baddata();
          }
          if (0x67 < iVar3) {
            FUN_82efc928();
            return;
          }
        }
      }
      else {
        if (iVar3 < 300) {
          halt_baddata();
        }
        if (0x12f < iVar3) {
          FUN_82efc928();
          return;
        }
      }
    }
  }
  else if (iVar3 < 0x2714) {
    if (iVar3 < 10000) {
      if (iVar3 < 1000) {
        halt_baddata();
      }
      if (0x3ee < iVar3) {
        FUN_82efc928();
        return;
      }
    }
  }
  else if ((iVar3 < 0x2774) || (0x2777 < iVar3)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  piVar6 = (int *)(iVar2 + 0x17c);
  lVar7 = 10;
  piVar8 = piVar6;
  do {
    if (*piVar8 != 0) {
      func_0x82c5ccc0();
    }
    lVar7 = lVar7 + -1;
    piVar8 = piVar8 + 1;
  } while (lVar7 != 0);
  lVar7 = 10;
  piVar8 = piVar6;
  do {
    if (((int *)*piVar8 != (int *)0x0) &&
       (iVar3 = (**(code **)(*(int *)*piVar8 + 0x128))(), iVar3 != 0)) {
      piVar4 = (int *)(**(code **)(*(int *)*piVar8 + 0x128))();
      (**(code **)(*piVar4 + 0x20))();
      uVar1 = (**(code **)(*(int *)*piVar8 + 0x128))();
      func_0x82d629d0(uVar1,0,0);
    }
    lVar7 = lVar7 + -1;
    piVar8 = piVar8 + 1;
  } while (lVar7 != 0);
  lVar7 = 10;
  piVar8 = piVar6;
  do {
    if (*piVar8 != 0) {
      func_0x82d673a8();
    }
    lVar7 = lVar7 + -1;
    piVar8 = piVar8 + 1;
  } while (lVar7 != 0);
  lVar7 = 2;
  piVar8 = piVar6;
  do {
    if (*piVar8 != 0) {
      func_0x82b63f48();
    }
    lVar7 = lVar7 + -1;
    piVar8 = piVar8 + 1;
  } while (lVar7 != 0);
  lVar7 = 2;
  piVar8 = piVar6;
  do {
    if ((*piVar8 != 0) && (iVar3 = func_0x82d76990(), iVar3 != 0)) {
      *(undefined4 *)(*piVar8 + 0x6f40) = 1;
    }
    lVar7 = lVar7 + -1;
    piVar8 = piVar8 + 1;
  } while (lVar7 != 0);
  lVar7 = 2;
  piVar8 = piVar6;
  do {
    if (*piVar8 != 0) {
      func_0x82c9ecf8();
      func_0x82c9f6c8(*piVar8);
      func_0x82c9a748(*piVar8);
    }
    lVar7 = lVar7 + -1;
    piVar8 = piVar8 + 1;
  } while (lVar7 != 0);
  lVar7 = 2;
  piVar8 = piVar6;
  do {
    if (*piVar8 != 0) {
      func_0x82d77ef8();
    }
    lVar7 = lVar7 + -1;
    piVar8 = piVar8 + 1;
  } while (lVar7 != 0);
  lVar7 = 10;
  piVar8 = piVar6;
  do {
    if (*piVar8 != 0) {
      func_0x82ba9cd8();
    }
    lVar7 = lVar7 + -1;
    piVar8 = piVar8 + 1;
  } while (lVar7 != 0);
  if (DAT_833deea8 == 0) {
    lVar7 = 10;
    piVar8 = piVar6;
    do {
      if (*piVar8 != 0) {
        func_0x82b9bb50();
      }
      lVar7 = lVar7 + -1;
      piVar8 = piVar8 + 1;
    } while (lVar7 != 0);
  }
  else {
    func_0x827a4d98();
    lVar7 = 10;
    piVar8 = piVar6;
    do {
      if (*piVar8 != 0) {
        func_0x82b9bb50();
      }
      lVar7 = lVar7 + -1;
      piVar8 = piVar8 + 1;
    } while (lVar7 != 0);
    func_0x827a4e18(DAT_833deea8);
  }
  lVar7 = 10;
  piVar8 = piVar6;
  do {
    if ((int *)*piVar8 != (int *)0x0) {
      (**(code **)(*(int *)*piVar8 + 0x144))();
    }
    lVar7 = lVar7 + -1;
    piVar8 = piVar8 + 1;
  } while (lVar7 != 0);
  lVar7 = 10;
  do {
    if ((*piVar6 != 0) && (*(int *)(*piVar6 + 0x6f3c) != 0)) {
      iVar3 = (**(code **)(*(int *)*piVar6 + 0xbc))();
      if ((iVar3 < 0) || (9 < iVar3)) {
        uVar5 = 0;
      }
      else {
        uVar5 = *(undefined4 *)((iVar3 + 0x5f) * 4 + iVar2);
      }
      func_0x82d73438(*(undefined4 *)(*piVar6 + 0x6f3c),uVar5);
    }
    lVar7 = lVar7 + -1;
    piVar6 = piVar6 + 1;
  } while (lVar7 != 0);
  piVar8 = (int *)(iVar2 + 0x1a4);
  lVar7 = 10;
  do {
    if ((int *)*piVar8 != (int *)0x0) {
      (**(code **)(*(int *)*piVar8 + 0x144))();
      func_0x82b5cd98(*piVar8,1);
      (**(code **)(*(int *)*piVar8 + 0x10))();
    }
    lVar7 = lVar7 + -1;
    piVar8 = piVar8 + 1;
  } while (lVar7 != 0);
  piVar8 = *(int **)(iVar2 + 0x1cc);
  if (piVar8 == (int *)0x0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  (**(code **)(*piVar8 + 0x144))();
  func_0x82b5cd98(*(int *)(iVar2 + 0x1cc),1);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

