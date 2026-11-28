// rea decompile_all
// name: FUN_82cf0f40
// address: 0x82cf0f40
// body: available
// range: 0x82cf0f40-0x82cf133b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_82cf0f40(undefined8 param_1,int param_2)

{
  int *piVar2;
  int iVar3;
  ulonglong uVar1;
  undefined4 uVar4;
  int iVar5;
  int *piVar6;
  longlong lVar7;
  
  piVar2 = (int *)FUN_82efc90c();
  if ((param_2 == 0xd7) || (param_2 == 0x13b)) {
    iVar3 = func_0x82ee8f00(DAT_83574a00);
    if (iVar3 == 0) {
      return 0;
    }
    iVar3 = func_0x82ee9100(DAT_83574a00);
    if ((iVar3 != 1) && (iVar3 = func_0x82cef2f0(piVar2,0), iVar3 != 0)) {
      return 0;
    }
    func_0x82cf1f48(piVar2[1]);
    func_0x82cf1f78(piVar2[1]);
  }
  iVar3 = func_0x82ed07a8();
  if (((iVar3 != 0) && (piVar2[1] != 0)) && (iVar3 = func_0x82cf1ed0(), iVar3 != 0)) {
    return 0;
  }
  if (param_2 == 0x73) {
    uVar4 = 0x74;
  }
  else if (param_2 == 0xd7) {
    if ((_DAT_83574960 & 0x10000) == 0) {
      iVar3 = *piVar2;
      if (((*(uint *)(iVar3 + 0x3d70) & 0x4000) == 0) &&
         (((_DAT_83574960 & 0x80) != 0 || ((_DAT_83574960 & 0x40) != 0)))) {
        *(undefined4 *)(iVar3 + 0x3d10) = 0xd8;
        *(undefined4 *)(iVar3 + 0x3d14) = 0;
        return 0;
      }
      if ((*(uint *)(iVar3 + 0x3d70) & 0x2000) == 0) {
        uVar1 = func_0x82b46e68();
        *(uint *)(*piVar2 + 0x3d70) = *(uint *)(*piVar2 + 0x3d70) & 0xbfffffff;
        *(uint *)(*piVar2 + 0x3d70) = *(uint *)(*piVar2 + 0x3d70) & 0x7fffffff;
        if ((int)uVar1 != 0) {
          *(uint *)(*piVar2 + 0x3d70) =
               (uint)((uVar1 & 0xffffffff) << 0xc) & 0x1000 |
               *(uint *)(*piVar2 + 0x3d70) & 0xffffefff;
          *(uint *)(*piVar2 + 0x3d70) =
               (uint)((uVar1 & 0xffffffff) << 0xd) & 0x2000 |
               *(uint *)(*piVar2 + 0x3d70) & 0xffffdfff;
          iVar3 = *piVar2;
          *(undefined4 *)(iVar3 + 0x3d14) = 0;
          *(undefined4 *)(iVar3 + 0x3d10) = 0xce;
          (**(code **)(*(int *)*piVar2 + 0x18))();
          iVar3 = 0;
          piVar2[7] = 0;
          piVar2[6] = -1;
          piVar6 = piVar2 + 9;
          piVar2[8] = 0;
          piVar2[9] = 0;
          lVar7 = 10;
          do {
            piVar6 = piVar6 + 1;
            *piVar6 = -1;
            lVar7 = lVar7 + -1;
          } while (lVar7 != 0);
          if (*(int **)(*piVar2 + 0x3e28) != (int *)0x0) {
            (**(code **)(**(int **)(*piVar2 + 0x3e28) + 0x24))();
          }
          if (DAT_8344ac48 != 0) {
            func_0x82b40fa0(DAT_8344ac48,piVar2 + 10);
          }
          iVar5 = 0;
          piVar6 = piVar2 + 10;
          do {
            if (*piVar6 == -1) break;
            iVar3 = iVar3 + 1;
            iVar5 = iVar5 + 1;
            piVar6 = piVar6 + 1;
          } while (iVar3 < 10);
          piVar2[7] = iVar5;
          return 0;
        }
      }
    }
    uVar4 = 0xdb;
  }
  else {
    if (param_2 != 0x13b) {
      return 0;
    }
    if ((_DAT_83574960 & 0x10000) == 0) {
      iVar3 = *piVar2;
      if (((*(uint *)(iVar3 + 0x3d70) & 0x4000) == 0) &&
         (((_DAT_83574960 & 0x80) != 0 || ((_DAT_83574960 & 0x40) != 0)))) {
        *(undefined4 *)(iVar3 + 0x3d10) = 0x13c;
        *(undefined4 *)(iVar3 + 0x3d14) = 0;
        return 0;
      }
      if (((*(uint *)(iVar3 + 0x3d70) & 0x2000) == 0) &&
         (uVar1 = func_0x82b46e68(), (int)uVar1 != 0)) {
        *(uint *)(*piVar2 + 0x3d70) =
             (uint)((uVar1 & 0xffffffff) << 0xc) & 0x1000 | *(uint *)(*piVar2 + 0x3d70) & 0xffffefff
        ;
        *(uint *)(*piVar2 + 0x3d70) =
             (uint)((uVar1 & 0xffffffff) << 0xd) & 0x2000 | *(uint *)(*piVar2 + 0x3d70) & 0xffffdfff
        ;
        iVar3 = *piVar2;
        *(undefined4 *)(iVar3 + 0x3d14) = 0;
        *(undefined4 *)(iVar3 + 0x3d10) = 0x132;
        (**(code **)(*(int *)*piVar2 + 0x18))();
        iVar3 = 0;
        lVar7 = 10;
        piVar2[7] = 0;
        piVar2[6] = -1;
        piVar6 = piVar2 + 9;
        piVar2[8] = 0;
        piVar2[9] = 0;
        do {
          piVar6 = piVar6 + 1;
          *piVar6 = -1;
          lVar7 = lVar7 + -1;
        } while (lVar7 != 0);
        if (*(int **)(*piVar2 + 0x3e28) != (int *)0x0) {
          (**(code **)(**(int **)(*piVar2 + 0x3e28) + 0x24))();
        }
        if (DAT_8344ac48 != 0) {
          func_0x82b40fa0(DAT_8344ac48,piVar2 + 10);
        }
        iVar5 = 0;
        piVar6 = piVar2 + 10;
        do {
          if (*piVar6 == -1) break;
          iVar3 = iVar3 + 1;
          iVar5 = iVar5 + 1;
          piVar6 = piVar6 + 1;
        } while (iVar3 < 10);
        piVar2[7] = iVar5;
        return 0;
      }
    }
    uVar4 = 0x13f;
  }
  iVar3 = *piVar2;
  *(undefined4 *)(iVar3 + 0x3d14) = 0;
  *(undefined4 *)(iVar3 + 0x3d10) = uVar4;
  return 0;
}

