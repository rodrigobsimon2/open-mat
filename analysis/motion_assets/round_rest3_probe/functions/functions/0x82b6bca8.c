// rea decompile_all
// name: FUN_82b6bca8
// address: 0x82b6bca8
// body: available
// range: 0x82b6bca8-0x82b6bd17 inclusive
// range: 0x82b6be2c-0x82b6dae7 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b6bca8(undefined8 param_1,longlong param_2,ulonglong param_3,ulonglong param_4,
                 ulonglong param_5)

{
  uint uVar1;
  int *piVar2;
  ulonglong uVar3;
  int *piVar4;
  int iVar5;
  undefined8 uVar6;
  code *pcVar7;
  
  uVar3 = ZEXT48(&stack0x00000000);
  piVar4 = (int *)FUN_82efc8f4();
  FUN_82b6a658();
  piVar2 = DAT_83574a14;
  iVar5 = (int)param_2;
  switch(iVar5) {
  case 0:
    func_0x82748d38();
    if (DAT_83574a14 != (int *)0x0) {
      iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,6);
      if (iVar5 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,6,0);
      }
      iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0xb);
      if (iVar5 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0xb,0);
      }
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,6,uVar3 - 0x1160);
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0xb,0);
    }
    if (DAT_83574a10 != (int *)0x0) {
      (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,4,0);
      *(undefined4 *)((int)((param_2 + 0xeacU & 0xffffffff) << 2) + (int)piVar4) = 1;
      return;
    }
    goto switchD_82b6bd14_caseD_6;
  case 1:
    if (DAT_83574a14 != (int *)0x0) {
      iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0xc);
      if (iVar5 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0xc,0);
      }
      iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0xd);
      if (iVar5 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0xd,0);
      }
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0xc,0);
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0xd,0);
    }
    if (DAT_83574a10 != (int *)0x0) {
      (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,3,0);
    }
    func_0x82c35588();
    *(undefined4 *)((int)((param_2 + 0xeacU & 0xffffffff) << 2) + (int)piVar4) = 1;
    return;
  case 2:
    if (DAT_83574a14 != (int *)0x0) {
      iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0xc);
      if (iVar5 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0xc,0);
      }
      iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0xe);
      if (iVar5 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0xe,0);
      }
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0xc,0);
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0xe,0);
    }
    if (DAT_83574a10 != (int *)0x0) {
      (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,3,0);
    }
    func_0x82c35588();
    *(undefined4 *)((int)((param_2 + 0xeacU & 0xffffffff) << 2) + (int)piVar4) = 1;
    return;
  case 3:
    if (DAT_83574a14 != (int *)0x0) {
      iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0xc);
      if (iVar5 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0xc,0);
      }
      iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0xf);
      if (iVar5 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0xf,0);
      }
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0xc,0);
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0xf,0);
    }
    if (DAT_83574a10 != (int *)0x0) {
      (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,3,0);
    }
    func_0x82c35588();
    *(undefined4 *)((int)((param_2 + 0xeacU & 0xffffffff) << 2) + (int)piVar4) = 1;
    return;
  case 4:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x15);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x15,0);
    }
    param_5 = uVar3 - 0x10e0;
    uVar6 = 0x15;
    goto LAB_82b6dac4;
  case 5:
    if ((param_4 & 0xffffffff) == 0) {
      func_0x82b6a4f0(uVar3 - 0x1090);
      FUN_82efca20(uVar3 - 0x1084,0,0x200);
      FUN_82efca20(uVar3 - 0xe84,0,0x200);
      if (DAT_83574a14 != (int *)0x0) {
        iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x14);
        if (iVar5 == 0) {
          (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x14,0);
        }
        (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x14,uVar3 - 0x1090);
        if (((DAT_83574a10[2] != 0) && (7 < *(ushort *)(DAT_83574a10 + 1))) &&
           (*(int *)(DAT_83574a10[2] + 0x11cc) != 0)) {
          (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,7,1);
          *(undefined4 *)((int)((param_2 + 0xeacU & 0xffffffff) << 2) + (int)piVar4) = 1;
          return;
        }
      }
    }
    else if (((param_4 & 0xffffffff) != 1) && (2 < (param_4 & 0xffffffff))) {
      return;
    }
  default:
    goto switchD_82b6bd14_caseD_6;
  case 7:
    func_0x82b6a4f0(uVar3 - 0x870);
    FUN_82efca20(uVar3 - 0x864,0,0x200);
    FUN_82efca20(uVar3 - 0x664,0,0x200);
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x13);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x13,0);
    }
    param_5 = uVar3 - 0x870;
    uVar6 = 0x13;
    goto LAB_82b6dac4;
  case 8:
    func_0x82b6a4f0(uVar3 - 0xc80);
    FUN_82efca20(uVar3 - 0xc74,0,0x200);
    FUN_82efca20(uVar3 - 0xa74,0,0x200);
    if (DAT_83574a14 != (int *)0x0) {
      iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x13);
      if (iVar5 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x13,0);
      }
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x13,uVar3 - 0xc80);
    }
    if (DAT_83574a10 != (int *)0x0) {
      (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,5,1);
      *(undefined4 *)((int)((param_2 + 0xeacU & 0xffffffff) << 2) + (int)piVar4) = 1;
      return;
    }
    goto switchD_82b6bd14_caseD_6;
  case 9:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    uVar6 = 0x2d;
    break;
  case 10:
    if (((param_3 & 0xffffffff) != 0) && ((param_3 & 0xffffffff) != 1)) {
      return;
    }
    goto switchD_82b6bd14_caseD_6;
  case 0xb:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x2c);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x2c,0);
    }
    param_5 = uVar3 - 0x1100;
    uVar6 = 0x2c;
    pcVar7 = *(code **)(*DAT_83574a14 + 0x88);
    goto LAB_82b6dad0;
  case 0xc:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    uVar6 = 0x2e;
    break;
  case 0xd:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x2e);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x2e,0);
    }
    param_5 = uVar3 - 0x1150;
    uVar6 = 0x2e;
    goto LAB_82b6dac4;
  case 0xe:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x11);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x11,0);
    }
    param_5 = uVar3 - 0x10b0;
    uVar6 = 0x11;
    goto LAB_82b6dac4;
  case 0xf:
    iVar5 = func_0x82b6a5c8();
    if ((iVar5 == 0) || (iVar5 = (**(code **)(*piVar4 + 0x50))(piVar4), iVar5 == 0))
    goto switchD_82b6bd14_caseD_6;
    iVar5 = func_0x82ed0cc8();
    if (iVar5 == 0) {
      if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
      param_5 = uVar3 - 0x10c0;
      uVar6 = 0x11;
      pcVar7 = *(code **)(*DAT_83574a14 + 0xa4);
    }
    else {
      param_5 = 0;
      uVar6 = 0x1c;
      pcVar7 = *(code **)(*DAT_83574a14 + 0x88);
    }
    goto LAB_82b6dad0;
  case 0x10:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x2f);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x2f,0);
    }
    uVar6 = 0x2f;
    break;
  case 0x11:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x43);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x43,0);
    }
    uVar6 = 0x43;
    break;
  case 0x12:
    if ((DAT_83574a14 == (int *)0x0) || ((DAT_83574928 == 0 && (DAT_83574900 == 5))))
    goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x45);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x45,0);
    }
    uVar6 = 0x45;
    goto LAB_82b6dac4;
  case 0x13:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x32);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x32,0);
    }
    uVar6 = 0x32;
    goto LAB_82b6dac4;
  case 0x14:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x33);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x33,0);
    }
    uVar6 = 0x33;
    break;
  case 0x15:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x35);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x35,0);
    }
    uVar6 = 0x35;
    break;
  case 0x17:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    uVar6 = 0x43;
    break;
  case 0x18:
    if ((DAT_83574a14 == (int *)0x0) || (DAT_8335d4a0 == 0)) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x3d);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x3d,0);
    }
    uVar6 = 0x3d;
    break;
  case 0x19:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x30);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x30,0);
    }
    uVar6 = 0x30;
    break;
  case 0x1a:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x36);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x36,0);
    }
    uVar6 = 0x36;
    break;
  case 0x1b:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x37);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x37,0);
    }
    uVar6 = 0x37;
    break;
  case 0x1c:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x38);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x38,0);
    }
    uVar6 = 0x38;
    break;
  case 0x1d:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x39);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x39,0);
    }
    uVar6 = 0x39;
    break;
  case 0x1e:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x3a);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x3a,0);
    }
    uVar6 = 0x3a;
    break;
  case 0x1f:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x3b);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x3b,0);
    }
    uVar6 = 0x3b;
    break;
  case 0x20:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x3c);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x3c,0);
    }
    uVar6 = 0x3c;
    break;
  case 0x21:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x4a);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x4a,0);
    }
    uVar6 = 0x4a;
    break;
  case 0x22:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x4b);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x4b,0);
    }
    uVar6 = 0x4b;
    break;
  case 0x23:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    uVar6 = 0x34;
    break;
  case 0x24:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    uVar6 = 0x3e;
    break;
  case 0x25:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    uVar6 = 0x46;
    break;
  case 0x26:
    if (DAT_83574a14 != (int *)0x0) {
      iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x52);
      if (iVar5 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x52,0);
      }
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x52,0);
    }
    if (DAT_83574a10 != (int *)0x0) {
      (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,2,1);
      iVar5 = func_0x82ed0cc8();
      if (iVar5 != 0) {
        (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,0x2d,1);
        *(undefined4 *)((int)((param_2 + 0xeacU & 0xffffffff) << 2) + (int)piVar4) = 1;
        return;
      }
    }
    goto switchD_82b6bd14_caseD_6;
  case 0x27:
    if (DAT_83574a14 != (int *)0x0) {
      iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x53);
      if (iVar5 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x53,0);
      }
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x53,uVar3 - 0x10f0);
      func_0x82c6e7b8(0);
      *(undefined4 *)((int)((param_2 + 0xeacU & 0xffffffff) << 2) + (int)piVar4) = 1;
      return;
    }
    goto switchD_82b6bd14_caseD_6;
  case 0x28:
    if (DAT_83574a14 != (int *)0x0) {
      iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x54);
      if (iVar5 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x54,0);
      }
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x54,param_5);
      (**(code **)(*piVar4 + 0x4c))(piVar4,0);
      *(undefined4 *)((int)((param_2 + 0xeacU & 0xffffffff) << 2) + (int)piVar4) = 1;
      return;
    }
    goto switchD_82b6bd14_caseD_6;
  case 0x29:
    if (((DAT_83574a14 == (int *)0x0) || (DAT_83574a08 == 0)) ||
       (iVar5 = func_0x82b44070(), iVar5 == 0)) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x55);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x55,0);
    }
    iVar5 = DAT_8335e8a8;
    if (DAT_8335e8a8 != 0) {
      func_0x823ddae0(DAT_8335e8a8);
      func_0x823d2288(iVar5);
      func_0x82345c88(iVar5);
      func_0x82345a58(iVar5);
      if (DAT_8335e8a4 != 0) {
        func_0x82344ca0(DAT_8335e8a4,0);
      }
    }
    param_5 = uVar3 - 0x1140;
    uVar6 = 0x55;
    goto LAB_82b6dac4;
  case 0x2a:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x56);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x56,0);
    }
    uVar6 = 0x56;
    break;
  case 0x2c:
  case 0x2d:
  case 0x2e:
  case 0x2f:
  case 0x30:
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
    uVar6 = 0x5f;
    if (iVar5 == 0x2d) {
      uVar6 = 0x60;
    }
    else if (iVar5 == 0x2e) {
      uVar6 = 0x61;
    }
    else if (iVar5 == 0x2f) {
      uVar6 = 0x5a;
    }
    else if (iVar5 == 0x30) {
      uVar6 = 8;
    }
    else if (iVar5 == 0x31) {
      uVar6 = 0x5b;
    }
    else if (iVar5 == 0x32) {
      uVar6 = 9;
    }
    else if (iVar5 == 0x33) {
      uVar6 = 0x5c;
    }
    else if (iVar5 == 0x34) {
      uVar6 = 10;
    }
    else if (iVar5 == 0x35) {
      uVar6 = 0x62;
    }
    else if (iVar5 == 0x36) {
      uVar6 = 99;
    }
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,uVar6);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,uVar6,0);
    }
    break;
  case 0x37:
    if (DAT_83574a14 != (int *)0x0) {
      iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x67);
      if (iVar5 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x67,0);
      }
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x67,0);
    }
    if (DAT_83574a10 != (int *)0x0) {
      (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,0x1a,1);
      *(undefined4 *)((int)((param_2 + 0xeacU & 0xffffffff) << 2) + (int)piVar4) = 1;
      return;
    }
    goto switchD_82b6bd14_caseD_6;
  case 0x38:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,100);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,100,0);
    }
    uVar6 = 100;
    break;
  case 0x39:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x65);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x65,0);
    }
    param_5 = uVar3 - 0x10a0;
    uVar6 = 0x65;
    goto LAB_82b6dac4;
  case 0x3a:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x4c);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x4c,0);
    }
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x4d);
    if (iVar5 != 0) goto switchD_82b6bd14_caseD_6;
    param_5 = 0;
    uVar6 = 0x4d;
    pcVar7 = *(code **)(*DAT_83574a14 + 0x7c);
    goto LAB_82b6dad0;
  case 0x3b:
    if ((DAT_83574a14 == (int *)0x0) || ((param_5 & 0xffffffff) == 0))
    goto switchD_82b6bd14_caseD_6;
    (**(code **)(*(int *)param_5 + 0xbc))(param_5);
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x4c);
    if (iVar5 != 0) {
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x4c,uVar3 - 0x11a0);
    }
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x4d);
    if (iVar5 == 0) goto switchD_82b6bd14_caseD_6;
    param_5 = uVar3 - 0x1180;
    uVar6 = 0x4d;
    goto LAB_82b6dac4;
  case 0x3c:
    iVar5 = func_0x82ed0cc8();
    if ((iVar5 == 0) || (DAT_83574a14 == (int *)0x0)) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x17);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x17,0);
    }
    uVar6 = 0x17;
    break;
  case 0x3d:
    iVar5 = func_0x82ed0cc8();
    if ((iVar5 == 0) || (DAT_83574a14 == (int *)0x0)) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x18);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x18,0);
    }
    uVar6 = 0x18;
    break;
  case 0x3e:
    iVar5 = func_0x82ed0d18();
    if ((iVar5 == 0) || (DAT_83574a14 == (int *)0x0)) goto switchD_82b6bd14_caseD_6;
    uVar1 = *(uint *)(DAT_83574a08 + 0x2dc);
    if (uVar1 == 0) {
      uVar6 = 0x19;
    }
    else if (uVar1 == 1) {
      uVar6 = 0x1a;
    }
    else {
      if (2 < uVar1) goto switchD_82b6bd14_caseD_6;
      uVar6 = 0x1b;
    }
    break;
  case 0x3f:
    iVar5 = func_0x82ed0cc8();
    if ((iVar5 == 0) || (DAT_83574a14 == (int *)0x0)) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x1d);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x1d,0);
    }
    uVar6 = 0x1d;
    break;
  case 0x40:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6bd14_caseD_6;
    func_0x82b6a4f0(uVar3 - 0x460);
    FUN_82efca20(uVar3 - 0x454,0,0x200);
    FUN_82efca20(uVar3 - 0x254,0,0x200);
    iVar5 = (**(code **)(*piVar2 + 0x80))(piVar2,0x16);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x16,0);
    }
    param_5 = uVar3 - 0x460;
    uVar6 = 0x16;
    goto LAB_82b6dac4;
  case 0x41:
    if ((DAT_83574a14 == (int *)0x0) || (iVar5 = func_0x82eceae8(), iVar5 == 0))
    goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x4e);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x4e,0);
    }
    uVar6 = 0x4e;
    break;
  case 0x42:
    if ((DAT_83574a14 == (int *)0x0) || (iVar5 = func_0x82eceae8(), iVar5 == 0))
    goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x4f);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x4f,0);
    }
    iVar5 = func_0x82b44070(piVar4);
    if (iVar5 == 0) goto switchD_82b6bd14_caseD_6;
    func_0x82b44100(piVar4);
    param_5 = uVar3 - 0x10d0;
    uVar6 = 0x4f;
    iVar5 = *DAT_83574a14;
    goto LAB_82b6dac8;
  case 0x43:
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x29);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x29,0);
    }
    (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x29,uVar3 - 0x11c0);
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x28);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x28,0);
    }
    (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x28,uVar3 - 0x11c0);
    iVar5 = func_0x82eda5e0(0xffffffff83574900);
    if ((iVar5 == 0) &&
       (((iVar5 = func_0x82eda3a0(0xffffffff83574900), iVar5 == 0 || (DAT_8335d4a0 == 0)) ||
        (*(int *)(DAT_8335d4a0 + 0x50) != 5)))) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x2a);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x2a,0);
    }
    (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x2a,uVar3 - 0x11c0);
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x2b);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x2b,0);
    }
    param_5 = uVar3 - 0x11c0;
    uVar6 = 0x2b;
    goto LAB_82b6dac4;
  case 0x44:
    iVar5 = func_0x82ed10a0();
    if (iVar5 == 0) goto switchD_82b6bd14_caseD_6;
    iVar5 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x66);
    if (iVar5 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x66,0);
    }
    uVar6 = 0x66;
  }
  param_5 = 0;
LAB_82b6dac4:
  iVar5 = *DAT_83574a14;
LAB_82b6dac8:
  pcVar7 = *(code **)(iVar5 + 0x88);
LAB_82b6dad0:
  (*pcVar7)(DAT_83574a14,uVar6,param_5);
switchD_82b6bd14_caseD_6:
  *(undefined4 *)((int)((param_2 + 0xeacU & 0xffffffff) << 2) + (int)piVar4) = 1;
  return;
}

