// rea decompile_all
// name: FUN_82e97840
// address: 0x82e97840
// body: available
// range: 0x82e97840-0x82e97ceb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e97cb4 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e97ce8 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e97840(undefined8 param_1,int *param_2)

{
  short sVar1;
  int *piVar2;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  char cVar8;
  undefined8 uVar3;
  longlong lVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  int local_160;
  int local_15c;
  undefined4 local_158;
  longlong local_150;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  longlong local_f0;
  longlong local_e8;
  undefined1 auStack_e0 [224];
  
  FUN_82efc8e8();
  iVar4 = FUN_82efd1b4();
  *param_2 = -1;
  param_2[1] = 0;
  *(undefined1 *)(param_2 + 2) = 0;
  *(undefined1 *)((int)param_2 + 9) = 0;
  *(undefined1 *)((int)param_2 + 0xb) = 0;
  *(undefined1 *)((int)param_2 + 10) = 0;
  *(undefined1 *)(param_2 + 3) = 0xff;
  *(undefined1 *)((int)param_2 + 0xd) = 0xff;
  *(undefined1 *)((int)param_2 + 0xe) = 0;
  *(undefined1 *)((int)param_2 + 0xf) = 0;
  iVar5 = func_0x82b44780(DAT_83574a08);
  if ((((iVar5 == 0) && (iVar5 = func_0x82b446c0(DAT_83574a08), iVar5 == 0)) &&
      (*(int *)(iVar4 + 0x39ec) == 0)) && (*(int *)(iVar4 + 0x3278) == 0)) {
    iVar5 = func_0x82c5f7c8(iVar4);
    dVar14 = 0.0;
    if (iVar5 != 0) {
      local_130 = 0;
      local_124 = 0;
      local_140 = 0;
      local_13c = 0;
      local_138 = 0;
      local_134 = 0xffffffff;
      local_12c = 0;
      local_128 = 0;
      local_120 = 8;
      local_11c = 1;
      local_118 = 0;
      local_114 = 0xffffffff;
      local_110 = 0;
      local_10c = 0;
      local_108 = 0;
      local_104 = 0xffffffff;
      local_100 = 0xffffffff;
      local_fc = 0xffffffff;
      local_f8 = 0;
      local_f4 = 0;
      iVar5 = func_0x82c63770(iVar4,0,&local_140);
      if (iVar5 != 0) goto LAB_82e97ca4;
    }
    if ((((iVar4 != -0x563e) &&
         ((*(short *)(iVar4 + 0x5640) == 6 || (*(short *)(iVar4 + 0x5640) == 7)))) ||
        (((iVar4 != -0x563e &&
          ((*(short *)(iVar4 + 0x5640) == 8 || (*(short *)(iVar4 + 0x5640) == 9)))) ||
         (*(int *)(iVar4 + 0x6c38) == 0)))) && (iVar5 = *(int *)(iVar4 + 0x6650), iVar5 != -1)) {
      if (iVar5 == 0x10) {
        piVar2 = *(int **)(iVar4 + 0x6ee4);
      }
      else {
        piVar2 = *(int **)((iVar5 + 0x1bbb) * 4 + iVar4);
      }
      if (piVar2 != (int *)0x0) {
        dVar10 = (double)(**(code **)(*piVar2 + 0x30))(piVar2,0xdd);
        if (dVar10 < dVar14) {
          iVar5 = func_0x82c1e0b8(dVar14,piVar2,0xec);
          while (iVar5 != 0) {
            if (*(int *)(iVar5 + 4) == 1) {
              local_150 = (longlong)(int)(uint)*(ushort *)(iVar5 + 2);
              dVar10 = (double)local_150;
              break;
            }
            iVar5 = func_0x82c1e0b8(dVar14,piVar2,0xec);
          }
        }
        dVar11 = (double)(**(code **)(*piVar2 + 0x30))(piVar2,0x10);
        if (dVar14 <= dVar11) {
          iVar5 = *(int *)(iVar4 + 0x5258);
          dVar13 = (double)(float)piVar2[0xc];
          lVar9 = 0;
          if (0 < iVar5) {
            do {
              piVar6 = (int *)func_0x82c1cef8(iVar4 + 0x524c,lVar9);
              if ((piVar6 == (int *)0x0) || (*piVar6 == -2)) break;
              if (dVar10 <= (double)(float)piVar6[1]) {
                func_0x82dbf258(auStack_e0,*(undefined4 *)(iVar4 + 0x5528));
                if (0 < DAT_8333a2e0) {
                  iVar7 = func_0x822c1278(iVar4,piVar2 + 0xcc);
                  if (((iVar7 == 0) ||
                      ((((sVar1 = *(short *)(iVar7 + 2), sVar1 != 6 && (sVar1 != 7)) && (sVar1 != 8)
                        ) && (sVar1 != 9)))) &&
                     (((iVar7 = func_0x82b9c870(iVar4,piVar2 + 0xcc), iVar7 != 0 &&
                       ((*(uint *)(iVar7 + 0x48) & 0xf000) == 0x1000)) &&
                      ((iVar7 = func_0x82b9c870(iVar4,auStack_e0), iVar7 != 0 &&
                       ((*(uint *)(iVar7 + 0x48) & 0xf000) == 0)))))) goto LAB_82e97c98;
                }
                cVar8 = func_0x82904660(auStack_e0);
                iVar7 = DAT_83577c0c;
                if ((cVar8 != '\0') && (DAT_83577c0c != 0)) {
                  uVar3 = func_0x82e97750(iVar4,auStack_e0);
                  func_0x82efbe48(&local_160,iVar7,piVar2 + 0xcc,auStack_e0,iVar4,uVar3);
                  if (local_160 != 0) {
                    param_2[1] = local_160;
                    *param_2 = -1;
                    param_2[2] = local_15c;
                    param_2[3] = local_158;
                    if (local_158._0_1_ == 0x7f) break;
                    local_150 = (longlong)(int)local_158._0_1_;
                    if ((double)(float)((double)local_150 + dVar11) <= dVar13) {
                      dVar15 = (double)DAT_8333a518;
                      dVar12 = (double)func_0x82242810(piVar2,0x10);
                      if ((dVar14 < dVar12) && ((double)(float)(dVar11 - dVar12) != dVar14)) {
                        dVar15 = (double)(float)((double)(float)(dVar11 - dVar12) + dVar15);
                      }
                      local_e8 = (longlong)local_158._0_1_;
                      if (((local_158._1_1_ == 0x7f) ||
                          (local_f0 = (longlong)(int)local_158._1_1_,
                          (float)piVar6[1] <= (float)((double)local_f0 + dVar11))) &&
                         ((double)((float)((double)local_e8 + dVar11) - (float)piVar6[1]) <= dVar15)
                         ) {
                        *param_2 = *piVar6;
                        param_2[1] = local_160;
                        param_2[2] = local_15c;
                        param_2[3] = local_158;
                        FUN_82efd200(*piVar6);
                        FUN_82efc938();
                        return;
                      }
                    }
                  }
                }
              }
LAB_82e97c98:
              lVar9 = lVar9 + 1;
            } while ((int)lVar9 < iVar5);
          }
        }
      }
    }
  }
LAB_82e97ca4:
  FUN_82efd200(0xffffffffffffffff);
  FUN_82efc938();
  return;
}

