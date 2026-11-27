// rea decompile_all
// name: FUN_82339fd0
// address: 0x82339fd0
// body: available
// range: 0x82339fd0-0x8233a02b inclusive
// range: 0x8233a058-0x8233a6c3 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82339fd0(void)

{
  uint uVar1;
  int *piVar4;
  undefined8 uVar2;
  undefined8 uVar3;
  int *piVar5;
  char cVar10;
  int iVar6;
  int *piVar7;
  int iVar8;
  undefined4 *puVar9;
  undefined8 uVar11;
  undefined4 local_50;
  undefined4 local_4c [19];
  
  piVar4 = (int *)FUN_82efc8fc();
  uVar2 = func_0x8280f538();
  uVar3 = func_0x82338d58();
  uVar11 = 0xffffffff80000000;
  piVar5 = (int *)func_0x82339e88(piVar4,0x11);
  iVar8 = DAT_834458f8;
  switch(*piVar5) {
  case 0:
    iVar6 = func_0x82324620(piVar4);
    uVar1 = DAT_8326ff58;
    iVar8 = piVar4[0x18];
    piVar4[0x18] = iVar8 + 1U;
    if (iVar8 + 1U < uVar1) {
      if (iVar6 == 1) {
        uVar11 = 0xffffffff80000000;
        piVar4[0x1c] = 3;
        *piVar5 = 1;
      }
    }
    else {
      if (iVar6 == 1) {
        piVar4[0x1c] = 3;
      }
      uVar11 = 0xffffffff80000000;
      *piVar5 = 1;
    }
    break;
  case 1:
    uVar2 = func_0x82342da0();
    iVar6 = func_0x82342da0();
    if (iVar6 != 0) {
      func_0x82343d40(uVar2);
    }
    if (iVar8 != 0) {
      *(undefined4 *)(iVar8 + 0x120) = 1;
    }
    func_0x82338fa0(uVar3);
    func_0x82eea100(DAT_83574a00);
    DAT_8344a154 = 1;
    if ((DAT_83574a08 != 0) && (*(int *)(DAT_83574a08 + 0x2b8) == 0)) {
      func_0x82b494b8(DAT_83574a08,1,0xffffffffffffffff,0xffffffffffffffff,0);
    }
    uVar11 = 0xffffffff80000000;
    *piVar5 = ((uint)LZCOUNT(piVar4[0x1c] + -3) >> 5) + 2;
    break;
  case 2:
    iVar8 = func_0x82322998(piVar4);
    if (iVar8 != -0x80000000) {
      if (iVar8 == -0x70000000) {
        piVar4[7] = 0;
      }
      uVar11 = 0xffffffff80000000;
      *piVar5 = 3;
    }
    break;
  case 3:
    if ((piVar4[0x1c] == 3) || (piVar4[7] == 0)) {
      func_0x823379d0(local_4c);
      iVar8 = DAT_834458f8;
      if (DAT_834458f8 != 0) {
        func_0x828f05a0(DAT_834458f8);
        func_0x829f93f0(iVar8,0xfffffffffaf0ca5b);
      }
      piVar4[5] = 1;
      func_0x8280a820(local_4c[0],0xff,1,1);
      *piVar5 = 4;
      func_0x82329278(piVar4,3,1);
      iVar8 = DAT_8344ac98;
      if (DAT_8344ac98 != 0) {
        func_0x828d5820(DAT_8344ac98,0);
        func_0x82b90628(iVar8,0,0,6,600,10);
      }
      puVar9 = local_4c;
    }
    else {
      func_0x823379d0(&local_50);
      iVar8 = DAT_834458f8;
      if (DAT_834458f8 != 0) {
        if (DAT_83574900 == 0x13) {
          cVar10 = func_0x82ee8980(DAT_83574a00);
          if (cVar10 == '\r') {
            uVar2 = 0xffffffffca7cf2e3;
          }
          else {
            iVar6 = func_0x82325180(piVar4);
            if (((iVar6 == 0) && (iVar6 = func_0x82961f88(piVar4), iVar6 != 0)) &&
               (iVar6 = func_0x82325100(piVar4), iVar6 != 0)) {
              uVar2 = 0xffffffffce281c91;
            }
            else {
              uVar2 = 0xffffffffa43a38c3;
            }
          }
        }
        else {
          if (DAT_83574900 == 0x14) goto LAB_8233a28c;
          if (DAT_83574900 == 0x15) {
            uVar2 = 0xffffffffca7cf2e3;
          }
          else {
            uVar2 = 0xffffffffdcccf0f1;
          }
        }
        func_0x829f93f0(iVar8,uVar2);
      }
LAB_8233a28c:
      func_0x8280a820(local_50,0xf9,1,1);
      piVar4[5] = 0;
      puVar9 = &local_50;
      *piVar5 = 10;
    }
    func_0x828d5820(puVar9);
    iVar8 = piVar4[0x1c];
    if (iVar8 - 1U < 5) {
      if ((iVar8 == 1) || (iVar8 == 2)) {
LAB_8233a3d4:
        func_0x82338ed0(uVar3);
      }
      else if (iVar8 == 3) {
        if (DAT_83574900 == 0x15) {
          if (DAT_83574a00 != 0) {
            func_0x82ee8d30(DAT_83574a00,0x2bc4,0xffffffffffffffff,0);
          }
        }
        else {
          func_0x82338f38(uVar3);
        }
      }
      else {
        if (iVar8 == 4) goto LAB_8233a3d4;
        func_0x828d5820(uVar3);
      }
    }
    if ((piVar4[0x1c] != 0) && (DAT_833dfa84 != 0)) {
      FUN_827d26f8(DAT_833dfa84,0xffffffffe55b7cf6,3);
      uVar11 = 0xffffffff80000000;
    }
    break;
  case 4:
    piVar7 = (int *)func_0x82339df0(piVar4,0x10);
    func_0x8280f538();
    iVar8 = func_0x82817438(0x403e000000000000,uVar2);
    *piVar7 = iVar8;
    if (iVar8 < 0) {
      func_0x82339dd0(piVar4,0x10);
      *piVar5 = 6;
      if (*piVar4 != 0) {
        uVar11 = 0xffffffff80000000;
        *piVar4 = 0;
      }
    }
    else {
      uVar11 = 0xffffffff80000000;
      *piVar5 = 5;
    }
    break;
  case 5:
    puVar9 = (undefined4 *)func_0x82339df0(piVar4,0x10);
    iVar8 = func_0x82324188(piVar4,*puVar9);
    if (iVar8 != -0x80000000) {
      *piVar5 = 6;
      func_0x823242a8(piVar4,*puVar9);
      func_0x82339dd0(piVar4,0x10);
      if (*piVar4 != 0) {
        uVar11 = 0xffffffff80000000;
        *piVar4 = 0;
      }
    }
    break;
  case 6:
    piVar7 = (int *)func_0x82339df0(piVar4,0x10);
    func_0x8280f538();
    iVar8 = func_0x82810578(0x403e000000000000,uVar2);
    *piVar7 = iVar8;
    if (iVar8 < 0) {
      func_0x82339dd0(piVar4,0x10);
      uVar11 = 0xffffffff80000000;
      *piVar5 = 8;
    }
    else {
      uVar11 = 0xffffffff80000000;
      *piVar5 = 7;
    }
    break;
  case 7:
    puVar9 = (undefined4 *)func_0x82339df0(piVar4,0x10);
    iVar8 = func_0x82324188(piVar4,*puVar9);
    if (iVar8 == -0x80000000) {
      return 0xffffffff80000000;
    }
    *piVar5 = 8;
    func_0x823242a8(piVar4,*puVar9);
    goto LAB_8233a6ac;
  case 8:
    piVar7 = (int *)func_0x82339df0(piVar4,0x10);
    func_0x8280f538();
    iVar8 = func_0x82811330(0x403e000000000000,uVar2,0);
    *piVar7 = iVar8;
    if (-1 < iVar8) {
      *piVar5 = 9;
      return 0xffffffff80000000;
    }
    func_0x82eea1d0(DAT_83574a00);
    func_0x82339dd0(piVar4,0x10);
    uVar11 = 0xffffffff90000000;
    goto LAB_8233a690;
  case 9:
    puVar9 = (undefined4 *)func_0x82339df0(piVar4,0x10);
    iVar8 = func_0x82324188(piVar4,*puVar9);
    if (iVar8 == -0x80000000) {
      return 0xffffffff80000000;
    }
    func_0x82eea1d0(DAT_83574a00);
    uVar11 = 0;
    func_0x823242a8(piVar4,*puVar9);
    func_0x82339dd0(piVar4,0x10);
    goto LAB_8233a690;
  case 10:
    if (DAT_83574a08 == 0) {
      return 0xffffffff80000000;
    }
    func_0x82eea1d0(DAT_83574a00);
    DAT_83541eac = 0xff;
    DAT_83541ebc = 6;
    DAT_83541eba = 600;
    func_0x82340198(piVar4);
    uVar11 = 0;
LAB_8233a690:
    puVar9 = (undefined4 *)func_0x82339e98(piVar4,0x12);
    *piVar5 = 1;
    *puVar9 = (int)uVar11;
LAB_8233a6ac:
    func_0x82339dd0(piVar4,0x10);
  }
  return uVar11;
}

