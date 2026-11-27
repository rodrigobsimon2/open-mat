// rea decompile_all
// name: FUN_82dc8190
// address: 0x82dc8190
// body: available
// range: 0x82dc8190-0x82dc882f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 529f524722dbab06ec36f21c643d05da7dbcbef2cc9c2b2c4bd9883fe7aa10e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_pending_writers_probe/seeds.tsv (sha256 559ba5c3030904fb7ac322df8819dddad5ffa6987ae2acfcf49e7efa7b66c325: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte FUN_82dc8190(undefined8 param_1,longlong param_2)

{
  short sVar1;
  bool bVar2;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar3;
  char cVar8;
  byte bVar9;
  undefined4 uVar10;
  double dVar11;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  float local_130;
  undefined4 local_12c;
  undefined4 local_128;
  float local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined1 auStack_f0 [80];
  undefined1 auStack_a0 [8];
  int local_98;
  
  iVar4 = FUN_82efc8fc();
  iVar5 = func_0x822c2840(*(undefined4 *)(iVar4 + 4));
  if ((iVar5 == 0) ||
     ((((sVar1 = *(short *)(iVar5 + 8), sVar1 != 500 && (sVar1 != 0x1f5)) && (sVar1 != 0x200)) &&
      ((sVar1 != 0x1ff && (sVar1 != 0x207)))))) {
    bVar9 = 0;
  }
  else {
    bVar9 = 1;
  }
  if (*(int *)(*(int *)(*(int *)(iVar4 + 4) + 0x6ee4) + 0xbc0) != 0) {
    bVar9 = 1;
  }
  bVar2 = false;
  iVar6 = func_0x82ba4c68();
  if (((iVar6 != 0) &&
      (iVar7 = func_0x822c1278(*(undefined4 *)(iVar4 + 4),iVar6 + 0x330), iVar7 != 0)) &&
     ((iVar7 = func_0x82b95e80(), iVar7 != 0 &&
      (((*(int *)(iVar6 + 0x588) == 0 && (*(int *)(iVar6 + 0x580) == 0)) &&
       (*(int *)(iVar6 + 0x57c) == 0)))))) {
    bVar2 = true;
  }
  iVar6 = func_0x82b9ed88(*(undefined4 *)(iVar4 + 4),10,1,1);
  dVar11 = 0.0;
  if ((((iVar6 != 0) && (iVar6 = func_0x82b8f880(*(undefined4 *)(iVar4 + 4),10), iVar6 != 0)) &&
      (*(short *)(iVar6 + 8) == 0x20c)) || (bVar2)) {
    local_130 = (float)dVar11;
    local_124 = (float)dVar11;
    local_140 = 0xffffffff;
    local_13c = 2;
    local_138 = 0;
    local_11c = 1;
    local_134 = 0xffffffff;
    local_12c = 0;
    local_128 = 0;
    local_120 = 8;
    local_118 = 0;
    local_114 = 0xffffffff;
    local_110 = 0;
    local_10c = 0;
    local_108 = 0;
    local_104 = 0xffffffff;
    local_100 = 0xffffffff;
    local_fc = 0xffffffff;
    local_f8 = 0;
    local_f4 = 0;
    func_0x82baa020(dVar11,*(undefined4 *)(iVar4 + 4),&local_140,8,0xffffffffffffffff,0,0,4);
    bVar9 = 0;
  }
  iVar6 = func_0x82dbfe98(*(undefined4 *)(iVar4 + 4));
  if (((((iVar6 != 0) ||
        ((((iVar6 = *(int *)(iVar4 + 4), iVar6 != 0 && (iVar7 = func_0x822c2840(iVar6), iVar7 != 0))
          && ((*(short *)(iVar7 + 8) == 0x1fa &&
              (((FUN_82efcac0(auStack_a0,(ulonglong)*(uint *)(iVar6 + 0x6ee4) + 0x330,0x50),
                local_98 == 0 || (local_98 == 1)) || (local_98 == 2)))))) ||
         (iVar6 = func_0x82dc2090(*(undefined4 *)(iVar4 + 4),0), iVar6 != 0)))) ||
       (((*(int *)(iVar4 + 4) != 0 && (iVar6 = func_0x822c2840(), iVar6 != 0)) &&
        ((sVar1 = *(short *)(iVar6 + 8), sVar1 == 0x201 || ((sVar1 == 0x209 || (sVar1 == 0x202))))))
       )) || ((iVar5 != 0 && (*(short *)(iVar5 + 8) == 0x20e)))) &&
     ((iVar6 = *(int *)(*(int *)(iVar4 + 4) + 0x6ee4), *(int *)(iVar6 + 0x580) != 0 ||
      (*(int *)(iVar6 + 0x57c) != 0)))) {
    bVar9 = 1;
  }
  iVar6 = func_0x82ba4bd8(*(undefined4 *)(iVar4 + 4));
  if ((iVar6 != 0) &&
     ((bVar9 = -(param_2 != 1) & bVar9, *(int *)(iVar6 + 0x580) != 0 ||
      (*(int *)(iVar6 + 0x57c) != 0)))) {
    bVar9 = 1;
  }
  if ((((*(int *)(*(int *)(iVar4 + 4) + 0x6c38) != 0) && (iVar5 != 0)) &&
      (*(short *)(iVar5 + 8) == 0x200)) &&
     ((((*(short *)(iVar5 + 4) == 500 &&
        (iVar6 = func_0x82b9a478(*(int *)(iVar4 + 4),0), iVar6 == 0)) ||
       ((*(short *)(iVar5 + 4) != 500 &&
        (iVar5 = func_0x82b9a478(*(undefined4 *)(iVar4 + 4),0), iVar5 != 0)))) &&
      ((iVar5 = *(int *)(*(int *)(iVar4 + 4) + 0x6ee4), *(int *)(iVar5 + 0x580) == 0 &&
       (*(int *)(iVar5 + 0x57c) == 0)))))) {
    bVar9 = -(param_2 != 1) & bVar9;
  }
  uVar3 = func_0x82b98d40(*(undefined4 *)(iVar4 + 4),10);
  FUN_82efcac0(auStack_f0,uVar3,0x50);
  cVar8 = func_0x82904660(auStack_f0);
  if (((cVar8 != '\0') &&
      (iVar5 = func_0x822c1278(*(undefined4 *)(iVar4 + 4),auStack_f0), iVar5 != 0)) &&
     ((*(short *)(iVar5 + 8) == 0x1fc || (*(short *)(iVar5 + 8) == 0x1fd)))) {
    bVar9 = -(param_2 != 1) & bVar9;
    iVar5 = func_0x82e98120(iVar4,10);
    if (iVar5 != 0) {
      bVar9 = 1;
    }
  }
  iVar5 = *(int *)(iVar4 + 4);
  if (*(int *)(iVar5 + 0x5658) == 3) {
    uVar3 = func_0x82b9c7e8(iVar5,iVar5 + 0x5654);
    iVar5 = func_0x82b97330(iVar5,uVar3);
  }
  else {
    uVar3 = func_0x82b994e8();
    iVar5 = func_0x82b99578(iVar5,uVar3);
  }
  iVar6 = (**(code **)(**(int **)(iVar4 + 4) + 0xbc))();
  if ((iVar6 < 0) || (9 < iVar6)) {
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar7 = (**(code **)(**(int **)(iVar4 + 4) + 0xbc))();
  if ((iVar7 < 0) || (9 < iVar7)) {
    uVar10 = 0;
  }
  else {
    uVar10 = *(undefined4 *)((iVar7 + 0x5f) * 4 + DAT_83574a08);
  }
  if (*(int *)(iVar6 + 0x5658) == 3) {
    uVar3 = func_0x82b9c7e8(uVar10,iVar6 + 0x5654);
    iVar6 = func_0x82b97330(uVar10,uVar3);
  }
  else {
    uVar3 = func_0x82b994e8();
    iVar6 = func_0x82b99578(uVar10,uVar3);
  }
  iVar7 = func_0x82dc1fc0(*(undefined4 *)(iVar4 + 4));
  if (((((iVar7 == 0) && ((iVar5 == 0 || (*(short *)(iVar5 + 8) != 0x206)))) &&
       ((iVar6 == 0 || (*(short *)(iVar6 + 8) != 0x206)))) &&
      (((iVar7 = func_0x82dc5ef8(*(undefined4 *)(iVar4 + 4)), iVar7 == 0 &&
        ((iVar5 == 0 || (*(short *)(iVar5 + 8) != 0x1fa)))) &&
       ((iVar6 == 0 || (*(short *)(iVar6 + 8) != 0x1fa)))))) &&
     (((((iVar7 = func_0x82dc2090(*(undefined4 *)(iVar4 + 4),1), iVar7 == 0 &&
         ((iVar5 == 0 || (*(short *)(iVar5 + 8) != 0x203)))) &&
        ((iVar6 == 0 || (*(short *)(iVar6 + 8) != 0x203)))) &&
       (((((iVar5 == 0 || (*(short *)(iVar5 + 8) != 0x204)) &&
          ((iVar6 == 0 || (*(short *)(iVar6 + 8) != 0x204)))) &&
         (iVar7 = func_0x82dc2138(*(undefined4 *)(iVar4 + 4),1), iVar7 == 0)) &&
        ((iVar5 == 0 ||
         (((sVar1 = *(short *)(iVar5 + 8), sVar1 != 0x201 && (sVar1 != 0x209)) && (sVar1 != 0x202)))
         ))))) &&
      ((iVar6 == 0 ||
       (((sVar1 = *(short *)(iVar6 + 8), sVar1 != 0x201 && (sVar1 != 0x209)) && (sVar1 != 0x202)))))
      ))) {
    if ((((int)param_2 == 0) && (iVar5 = func_0x82ba4bd8(*(undefined4 *)(iVar4 + 4)), iVar5 != 0))
       && ((*(int *)(iVar5 + 0x580) == 0 &&
           ((*(int *)(iVar5 + 0x57c) == 0 && (*(int *)(iVar5 + 0x88) == 0)))))) {
      func_0x82baa568(*(undefined4 *)(iVar4 + 4),0xb,0);
      return 0;
    }
    iVar4 = func_0x82ec55c0(iVar4);
    if ((double)*(float *)(iVar4 + 0x3bf4) <= dVar11) {
      return bVar9;
    }
  }
  return 0;
}

