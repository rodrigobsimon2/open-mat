// rea decompile_all
// name: FUN_82c200e0
// address: 0x82c200e0
// body: available
// range: 0x82c200e0-0x82c202bf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c200e0(undefined8 param_1,ulonglong param_2,undefined8 param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  char *pcVar6;
  int *piVar7;
  uint uVar8;
  char *pcVar9;
  double dVar10;
  int aiStack_50 [2];
  int iStack_48;
  int iStack_44;
  
  iVar2 = FUN_82efc900();
  piVar5 = (int *)param_3;
  iVar3 = (**(code **)(*piVar5 + 0xbc))(param_3);
  if ((iVar3 < 0) || (9 < iVar3)) {
    iVar3 = 0;
  }
  else {
    iVar3 = *(int *)((iVar3 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar4 = func_0x82b9c870(param_3,iVar2 + 0x330);
  if ((iVar3 != 0) && (iVar4 != 0)) {
    if ((piVar5[0xc90] == 1) && ((piVar5[0xc95] == 0 && (*(int *)(iVar3 + 0x3264) == 1)))) {
      uVar8 = *(uint *)(iVar4 + 0x7c) & 0xff;
    }
    else {
      uVar8 = *(uint *)(iVar4 + 0x20) >> 2 & 0xff;
      if (*(int *)(iVar3 + 0x3264) != 0) {
        uVar8 = *(uint *)(iVar4 + 0x20) >> 10 & 0xff;
      }
    }
    if (uVar8 != 0) {
      if ((param_2 & 0xffffffff) != 0) {
        pcVar9 = (char *)(iVar2 + 0xc50);
        iVar3 = 0;
        pcVar6 = pcVar9;
        do {
          if (*pcVar6 == *(char *)param_2) {
            pcVar6 = pcVar9 + iVar3 * 0x10;
            goto LAB_82c201e0;
          }
          iVar3 = iVar3 + 1;
          pcVar6 = pcVar6 + 0x10;
        } while (iVar3 < 6);
        pcVar6 = (char *)0x0;
LAB_82c201e0:
        dVar10 = (double)func_0x822427c0(iVar2);
        if (pcVar6 == (char *)0x0) {
          uVar1 = *(ushort *)((char *)param_2 + 2);
        }
        else {
          uVar1 = *(ushort *)(pcVar6 + 2);
        }
        iVar2 = (int)dVar10 + -1;
        aiStack_50[0] = uVar1 + uVar8;
        _iStack_48 = CONCAT44(iVar2,(int)dVar10);
        piVar7 = &iStack_48;
        if ((int)(uVar1 + uVar8) <= iVar2) {
          piVar7 = aiStack_50;
        }
        func_0x82c1d458(pcVar9,param_2,*piVar7);
      }
      iVar2 = piVar5[0x199];
      if (iVar2 < 0) {
        return 1;
      }
      if (1 < iVar2) {
        return 1;
      }
      if (*(int *)((iVar2 + 1) * 4 + iRam83574a68) == 0) {
        return 1;
      }
      if ((iVar2 < 0) || (1 < iVar2)) {
        iVar2 = 0;
      }
      else {
        iVar2 = *(int *)((iVar2 + 1) * 4 + iRam83574a68);
      }
      if (uVar8 == 0) {
        return 1;
      }
      *(uint *)(iVar2 + 0xdc8) = uVar8;
      *(undefined4 *)(iVar2 + 0xdcc) = 1;
      return 1;
    }
  }
  return 0;
}

