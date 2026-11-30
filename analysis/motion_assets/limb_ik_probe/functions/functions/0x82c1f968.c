// rea decompile_all
// name: entry
// address: 0x82c1f968
// body: available
// range: 0x82c1f968-0x82c1fbd7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0530d65d02b0d1ffc0597cffc97e7f1064e07c598c3304b2d4040188dd9c509e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c1fb9c to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c1fbd4 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/limb_ik_probe/seeds.tsv (sha256 46890a32751cea1e9eb32d2e9be911c7f14806accd341b62bb550085465a20d2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int aiStack_80 [32];
  
  iVar1 = FUN_82efc904();
  if ((param_2 == 0) || (param_2 == 1)) {
    if (*(int *)(iVar1 + 0x20) == 0) {
      piVar4 = (int *)0x0;
    }
    else {
      piVar4 = *(int **)(*(int *)(iVar1 + 0x20) + 0x130);
    }
    if (piVar4 != (int *)0x0) {
      iVar1 = func_0x822c1278(piVar4,(ulonglong)(uint)piVar4[0x1bb9] + 0x330);
      if (((iVar1 == 0) || (*(short *)(iVar1 + 4) != 0x18)) &&
         (iVar2 = func_0x82b95fe8(iVar1), iVar2 == 0)) {
        if (iVar1 != 0) {
          if ((*(short *)(iVar1 + 2) == 6) || (*(short *)(iVar1 + 2) == 7)) {
            if (piVar4[0x1cc9] != 5) goto LAB_82c1fb94;
            if (iRam83574a08 != 0) {
              iVar2 = (**(code **)(*piVar4 + 0xbc))(piVar4);
              if ((-1 < iVar2) && (iVar2 < 10)) {
                if (*(int *)((iVar2 + 0x5f) * 4 + iRam83574a08) != 0) {
                  iVar2 = (**(code **)(*piVar4 + 0xbc))(piVar4);
                  if ((iVar2 < 0) || (9 < iVar2)) {
                    iVar2 = 0;
                  }
                  else {
                    iVar2 = *(int *)((iVar2 + 0x5f) * 4 + iRam83574a08);
                  }
                  if ((*(int *)(iVar2 + 0x7324) != 5) ||
                     ((iVar2 = func_0x822c2840(), iVar2 != 0 && (*(short *)(iVar2 + 4) == 0x21))))
                  goto LAB_82c1fb94;
                }
              }
            }
            if (piVar4[0x14bf] == 2) {
              if (piVar4[0x14be] != -1) {
                aiStack_80[2] = 0;
                aiStack_80[5] = 0;
                aiStack_80[3] = 0xffffffff;
                aiStack_80[1] = 2;
                aiStack_80[6] = 0;
                aiStack_80[4] = 0;
                aiStack_80[8] = 8;
                aiStack_80[7] = 0;
                aiStack_80[9] = 1;
                aiStack_80[10] = 0;
                aiStack_80[0xb] = 0xffffffff;
                aiStack_80[0xc] = 0;
                aiStack_80[0xd] = 0;
                aiStack_80[0xe] = 0;
                aiStack_80[0xf] = 0xffffffff;
                aiStack_80[0x10] = 0xffffffff;
                aiStack_80[0x11] = 0xffffffff;
                aiStack_80[0x12] = 0;
                aiStack_80[0x13] = 0;
                aiStack_80[0] = piVar4[0x14be];
                iVar2 = func_0x822c1278(piVar4,aiStack_80);
                iVar3 = func_0x82b95cf8();
                if (iVar3 != 0) goto LAB_82c1fb94;
                if ((iVar2 != 0) && ((*(short *)(iVar2 + 2) == 6 || (*(short *)(iVar2 + 2) == 7))))
                {
                  if (*(short *)(iVar2 + 6) == 0x1f5) {
                    if (param_2 == 1) goto LAB_82c1fb94;
                  }
                  else if ((*(short *)(iVar2 + 6) == 0x1f6) && (param_2 == 0)) goto LAB_82c1fb94;
                }
              }
            }
          }
          if ((*(short *)(iVar1 + 2) == 0xe) && (iVar1 = FUN_82e31530(piVar4), iVar1 != 0))
          goto LAB_82c1fb94;
        }
        FUN_82efc954(piVar4[0x3bc] == 0);
        return;
      }
    }
  }
LAB_82c1fb94:
  FUN_82efc954(0);
  return;
}

