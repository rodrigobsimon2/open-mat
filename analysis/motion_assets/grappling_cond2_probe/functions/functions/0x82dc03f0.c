// rea decompile_all
// name: FUN_82dc03f0
// address: 0x82dc03f0
// body: available
// range: 0x82dc03f0-0x82dc06f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cbd60f5649f6c469191a9c7a691f627da6f6edf8b02aabd95b37a8d1029af878
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_cond2_probe/seeds.tsv (sha256 cafb3306804a5b5dffa73176a84fba8dfe8f934fed8880337579cac6fc0a3131: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82dc03f0(undefined8 param_1,ulonglong param_2,ulonglong param_3,int param_4,int param_5,
                 undefined4 param_6,longlong param_7)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined8 uVar3;
  char cVar8;
  undefined2 uVar7;
  undefined8 *puVar9;
  int iVar10;
  int iVar11;
  double dVar12;
  undefined1 auStack_78 [120];
  
  iVar4 = FUN_82efc8f4();
  iVar5 = func_0x82b9a478(*(undefined4 *)(iVar4 + 4),0);
  if (iVar5 == 0) {
    iVar5 = *(int *)(iVar4 + 4);
  }
  else {
    iVar5 = func_0x82ec55c0(iVar4);
  }
  iVar6 = func_0x82b9a478(*(undefined4 *)(iVar4 + 4),0);
  if (iVar6 == 0) {
    iVar6 = func_0x82ec55c0(iVar4);
  }
  else {
    iVar6 = *(int *)(iVar4 + 4);
  }
  iVar10 = iVar4 + 0x184;
  if (*(int *)(iVar4 + 0x188) == 3) {
    uVar3 = func_0x82b9c7e8(iVar5,iVar10);
    iVar4 = func_0x82b97330(iVar5,uVar3);
  }
  else {
    uVar3 = func_0x82b994e8();
    iVar4 = func_0x82b99578(iVar5,uVar3);
  }
  dVar12 = 0.0;
  if (((iVar4 != 0) && (*(short *)(iVar4 + 8) == 0x1f5)) && (0.0 < *(float *)(iVar5 + 0x7300))) {
    *(int *)(iVar5 + 0x72f4) = param_4;
    *(undefined4 *)(iVar5 + 0x7304) = param_6;
    if (param_4 != 2) {
      *(int *)(iVar5 + 0x72fc) = param_4;
    }
    *(int *)(iVar6 + 0x72f4) = param_5;
    *(undefined4 *)(iVar6 + 0x7304) = param_6;
    if (param_5 != 2) {
      *(int *)(iVar6 + 0x72fc) = param_5;
    }
    param_2 = (ulonglong)*(uint *)(iVar5 + 0x72f0);
    param_3 = (ulonglong)*(uint *)(iVar6 + 0x72f0);
    FUN_82efcac0(param_7,iVar10,0x50);
    if (dVar12 < (double)*(float *)(iVar5 + 0x7300)) {
      *(float *)(iVar5 + 0x7300) =
           -(float)((double)fRam833c80f0 * (double)fRam8333a044 - (double)*(float *)(iVar5 + 0x7300)
                   );
    }
    goto LAB_82dc06c8;
  }
  FUN_82efcac0(auStack_78,param_7 + 0x38,0x18);
  puVar9 = (undefined8 *)param_7;
  cVar8 = func_0x82b7be60(iVar10,*puVar9,puVar9[1],puVar9[2],puVar9[3],puVar9[4],puVar9[5],puVar9[6]
                         );
  if (cVar8 == '\0') goto LAB_82dc06c8;
  FUN_82efcac0(iVar10,param_7,0x50);
  uVar2 = uRam83576fd8;
  iVar11 = 0xd;
  iVar4 = (int)param_3;
  iVar10 = (int)param_2;
  if (*(int *)(iVar5 + 0x7304) == 0) {
LAB_82dc05ec:
    if (*(int *)(iVar5 + 0x72f4) == 0) {
      if ((param_2 & 0xffffffff) < 4) {
        bVar1 = iVar10 != 0;
        if (param_2 == 1 && bVar1) {
          iVar11 = 3;
        }
        else if (param_2 == 2 && bVar1) {
          iVar11 = 1;
        }
        else if (bVar1) {
          iVar11 = 2;
        }
        else {
          iVar11 = 0;
        }
      }
    }
    else if ((*(int *)(iVar6 + 0x72f4) == 0) && ((param_3 & 0xffffffff) < 4)) {
      bVar1 = iVar4 != 0;
      if (param_3 == 1 && bVar1) {
        iVar11 = 7;
      }
      else if (param_3 == 2 && bVar1) {
        iVar11 = 5;
      }
      else if (bVar1) {
        iVar11 = 6;
      }
      else {
        iVar11 = 4;
      }
    }
  }
  else if (iVar10 == 0) {
    if (iVar4 == 0) {
      iVar11 = 8;
    }
    else {
      if (iVar4 != 2) goto LAB_82dc05ec;
      iVar11 = 9;
    }
  }
  else {
    if (iVar10 != 2) goto LAB_82dc05ec;
    if (iVar4 == 0) {
      iVar11 = 10;
    }
    else {
      if (iVar4 != 2) goto LAB_82dc05ec;
      iVar11 = 0xb;
    }
  }
  if (iVar11 != 0xd) {
    uVar7 = func_0x82c5d490(iVar5);
    iVar4 = func_0x82eddc18(uVar2,1,7,uVar7,iVar11,iVar5,0);
    dVar12 = (double)(longlong)iVar4;
  }
  *(float *)(iVar5 + 0x7300) = (float)dVar12;
LAB_82dc06c8:
  iVar4 = (int)param_2;
  *(int *)(iVar5 + 0x72f0) = iVar4;
  if (iVar4 != -1) {
    *(int *)(iVar5 + 0x72f8) = iVar4;
  }
  iVar4 = (int)param_3;
  *(int *)(iVar6 + 0x72f0) = iVar4;
  if (iVar4 != -1) {
    *(int *)(iVar6 + 0x72f8) = iVar4;
  }
  return;
}

