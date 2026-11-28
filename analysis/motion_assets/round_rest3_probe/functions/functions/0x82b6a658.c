// rea decompile_all
// name: FUN_82b6a658
// address: 0x82b6a658
// body: available
// range: 0x82b6a658-0x82b6a6f7 inclusive
// range: 0x82b6a80c-0x82b6b2bb inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b6a658(undefined8 param_1,longlong param_2,int param_3,ulonglong param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  char cVar5;
  int iVar4;
  undefined8 uVar6;
  undefined **ppuVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  longlong lVar10;
  undefined *local_80;
  undefined4 local_7c;
  int local_78;
  undefined *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined *local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined *local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  
  iVar3 = FUN_82efc900();
  iVar2 = (int)((param_2 + 0xeacU & 0x3fffffff) << 2);
  uVar1 = *(uint *)(iVar2 + iVar3);
  if ((uVar1 & 1) == 0) {
    return;
  }
  if ((uVar1 & 8) != 0) {
    return;
  }
  if (param_3 == 0) {
    if ((uVar1 & 6) != 0) {
      return;
    }
    uVar8 = 2;
  }
  else {
    if ((uVar1 & 4) != 0) {
      return;
    }
    uVar8 = 6;
  }
  local_7c = 0;
  local_80 = &DAT_8200ef10;
  local_78 = 0;
  iVar4 = (int)param_2;
  switch(iVar4) {
  case 0:
    if ((DAT_83574a14 == (int *)0x0) ||
       ((**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,6,0), DAT_83574a14 == (int *)0x0))
    goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0xb;
    break;
  case 1:
    if ((DAT_83574a14 == (int *)0x0) ||
       ((**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,0xc,0), DAT_83574a14 == (int *)0x0))
    goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0xd;
    break;
  case 2:
    if ((DAT_83574a14 == (int *)0x0) ||
       ((**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,0xc,0), DAT_83574a14 == (int *)0x0))
    goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0xe;
    break;
  default:
    goto switchD_82b6a6f4_caseD_3;
  case 4:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x15;
    break;
  case 5:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x14;
    break;
  case 7:
  case 8:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x13;
    break;
  case 9:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x2d;
    break;
  case 0xb:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x2c;
    break;
  case 0xc:
  case 0xd:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x2e;
    break;
  case 0xe:
    local_7c = 1;
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    ppuVar7 = &local_80;
    uVar6 = 0x11;
    local_78 = param_3;
    goto LAB_82b6b2a0;
  case 0xf:
    iVar4 = func_0x82b6a5c8();
    if (iVar4 == 0) goto switchD_82b6a6f4_caseD_3;
    iVar4 = func_0x82ed0cc8();
    if (iVar4 == 0) {
      local_5c = 0;
      local_58 = 0;
      local_54 = 1;
      local_60 = &DAT_82134fbc;
      if (DAT_83574a14 != (int *)0x0) {
        (**(code **)(*DAT_83574a14 + 0xa4))(DAT_83574a14,0x11,&local_60);
        *(undefined4 *)(iVar2 + iVar3) = uVar8;
        return;
      }
      goto switchD_82b6a6f4_caseD_3;
    }
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x1c;
    break;
  case 0x10:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x2f;
    break;
  case 0x11:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x43;
    break;
  case 0x12:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x45;
    break;
  case 0x13:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x32;
    break;
  case 0x14:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x33;
    break;
  case 0x15:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x35;
    break;
  case 0x17:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x44;
    break;
  case 0x18:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x3d;
    break;
  case 0x19:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x30;
    break;
  case 0x1c:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x38;
    break;
  case 0x1d:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x39;
    break;
  case 0x1e:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x3a;
    break;
  case 0x1f:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x3b;
    break;
  case 0x20:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x3c;
    break;
  case 0x21:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x4a;
    break;
  case 0x22:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x4b;
    break;
  case 0x23:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x34;
    break;
  case 0x24:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x3e;
    break;
  case 0x25:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x46;
    break;
  case 0x26:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x52;
    break;
  case 0x27:
    if (DAT_83574a14 != (int *)0x0) {
      (**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,0x53,0);
      func_0x82c6e7b8(1);
      *(undefined4 *)(iVar2 + iVar3) = uVar8;
      return;
    }
    goto switchD_82b6a6f4_caseD_3;
  case 0x28:
    if (((DAT_83574a00 == 0) || (cVar5 = func_0x82ee8980(), cVar5 != '\a')) ||
       ((DAT_83574a14 == (int *)0x0 ||
        ((iVar4 = (**(code **)(*DAT_83574a14 + 0x90))(DAT_83574a14,0x54), iVar4 != 0 ||
         (DAT_83574a14 == (int *)0x0)))))) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x54;
    break;
  case 0x29:
    if ((((DAT_83574a00 == 0) || (cVar5 = func_0x82ee8980(), cVar5 != '\t')) || (DAT_83574a08 == 0))
       || ((iVar4 = func_0x82b44070(), iVar4 == 0 || (DAT_83574a14 == (int *)0x0))))
    goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x55;
    break;
  case 0x2a:
    iVar4 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x56);
    if ((iVar4 == 0) || (iVar4 = (**(code **)(*DAT_83574a14 + 0xac))(DAT_83574a14,0x56), iVar4 == 0)
       ) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x56;
    break;
  case 0x2b:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 7;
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
    if (iVar4 == 0x2d) {
      uVar6 = 0x60;
    }
    else if (iVar4 == 0x2e) {
      uVar6 = 0x61;
    }
    else if (iVar4 == 0x2f) {
      uVar6 = 0x5a;
    }
    else if (iVar4 == 0x30) {
      uVar6 = 8;
    }
    else if (iVar4 == 0x31) {
      uVar6 = 0x5b;
    }
    else if (iVar4 == 0x32) {
      uVar6 = 9;
    }
    else if (iVar4 == 0x33) {
      uVar6 = 0x5c;
    }
    else if (iVar4 == 0x34) {
      uVar6 = 10;
    }
    else if (iVar4 == 0x35) {
      uVar6 = 0x62;
    }
    else if (iVar4 == 0x36) {
      uVar6 = 99;
    }
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    break;
  case 0x37:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x67;
    break;
  case 0x38:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 100;
    break;
  case 0x39:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x65;
    break;
  case 0x3a:
    if (DAT_83574a14 != (int *)0x0) {
      (**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,0x4c,0);
      (**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,0x4d,0);
      *(undefined4 *)(iVar2 + iVar3) = uVar8;
      return;
    }
    goto switchD_82b6a6f4_caseD_3;
  case 0x3b:
    if (DAT_83574a14 != (int *)0x0) {
      uVar9 = 0;
      if ((param_4 & 0xffffffff) != 0) {
        uVar9 = *(undefined4 *)param_4;
      }
      iVar4 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x4c);
      if (iVar4 != 0) {
        local_6c = 0;
        local_68 = 0;
        local_70 = &DAT_82134fbc;
        local_64 = uVar9;
        (**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,0x4c,&local_70);
        local_70 = &DAT_82001168;
      }
      iVar4 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x4d);
      if (iVar4 != 0) {
        local_4c = 0;
        local_48 = 0;
        local_50 = &DAT_82134fbc;
        local_44 = uVar9;
        (**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,0x4d,&local_50);
        *(undefined4 *)(iVar2 + iVar3) = uVar8;
        return;
      }
    }
    goto switchD_82b6a6f4_caseD_3;
  case 0x3c:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x17;
    break;
  case 0x3d:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x18;
    break;
  case 0x3e:
    if ((DAT_83574a14 != (int *)0x0) && (iVar4 = func_0x82ed0d18(), iVar4 != 0)) {
      lVar10 = 0x19;
      do {
        iVar4 = (**(code **)(*DAT_83574a14 + 0xac))(DAT_83574a14,lVar10);
        if (iVar4 != 0) {
          local_78 = param_3;
          (**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,lVar10,&local_80);
        }
        lVar10 = lVar10 + 1;
      } while ((int)lVar10 < 0x1c);
      *(undefined4 *)(iVar2 + iVar3) = uVar8;
      return;
    }
    goto switchD_82b6a6f4_caseD_3;
  case 0x3f:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x1d;
    break;
  case 0x40:
    if (DAT_83574a14 == (int *)0x0) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x16;
    break;
  case 0x41:
    iVar4 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x4e);
    if ((iVar4 == 0) || (iVar4 = (**(code **)(*DAT_83574a14 + 0xac))(DAT_83574a14,0x4e), iVar4 == 0)
       ) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x4e;
    break;
  case 0x42:
    iVar4 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x4f);
    if ((iVar4 == 0) || (iVar4 = (**(code **)(*DAT_83574a14 + 0xac))(DAT_83574a14,0x4f), iVar4 == 0)
       ) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x4f;
    break;
  case 0x43:
    iVar4 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x29);
    if ((iVar4 != 0) && (iVar4 = (**(code **)(*DAT_83574a14 + 0xac))(DAT_83574a14,0x29), iVar4 != 0)
       ) {
      (**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,0x29,0);
    }
    iVar4 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x28);
    if ((iVar4 != 0) && (iVar4 = (**(code **)(*DAT_83574a14 + 0xac))(DAT_83574a14,0x28), iVar4 != 0)
       ) {
      (**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,0x28,0);
    }
    iVar4 = func_0x82eda5e0(0xffffffff83574900);
    if ((iVar4 == 0) &&
       (((iVar4 = func_0x82eda3a0(0xffffffff83574900), iVar4 == 0 || (DAT_8335d4a0 == 0)) ||
        (*(int *)(DAT_8335d4a0 + 0x50) != 5)))) goto switchD_82b6a6f4_caseD_3;
    iVar4 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x2a);
    if ((iVar4 != 0) && (iVar4 = (**(code **)(*DAT_83574a14 + 0xac))(DAT_83574a14,0x2a), iVar4 != 0)
       ) {
      (**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,0x2a,0);
    }
    iVar4 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x2b);
    if ((iVar4 == 0) || (iVar4 = (**(code **)(*DAT_83574a14 + 0xac))(DAT_83574a14,0x2b), iVar4 == 0)
       ) goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x2b;
    break;
  case 0x44:
    if ((DAT_83574a14 == (int *)0x0) ||
       (iVar4 = (**(code **)(*DAT_83574a14 + 0xac))(DAT_83574a14,0x66), iVar4 == 0))
    goto switchD_82b6a6f4_caseD_3;
    uVar6 = 0x66;
  }
  ppuVar7 = (undefined **)0x0;
LAB_82b6b2a0:
  (**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,uVar6,ppuVar7);
switchD_82b6a6f4_caseD_3:
  *(undefined4 *)(iVar2 + iVar3) = uVar8;
  return;
}

