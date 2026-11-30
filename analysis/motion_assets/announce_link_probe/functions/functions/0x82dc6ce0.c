// rea decompile_all
// name: FUN_82dc6ce0
// address: 0x82dc6ce0
// body: available
// range: 0x82dc6ce0-0x82dc7133 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecaaa4e8694ea57a98206ed048a41dbccde00aaf02aadf105f92f0b2b1e4e7ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/announce_link_probe/seeds.tsv (sha256 ae3487d53ddb3222ecabfe65a6f3580085ae03a7d981c3a1663399067f810ab2: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82dc6ce0(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  float fVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  int iVar7;
  char cVar10;
  int iVar8;
  undefined8 uVar6;
  int iVar9;
  int *piVar11;
  double dVar12;
  double dVar13;
  
  iVar7 = FUN_82efc8f4();
  FUN_82efcac0(iVar7,param_3,0x50);
  cVar10 = func_0x82b6f5d8(iVar7);
  iVar5 = (int)param_2;
  if (((cVar10 != '\0') && (iVar8 = func_0x822c2840(*(undefined4 *)(iVar5 + 4)), iVar8 != 0)) &&
     (*(short *)(iVar8 + 8) == 0x1f5)) {
    iVar8 = func_0x82dc0c88(param_2,*(undefined4 *)(iVar5 + 4));
    if (iVar8 == 0) {
      uVar6 = func_0x82ec55c0(param_2);
      iVar8 = func_0x82dc0c88(param_2,uVar6);
      if (iVar8 != 0) goto LAB_82dc6d64;
    }
    else {
LAB_82dc6d64:
      iVar8 = func_0x82dc43b0(param_2,*(undefined4 *)(iVar5 + 4));
      if (iVar8 != 0) {
        uVar6 = func_0x82ec55c0(param_2);
        iVar8 = func_0x82dc43b0(param_2,uVar6);
        if (iVar8 != 0) goto LAB_82dc6da8;
      }
    }
    FUN_82efcac0(iVar7,(ulonglong)*(uint *)(iVar5 + 4) + 0x6130,0x50);
  }
LAB_82dc6da8:
  piVar2 = *(int **)(iVar5 + 4);
  piVar11 = piVar2 + 0xefc;
  iVar8 = (**(code **)(*piVar2 + 0xbc))();
  if ((iVar8 < 0) || (9 < iVar8)) {
    iVar8 = 0;
  }
  else {
    iVar8 = *(int *)((iVar8 + 0x5f) * 4 + DAT_83574a08);
  }
  if (((piVar2[0xefe] == 0) &&
      (iVar9 = func_0x822c1278(*(undefined4 *)(iVar5 + 4),iVar7), iVar9 != 0)) &&
     ((*(short *)(iVar9 + 8) == 0x1f5 &&
      (((iVar9 = func_0x82dc0e28(param_2,*(undefined4 *)(iVar5 + 4),0), iVar9 != 0 &&
        (iVar9 = func_0x82dc0ef8(param_2,*(undefined4 *)(iVar5 + 4),0), iVar9 == 0)) &&
       (*(int *)(*(int *)(iVar5 + 4) + 0x5e1c) == 0)))))) {
    piVar3 = *(int **)(*(int *)(iVar5 + 4) + 0x6f14);
    dVar12 = (double)(**(code **)(*piVar3 + 0x34))(piVar3,0xf3);
    if ((double)(float)piVar3[0xc] < dVar12) {
      iVar9 = func_0x82dc4598(param_2,*(undefined4 *)(iVar5 + 4));
      if (iVar9 == 0) {
        iVar9 = func_0x82dc44a8(param_2,*(undefined4 *)(iVar5 + 4));
        if (iVar9 == 0) {
          fVar1 = 30.0;
        }
        else {
          fVar1 = (float)(longlong)DAT_8333a404;
        }
      }
      else {
        fVar1 = (float)(longlong)DAT_8333a400;
      }
      piVar2[0xefe] = 1;
      piVar2[0xeff] = piVar3[0xc];
      piVar2[0xf00] = (int)((float)piVar3[0xc] + fVar1);
      func_0x82c5f870(*(undefined4 *)(iVar5 + 4),0xf3,piVar3,(int)(float)piVar3[0xc],0);
    }
  }
  iVar9 = func_0x82dc00f8(*(undefined4 *)(iVar5 + 4));
  if (iVar9 == 0) {
    func_0x82ec55c0(param_2);
    iVar9 = func_0x82dc00f8();
    if (iVar9 == 0) {
      if (*piVar11 != 0) {
        if ((float)piVar2[0xefd] <= 0.0) {
          piVar2[0xefd] = 0;
          *piVar11 = 0;
        }
        else {
          fVar1 = -(DAT_833c80f0 * DAT_8333a044 - (float)piVar2[0xefd]);
          piVar2[0xefd] = (int)fVar1;
          if (fVar1 <= 0.0) {
            func_0x82ec55c0(param_2);
            func_0x82c8c030();
          }
        }
      }
      goto LAB_82dc70e0;
    }
  }
  cVar10 = func_0x82904660(iVar7);
  if (((cVar10 != '\0') &&
      ((iVar9 = func_0x822c1278(*(undefined4 *)(iVar5 + 4),iVar7), iVar9 == 0 ||
       (*(short *)(iVar9 + 8) != 500)))) && ((*piVar11 == 0 || (*(int *)(iVar8 + 0x3bf0) == 0)))) {
    piVar3 = *(int **)(*(int *)(iVar5 + 4) + 0x6ee4);
    iVar9 = func_0x82ec55c0(param_2);
    piVar4 = *(int **)(iVar9 + 0x6ee4);
    if ((piVar3[0x9f] == -1) && (piVar4[0x9f] == -1)) {
      dVar12 = (double)(**(code **)(*piVar3 + 0x34))(piVar3,0xf4);
      dVar13 = (double)(**(code **)(*piVar4 + 0x34))(piVar4,0xf4);
      if (dVar12 <= dVar13) {
        if (dVar12 < dVar13) {
          fVar1 = (float)piVar4[0xc];
          *piVar11 = 1;
          piVar2[0xefd] = (int)(float)(dVar13 - (double)fVar1);
        }
      }
      else {
        fVar1 = (float)piVar3[0xc];
        *(undefined4 *)(iVar8 + 0x3bf0) = 1;
        *(float *)(iVar8 + 0x3bf4) = (float)(dVar12 - (double)fVar1);
      }
      func_0x82dc01b0(*(undefined4 *)(iVar5 + 4));
      func_0x82ec55c0(param_2);
      func_0x82dc01b0();
      iVar8 = func_0x822c1278(*(undefined4 *)(iVar5 + 4),iVar7);
      if ((iVar8 != 0) && (*(short *)(iVar8 + 8) == 0x1f5)) {
        *(undefined4 *)(iVar7 + 4) = 0;
        *(undefined4 *)(iVar7 + 0xc) = 0xffffffff;
      }
    }
  }
LAB_82dc70e0:
  if ((*(int *)(*(int *)(iVar5 + 4) + 0x3c08) == 1) &&
     (iVar8 = func_0x82dc62f8(*(int *)(iVar5 + 4),7,0,1), iVar8 == 0)) {
    iVar5 = *(int *)(iVar5 + 4);
    *(undefined4 *)(iVar5 + 0x3c04) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0x3c08) = 0;
  }
  return iVar7;
}

