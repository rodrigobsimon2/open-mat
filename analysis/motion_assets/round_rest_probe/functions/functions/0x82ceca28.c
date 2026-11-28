// rea decompile_all
// name: FUN_82ceca28
// address: 0x82ceca28
// body: available
// range: 0x82ceca28-0x82cecc6b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2b4895d64b3263dd4592e38dc557eaafa2ba2b7eeb106e303d0a6e94041c315f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest_probe/seeds.tsv (sha256 046195926b4c22ac094930d73c667c68c6adc7e696e5b35323b420adfaf24d85: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ceca28(undefined8 param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  longlong lVar7;
  
  piVar1 = (int *)FUN_82efc900();
  if ((DAT_83574a00 == 0) || (iVar2 = func_0x82ee89e8(), iVar2 == 0)) {
    iVar2 = func_0x82b7b888(*piVar1);
    if (iVar2 != 0) {
      return 0;
    }
    *(undefined4 *)(*piVar1 + 15000) = 0xffffffff;
  }
  else {
    iVar2 = func_0x82ee8f00(DAT_83574a00);
    if (iVar2 == 0) {
      return 0;
    }
    iVar2 = func_0x82ee8b38(DAT_83574a00);
    if (iVar2 != 0) {
      return 0;
    }
    func_0x82ee8998(DAT_83574a00);
  }
  if (((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) &&
     (piVar3 = (int *)*piVar1, (piVar3[0xf30] & 1U) == 0)) {
    (**(code **)(*piVar3 + 0x60))(piVar3,0x3f,0xffffffffffffffff,0xffffffffffffffff,0);
  }
  uVar4 = 0x70;
  uVar6 = 0x6c;
  uVar5 = 0x72;
  if (param_2 == 0x6b) {
    uVar4 = 0x70;
    uVar6 = 0x6c;
    uVar5 = 0x72;
    iVar2 = func_0x82ed07a8();
    if (iVar2 == 0) {
      func_0x82b7b028(*piVar1,0,0xffffffffffffffff);
    }
  }
  else if (param_2 == 0xcf) {
    uVar4 = 0xd4;
    uVar6 = 0xd0;
    uVar5 = 0xd6;
  }
  else if (param_2 == 0x133) {
    uVar4 = 0x138;
    uVar6 = 0x134;
    uVar5 = 0x13a;
  }
  if ((*(uint *)(*piVar1 + 0x3d70) & 0x80000000) == 0) {
    if (((param_2 != 0x6b) || (iVar2 = func_0x82b44c08(), iVar2 != 0)) && (0 < piVar1[7])) {
      iVar2 = *piVar1;
      *(undefined4 *)(iVar2 + 0x3d10) = uVar6;
      *(undefined4 *)(iVar2 + 0x3d14) = 0;
      if (param_2 != 0xcf) {
        func_0x82b33760();
        func_0x82b3ad78();
      }
      if (DAT_83575e9c == 0) {
        return 0;
      }
      if (*(int *)(DAT_83575e9c + 0x24c0) == 0) {
        return 0;
      }
      func_0x82b547c8(*(int *)(DAT_83575e9c + 0x24c0),0x4e,0);
      return 0;
    }
    iVar2 = func_0x82ed07a8();
    if (iVar2 != 0) {
      iVar2 = *piVar1;
      *(undefined4 *)(iVar2 + 0x3d10) = uVar5;
      *(undefined4 *)(iVar2 + 0x3d14) = 0;
      return 0;
    }
  }
  else {
    piVar1[6] = -1;
    piVar1[7] = 0;
    piVar1[8] = 0;
    piVar3 = piVar1 + 9;
    piVar1[9] = 0;
    lVar7 = 10;
    do {
      piVar3 = piVar3 + 1;
      *piVar3 = -1;
      lVar7 = lVar7 + -1;
    } while (lVar7 != 0);
  }
  iVar2 = *piVar1;
  *(undefined4 *)(iVar2 + 0x3d14) = 0;
  *(undefined4 *)(iVar2 + 0x3d10) = uVar4;
  return 0;
}

