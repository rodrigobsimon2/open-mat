// rea decompile_all
// name: FUN_82cea190
// address: 0x82cea190
// body: available
// range: 0x82cea190-0x82cea64f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2b4895d64b3263dd4592e38dc557eaafa2ba2b7eeb106e303d0a6e94041c315f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest_probe/seeds.tsv (sha256 046195926b4c22ac094930d73c667c68c6adc7e696e5b35323b420adfaf24d85: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_82cea190(undefined8 param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  char cVar3;
  int *piVar4;
  uint uVar5;
  longlong lVar6;
  
  piVar1 = (int *)FUN_82efc904();
  if (DAT_83574a00 != 0) {
    iVar2 = func_0x82ee8f00();
    if (iVar2 == 0) {
      iVar2 = func_0x82ee9100(DAT_83574a00);
      if (iVar2 != 2) {
        return 0;
      }
    }
    else {
      func_0x82cf1f48(piVar1[1]);
      func_0x82cf1f60(piVar1[1]);
    }
  }
  iVar2 = func_0x82ed07a8();
  if (((iVar2 != 0) && (piVar1[1] != 0)) && (iVar2 = func_0x82cf1ed0(), iVar2 != 0)) {
    return 0;
  }
  iVar2 = func_0x82b43f60(*piVar1);
  if (iVar2 < 0) {
    func_0x82b43fd8(*piVar1);
  }
  func_0x82b44070(*piVar1);
  if (param_2 < 0x1fa) {
    if (param_2 == 0x1f9) {
      iVar2 = *piVar1;
      *(undefined4 *)(iVar2 + 0x3d10) = 0x1fa;
      *(undefined4 *)(iVar2 + 0x3d14) = 0;
      return 0;
    }
    if (param_2 == 0x69) {
      if ((*(uint *)(*piVar1 + 0x3d70) & 0x80000000) != 0) {
        piVar1[7] = 0;
        piVar1[8] = 0;
        piVar1[9] = 0;
        piVar1[6] = -1;
        piVar4 = piVar1 + 9;
        lVar6 = 10;
        do {
          piVar4 = piVar4 + 1;
          *piVar4 = -1;
          lVar6 = lVar6 + -1;
        } while (lVar6 != 0);
        *(uint *)(*piVar1 + 0x3d70) = *(uint *)(*piVar1 + 0x3d70) | 0x2000000;
        *(uint *)(*piVar1 + 0x3d70) = *(uint *)(*piVar1 + 0x3d70) | 0x20000000;
        iVar2 = *piVar1;
        *(undefined4 *)(iVar2 + 0x3d14) = 0;
        *(undefined4 *)(iVar2 + 0x3d10) = 0x72;
        return 0;
      }
      iVar2 = func_0x82b44c08();
      if (iVar2 != 0) {
        iVar2 = *piVar1;
        if (piVar1[7] < 1) {
          *(undefined4 *)(iVar2 + 0x3d14) = 0;
          *(undefined4 *)(iVar2 + 0x3d10) = 0x72;
          return 0;
        }
        *(uint *)(iVar2 + 0x3d70) = *(uint *)(iVar2 + 0x3d70) | 0x2000000;
        iVar2 = *piVar1;
        *(undefined4 *)(iVar2 + 0x3d14) = 0;
        *(undefined4 *)(iVar2 + 0x3d10) = 0x6a;
        return 1;
      }
      uVar5 = 0x17c;
      do {
        if ((*(int *)(uVar5 + *piVar1) != 0) &&
           (piVar4 = *(int **)(*(int *)(uVar5 + *piVar1) + 0xec8), piVar4 != (int *)0x0)) {
          (**(code **)(*piVar4 + 0x20))();
        }
        uVar5 = uVar5 + 4;
      } while (uVar5 < 0x1a4);
      func_0x82b7b028(*piVar1,0,0xffffffffffffffff);
      iVar2 = *piVar1;
      *(undefined4 *)(iVar2 + 0x3d14) = 0;
      *(undefined4 *)(iVar2 + 0x3d10) = 0x74;
      return 0;
    }
    if (param_2 == 0xcd) {
      iVar2 = *piVar1;
      if ((*(uint *)(iVar2 + 0x3d70) & 0x80000000) == 0) {
        if ((0 < piVar1[7]) &&
           ((*(uint *)(iVar2 + 0x3d70) = *(uint *)(iVar2 + 0x3d70) | 0x2000000,
            (_DAT_83574960 & 0x20000) == 0 || (iVar2 = *piVar1, *(int *)(iVar2 + 0x3a48) != 5)))) {
          if ((*(int *)(*piVar1 + 0x3a48) == 5) &&
             ((cVar3 = func_0x82ee8980(DAT_83574a00), cVar3 == '\x06' ||
              (cVar3 = func_0x82ee8980(DAT_83574a00), cVar3 == '\a')))) {
            iVar2 = *piVar1;
            *(undefined4 *)(iVar2 + 0x3d10) = 0xd6;
            *(undefined4 *)(iVar2 + 0x3d14) = 0;
            return 0;
          }
          iVar2 = *piVar1;
          *(undefined4 *)(iVar2 + 0x3d10) = 0xce;
          *(undefined4 *)(iVar2 + 0x3d14) = 0;
          return 0;
        }
      }
      else if (((*(uint *)(iVar2 + 0x3d70) & 0x4000) == 0) &&
              (((_DAT_83574960 & 0x80) != 0 || ((_DAT_83574960 & 0x40) != 0)))) {
        *(undefined4 *)(iVar2 + 0x3d10) = 0xd8;
        *(undefined4 *)(iVar2 + 0x3d14) = 0;
        return 0;
      }
      *(undefined4 *)(iVar2 + 0x3d10) = 0xd6;
      *(undefined4 *)(iVar2 + 0x3d14) = 0;
      return 0;
    }
    if (param_2 == 0x131) {
      iVar2 = *piVar1;
      if ((*(uint *)(iVar2 + 0x3d70) & 0x80000000) != 0) {
        *(uint *)(iVar2 + 0x3d70) = *(uint *)(iVar2 + 0x3d70) | 0x2000000;
        iVar2 = *piVar1;
        *(undefined4 *)(iVar2 + 0x3d10) = 0x13a;
        *(undefined4 *)(iVar2 + 0x3d14) = 0;
        return 0;
      }
      if (piVar1[7] < 1) {
        *(undefined4 *)(iVar2 + 0x3d10) = 0x13a;
        *(undefined4 *)(iVar2 + 0x3d14) = 0;
        return 0;
      }
      *(uint *)(iVar2 + 0x3d70) = *(uint *)(iVar2 + 0x3d70) | 0x2000000;
      iVar2 = *piVar1;
      *(undefined4 *)(iVar2 + 0x3d14) = 0;
      *(undefined4 *)(iVar2 + 0x3d10) = 0x132;
      return 0;
    }
  }
  else if (param_2 == 0x2715) {
    iVar2 = *piVar1;
    *(undefined4 *)(iVar2 + 0x3d10) = 0x2716;
    *(undefined4 *)(iVar2 + 0x3d14) = 0;
    func_0x82b46c30(*piVar1,0,0);
  }
  else if (param_2 == 0x2779) {
    iVar2 = *piVar1;
    *(undefined4 *)(iVar2 + 0x3d10) = 0x277a;
    *(undefined4 *)(iVar2 + 0x3d14) = 0;
    func_0x82b46c30(*piVar1,0,0);
    return 1;
  }
  return 0;
}

