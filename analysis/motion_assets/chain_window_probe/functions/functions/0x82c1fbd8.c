// rea decompile_all
// name: FUN_82c1fbd8
// address: 0x82c1fbd8
// body: available
// range: 0x82c1fbd8-0x82c1fd1f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c1fbd8(undefined8 param_1,undefined8 param_2)

{
  undefined4 uVar1;
  int iVar3;
  undefined8 uVar2;
  int iVar4;
  undefined4 uVar5;
  int *piVar6;
  
  iVar3 = FUN_82efc900();
  if (*(int *)(iVar3 + 0x20) == 0) {
    piVar6 = (int *)0x0;
  }
  else {
    piVar6 = *(int **)(*(int *)(iVar3 + 0x20) + 0x130);
  }
  if ((piVar6 != (int *)0x0) && (piVar6[0x1bcc] != 0)) {
    uVar1 = *(undefined4 *)(iVar3 + 0x4c);
    uVar2 = func_0x82e30760(piVar6[0x1bcc],param_2,uVar1);
    iVar4 = (int)uVar2;
    if (((iVar4 == 0) || (iVar4 == 1)) && (iVar4 = FUN_82c1f968(iVar3,iVar4 == 0), iVar4 != 0)) {
      if ((((DAT_83574a08 != 0) && (iVar4 = (**(code **)(*piVar6 + 0xbc))(piVar6), -1 < iVar4)) &&
          (iVar4 < 10)) && (*(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08) != 0)) {
        iVar4 = (**(code **)(*piVar6 + 0xbc))(piVar6);
        if ((iVar4 < 0) || (9 < iVar4)) {
          uVar5 = 0;
        }
        else {
          uVar5 = *(undefined4 *)((iVar4 + 0x5f) * 4 + DAT_83574a08);
        }
        iVar4 = func_0x822c2840(uVar5);
        if (iVar4 != 0) {
          if (*(short *)(iVar4 + 4) == 4) {
            return;
          }
          if (*(short *)(iVar4 + 4) == 0x195) {
            return;
          }
        }
      }
      func_0x82d822e8(piVar6,*(undefined4 *)(iVar3 + 0x4c4),param_2,uVar2,uVar1);
    }
  }
  return;
}

