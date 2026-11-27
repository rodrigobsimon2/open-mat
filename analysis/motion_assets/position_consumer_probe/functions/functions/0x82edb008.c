// rea decompile_all
// name: FUN_82edb008
// address: 0x82edb008
// body: available
// range: 0x82edb008-0x82edb577 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 9415767a20e9e73bb6e4e09125494ea92571c60cad617515901528904eec86bb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/position_consumer_probe/seeds.tsv (sha256 5faa5871d3c778d89d0bd42238f3e09d6e13a061cebe4a10963603d1dbcfefdb: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

undefined8
FUN_82edb008(undefined8 param_1,char *param_2,int param_3,longlong param_4,ulonglong param_5)

{
  bool bVar1;
  int *piVar2;
  int iVar4;
  undefined8 uVar3;
  int iVar5;
  int iVar6;
  short sVar9;
  int iVar7;
  uint uVar8;
  char cVar10;
  
  iVar4 = FUN_82efc8f8();
  uVar3 = FUN_82edafa0();
  if ((int)uVar3 == 0) {
    return uVar3;
  }
  iVar7 = (int)param_5;
  piVar2 = (int *)param_4;
  if (((*param_2 == 'A') && (param_2[1] == '0')) && (param_2[2] == '0')) {
    if ((((param_5 & 0xffffffff) != 0) && (*(short *)(iVar7 + 10) == 400)) &&
       (iVar5 = func_0x82b9a478(param_4,0), iVar5 != 0)) {
      *param_2 = 'N';
    }
    if (((piVar2[0x1b24] != 0) && (param_4 != -0x6c94)) && (*(short *)((int)piVar2 + 0x6c96) == 5))
    {
      *param_2 = 'N';
    }
  }
  if ((((((*param_2 == 'N') && (param_2[1] == '0')) && (param_2[2] == '0')) &&
       (((piVar2[0xf45] != 0 || (iVar5 = func_0x82c5d5b8(param_4), iVar5 != 0)) ||
        ((((param_3 != 4 && ((param_3 != 0xb && (param_3 != 0xc)))) && (param_3 != 0xd)) &&
         (param_3 != 0xe)))))) &&
      (((iVar5 = (**(code **)(*piVar2 + 0xbc))(param_4), -1 < iVar5 && (iVar5 < 10)) &&
       (iVar5 = *(int *)((iVar5 + 0x5f) * 4 + DAT_83574a08), iVar5 != 0)))) &&
     (((*(int *)(iVar5 + 0x3d14) != 0 || (iVar6 = func_0x82c5d5b8(iVar5), iVar6 != 0)) ||
      (((sVar9 = func_0x82c5d490(iVar5), sVar9 != 4 && ((sVar9 != 0xb && (sVar9 != 0xc)))) &&
       ((sVar9 != 0xd && (sVar9 != 0xe)))))))) {
    *param_2 = 'A';
  }
  if (((*param_2 == 'O') && (param_2[1] == '0')) && (param_2[2] == '0')) {
    *param_2 = 'A';
  }
  if (((*param_2 != 'A') || (param_2[1] != '0')) || (param_2[2] != '0')) {
    if (*param_2 != 'N') {
      return 1;
    }
    if (param_2[1] != '0') {
      return 1;
    }
    if (param_2[2] != '0') {
      return 1;
    }
    if (piVar2[0xe65] == 0) {
      if ((param_5 & 0xffffffff) == 0) {
        return 1;
      }
      if (*(short *)(iVar7 + 10) != 400) {
        return 1;
      }
    }
    iVar7 = (**(code **)(*piVar2 + 0xbc))(param_4);
    if (((iVar7 < 0) || (9 < iVar7)) ||
       ((iVar7 = *(int *)((iVar7 + 0x5f) * 4 + DAT_83574a08), iVar7 == 0 ||
        (iVar7 = func_0x82ba59a0(iVar7,1), iVar7 == 0)))) {
      if (*(int *)(iVar4 + 4) == 1) {
        uVar8 = func_0x82b96ab0(param_4);
        if (uVar8 == 0) goto LAB_82edb4fc;
        if (uVar8 != 1) {
          if (2 < uVar8) {
            return 1;
          }
          param_2[2] = '2';
          return 1;
        }
        goto LAB_82edb564;
      }
      if (piVar2[0xe6a] != 0) goto LAB_82edb3e0;
      bVar1 = piVar2[0xe66] == 1;
      if (piVar2[0xe66] == 0) goto LAB_82edb564;
    }
    else {
      if (piVar2[0xe6a] != 0) goto LAB_82edb3e0;
      if ((param_3 == 4) || (param_3 == 0xb)) goto LAB_82edb564;
      if (param_3 == 0xc) goto LAB_82edb4fc;
      bVar1 = param_3 == 0xd;
    }
    if (!bVar1) {
      return 1;
    }
    goto LAB_82edb4fc;
  }
  iVar5 = (**(code **)(*piVar2 + 0xbc))(param_4);
  if ((iVar5 < 0) || (9 < iVar5)) {
    iVar5 = 0;
  }
  else {
    iVar5 = *(int *)((iVar5 + 0x5f) * 4 + DAT_83574a08);
  }
  if ((piVar2[0xe65] == 0) && (((param_5 & 0xffffffff) == 0 || (*(short *)(iVar7 + 10) != 400)))) {
    if ((iVar5 != 0) && (iVar7 = func_0x82c5f678(iVar5), iVar7 != 0)) {
      if (piVar2[0xe6e] == 0) {
        if (piVar2[0xe67] == 0) {
          param_2[2] = '6';
          return 1;
        }
        if (piVar2[0xe67] == 1) {
          param_2[2] = '5';
          return 1;
        }
      }
      else {
        param_2[2] = '7';
      }
    }
    if (*(int *)(iVar4 + 4) != 1) {
      uVar8 = piVar2[0xe57];
      if (3 < uVar8) {
        return 1;
      }
      if (uVar8 == 1) goto LAB_82edb3e0;
      if (uVar8 == 2) goto LAB_82edb564;
      if (uVar8 != 0) goto LAB_82edb4fc;
      if ((iVar5 != 0) &&
         (uVar3 = func_0x82b9c8e0(iVar5,(ulonglong)*(uint *)(iVar5 + 0x6ee4) + 0x330),
         (int)uVar3 == 1)) {
        param_2[3] = '2';
        return uVar3;
      }
      goto LAB_82edb3a8;
    }
    uVar8 = piVar2[0xe59];
  }
  else {
    if (*(int *)(iVar4 + 4) == 1) {
      uVar8 = func_0x82b96ab0(param_4);
      if (uVar8 == 0) {
LAB_82edb348:
        cVar10 = '5';
        goto LAB_82edb354;
      }
      if (uVar8 == 1) {
LAB_82edb350:
        cVar10 = '6';
        goto LAB_82edb354;
      }
      if (uVar8 < 3) {
        cVar10 = '7';
        goto LAB_82edb354;
      }
    }
    else {
      if (piVar2[0xe6e] == 0) {
        if (piVar2[0xe67] == 0) goto LAB_82edb350;
        if (piVar2[0xe67] != 1) goto LAB_82edb358;
        goto LAB_82edb348;
      }
      cVar10 = '7';
LAB_82edb354:
      param_2[2] = cVar10;
    }
LAB_82edb358:
    if (iVar5 == 0) {
      return 1;
    }
    if ((*(int *)(iVar5 + 0x3d14) == 0) && (iVar7 = func_0x82c5d5b8(iVar5), iVar7 == 0)) {
      return 1;
    }
    if (*(int *)(iVar4 + 4) == 1) {
      uVar8 = piVar2[0xe59];
      if (3 < uVar8) {
        return 1;
      }
      if (uVar8 == 1) goto LAB_82edb3e0;
      if (uVar8 != 2) {
        if (uVar8 == 0) goto LAB_82edb3a8;
        goto LAB_82edb4fc;
      }
      goto LAB_82edb564;
    }
    uVar8 = piVar2[0xe57];
  }
  if (3 < uVar8) {
    return 1;
  }
  if (uVar8 == 0) {
LAB_82edb3a8:
    param_2[2] = '3';
    return 1;
  }
  if (uVar8 == 1) {
LAB_82edb3e0:
    param_2[2] = '2';
    return 1;
  }
  if (uVar8 != 2) {
LAB_82edb4fc:
    param_2[2] = '0';
    return 1;
  }
LAB_82edb564:
  param_2[2] = '1';
  return 1;
}

