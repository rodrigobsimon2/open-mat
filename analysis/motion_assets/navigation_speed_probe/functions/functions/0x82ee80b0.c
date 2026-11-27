// rea decompile_all
// name: FUN_82ee80b0
// address: 0x82ee80b0
// body: available
// range: 0x82ee80b0-0x82ee8357 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 893e05a8581a716b453999ced2a638ca85e53d088ad53a94a10ece86669627fb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_speed_probe/seeds.tsv (sha256 d180b19869e6416da443554713b42af8b6a418e29bd5567652ac591b7ac804df: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82ee80b0(undefined8 param_1,int param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  undefined2 uVar4;
  bool bVar5;
  longlong lVar6;
  double dVar7;
  undefined4 local_90 [4];
  int local_80 [2];
  int local_78;
  
  piVar2 = (int *)FUN_82efc908();
  iVar3 = func_0x82b8f880(piVar2,8);
  dVar7 = 1.0;
  if ((param_3 == 0) || (bVar5 = false, param_4 == 0)) {
    bVar5 = true;
  }
  if (iVar3 == 0) {
    return 1.0;
  }
  if ((*(short *)(iVar3 + 8) != 0x51e) && (*(short *)(iVar3 + 10) != 0x25b)) {
    return 1.0;
  }
  if (!bVar5) {
    return 1.0;
  }
  lVar6 = 0;
  if ((*(short *)(iVar3 + 8) == 0x51e) || (iVar3 = func_0x82b9a478(piVar2,0), iVar3 != 0)) {
    lVar6 = 2;
  }
  uVar1 = DAT_83576fd8;
  if (param_4 != 0) {
    lVar6 = lVar6 + 1;
  }
  uVar4 = func_0x82c5d490(piVar2);
  local_90[0] = 0;
  func_0x82edb008(DAT_83576fe8,local_90,uVar4,piVar2,0);
  iVar3 = func_0x82edaa48(uVar1,0xd,0x48,local_90,lVar6,0);
  if (iVar3 == 0) {
    return dVar7;
  }
  FUN_82efcac0(local_80,(ulonglong)(uint)piVar2[0x1bc3] + 0x330,0x50);
  iVar3 = (**(code **)(*piVar2 + 0x180))(piVar2);
  local_78 = local_78 / 10;
  if (iVar3 == 0) {
    if (((local_78 != 3) || (param_2 != 2)) && ((local_78 != 1 || (param_2 != 1)))) {
      if (local_80[0] == 0x61b4d) {
        if (param_2 != 2) {
          return dVar7;
        }
      }
      else {
        if (local_80[0] != 0x61b4c) {
          return dVar7;
        }
        if (param_2 != 1) {
          return dVar7;
        }
      }
      if (DAT_83574902 != '\x01') {
        if (DAT_83574902 == '\x02') {
          return (double)*(float *)(DAT_83576fd0[1] + 0x1d8);
        }
        goto LAB_82ee8338;
      }
      goto LAB_82ee8270;
    }
  }
  else if (((local_78 != 1) || (param_2 != 2)) && ((local_78 != 3 || (param_2 != 1)))) {
    if (local_80[0] == 0x61b4c) {
      if (param_2 != 2) {
        return dVar7;
      }
    }
    else {
      if (local_80[0] != 0x61b4d) {
        return dVar7;
      }
      if (param_2 != 1) {
        return dVar7;
      }
    }
  }
  if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
LAB_82ee8338:
    return (double)*(float *)(*DAT_83576fd0 + 0x1d8);
  }
LAB_82ee8270:
  return (double)*(float *)(DAT_83576fd0[1] + 0x1d8);
}

