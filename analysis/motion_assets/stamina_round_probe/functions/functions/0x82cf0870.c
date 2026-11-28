// rea decompile_all
// name: FUN_82cf0870
// address: 0x82cf0870
// body: available
// range: 0x82cf0870-0x82cf0aff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cf0870(undefined8 param_1,int param_2)

{
  float fVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined8 uVar5;
  undefined4 uVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  
  piVar3 = (int *)FUN_82efc904();
  uVar6 = 0x69;
  *(uint *)(*piVar3 + 0x3ae8) = *(uint *)(*piVar3 + 0x3ae8) & 0xfffffff7;
  func_0x82b6a658(*piVar3,0xe,1,0);
  *(uint *)(*piVar3 + 0x3b10) = *(uint *)(*piVar3 + 0x3b10) & 0xfffffff7;
  func_0x82b6a658(*piVar3,0x18,1,0);
  iVar4 = param_2;
  if (param_2 < 0) {
    iVar4 = *(int *)(*piVar3 + 0x3d10);
  }
  if ((iVar4 < 500) || (uVar5 = 1, 0x1fa < iVar4)) {
    uVar5 = 0;
  }
  func_0x82b6b558(*piVar3,0,uVar5);
  iVar4 = func_0x82ed07a8();
  if (iVar4 != 0) {
    *(uint *)(*piVar3 + 0x3d70) = *(uint *)(*piVar3 + 0x3d70) & 0x7fffffff;
    *(uint *)(*piVar3 + 0x3d70) = *(uint *)(*piVar3 + 0x3d70) & 0xefffffff;
  }
  func_0x82b7bb40(*piVar3);
  dVar10 = 0.0;
  if (param_2 < 0x1f9) {
    if (param_2 == 0x1f8) {
      uVar6 = 0x1f9;
    }
    else if (param_2 == 0x68) {
      FUN_82b7de60(*piVar3);
      if (*(int **)(*piVar3 + 0x3e28) != (int *)0x0) {
        (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x70))();
      }
      uVar6 = 0x69;
      if ((*(uint *)(DAT_83577434 + 0x80) & 0x1000) != 0) {
        func_0x82cef230(piVar3,(ulonglong)*(uint *)(*piVar3 + 0x2dc) - 1);
      }
    }
    else {
      if (param_2 == 0xcc) {
        uVar6 = 0xcd;
        if (piVar3[0x14] != 0) {
          iVar4 = *piVar3;
          *(undefined4 *)(iVar4 + 0x3d14) = 0;
          *(undefined4 *)(iVar4 + 0x3d10) = 0xd6;
        }
      }
      else {
        if (param_2 != 0x130) goto LAB_82cf0980;
        uVar6 = 0x131;
      }
      func_0x82cef470(piVar3);
    }
  }
  else if (param_2 == 0x2714) {
    uVar6 = 0x2715;
    iVar4 = 0x1a4;
    dVar11 = 1.0;
    do {
      iVar2 = *(int *)(iVar4 + *piVar3);
      if (iVar2 != 0) {
        dVar7 = (double)(float)(dVar11 - dVar11);
        *(float *)(iVar2 + 0x2df4) = (float)dVar11;
        *(float *)(iVar2 + 0x2df8) = (float)dVar11;
        dVar8 = dVar7;
        if (dVar7 < dVar10) {
          dVar8 = -dVar7;
        }
        dVar9 = (double)*(float *)(iVar2 + 0x2dfc);
        if (dVar9 <= dVar8) {
          if (dVar10 <= dVar7) {
            fVar1 = (float)(dVar9 * (double)(DAT_833c80f0 * DAT_8333a044) + dVar11);
          }
          else {
            fVar1 = -(float)(dVar9 * (double)(DAT_833c80f0 * DAT_8333a044) - dVar11);
          }
          *(float *)(iVar2 + 0x2df8) = fVar1;
        }
        else {
          *(float *)(iVar2 + 0x2df8) = (float)dVar11;
        }
        func_0x82b5d2b0(dVar11);
      }
      iVar4 = iVar4 + 4;
    } while (iVar4 < 0x1cc);
  }
  else if (param_2 == 0x2778) {
    uVar6 = 0x2779;
  }
LAB_82cf0980:
  iVar4 = *piVar3;
  *(float *)(iVar4 + 0x3d14) = (float)dVar10;
  *(undefined4 *)(iVar4 + 0x3d10) = uVar6;
  if (piVar3[1] != 0) {
    func_0x82cf1e88();
  }
  return 0;
}

