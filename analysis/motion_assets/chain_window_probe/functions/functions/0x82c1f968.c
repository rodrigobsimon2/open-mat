// rea decompile_all
// name: FUN_82c1f968
// address: 0x82c1f968
// body: available
// range: 0x82c1f968-0x82c1fbd7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_82c1f968(undefined8 param_1,int param_2)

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
    if ((piVar4 != (int *)0x0) &&
       (((iVar1 = func_0x822c1278(piVar4,(ulonglong)(uint)piVar4[0x1bb9] + 0x330), iVar1 == 0 ||
         (*(short *)(iVar1 + 4) != 0x18)) && (iVar2 = func_0x82b95fe8(iVar1), iVar2 == 0)))) {
      if (iVar1 != 0) {
        if ((*(short *)(iVar1 + 2) == 6) || (*(short *)(iVar1 + 2) == 7)) {
          if (piVar4[0x1cc9] != 5) {
            return false;
          }
          if (((DAT_83574a08 != 0) && (iVar2 = (**(code **)(*piVar4 + 0xbc))(piVar4), -1 < iVar2))
             && ((iVar2 < 10 && (*(int *)((iVar2 + 0x5f) * 4 + DAT_83574a08) != 0)))) {
            iVar2 = (**(code **)(*piVar4 + 0xbc))(piVar4);
            if ((iVar2 < 0) || (9 < iVar2)) {
              iVar2 = 0;
            }
            else {
              iVar2 = *(int *)((iVar2 + 0x5f) * 4 + DAT_83574a08);
            }
            if (*(int *)(iVar2 + 0x7324) != 5) {
              return false;
            }
            iVar2 = func_0x822c2840();
            if ((iVar2 != 0) && (*(short *)(iVar2 + 4) == 0x21)) {
              return false;
            }
          }
          if ((piVar4[0x14bf] == 2) && (piVar4[0x14be] != -1)) {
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
            if (iVar3 != 0) {
              return false;
            }
            if ((iVar2 != 0) && ((*(short *)(iVar2 + 2) == 6 || (*(short *)(iVar2 + 2) == 7)))) {
              if (*(short *)(iVar2 + 6) == 0x1f5) {
                if (param_2 == 1) {
                  return false;
                }
              }
              else if ((*(short *)(iVar2 + 6) == 0x1f6) && (param_2 == 0)) {
                return false;
              }
            }
          }
        }
        if ((*(short *)(iVar1 + 2) == 0xe) && (iVar1 = func_0x82e31530(piVar4), iVar1 != 0)) {
          return false;
        }
      }
      return piVar4[0x3bc] == 0;
    }
  }
  return false;
}

