// rea decompile_all
// name: FUN_82dc9680
// address: 0x82dc9680
// body: available
// range: 0x82dc9680-0x82dc9bf3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 * FUN_82dc9680(undefined8 param_1,undefined8 param_2)

{
  int *piVar1;
  bool bVar2;
  bool bVar3;
  undefined8 *puVar7;
  int iVar8;
  longlong lVar4;
  longlong lVar5;
  undefined8 uVar6;
  char cVar10;
  undefined4 uVar9;
  ulonglong uVar11;
  undefined4 *puVar12;
  undefined8 uVar13;
  undefined1 auStack_220 [4];
  undefined4 local_21c;
  undefined1 auStack_218 [28];
  undefined4 local_1fc;
  undefined4 local_1f4;
  longlong local_1f0;
  undefined8 local_1e0;
  undefined8 local_1d8;
  undefined8 local_1d0;
  undefined8 local_1c8;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 local_1b0;
  undefined1 auStack_1a8 [24];
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188 [10];
  undefined1 auStack_160 [8];
  undefined4 local_158;
  undefined1 auStack_110 [80];
  undefined1 auStack_c0 [192];
  
  puVar7 = (undefined8 *)FUN_82efc8f4();
  *(undefined4 *)(puVar7 + 1) = 0;
  *(undefined4 *)puVar7 = 0xffffffff;
  uVar13 = 0;
  *(undefined4 *)(puVar7 + 2) = 0;
  *(undefined4 *)((int)puVar7 + 4) = 2;
  *(undefined4 *)((int)puVar7 + 0x1c) = 0;
  *(undefined4 *)((int)puVar7 + 0xc) = 0xffffffff;
  *(undefined4 *)((int)puVar7 + 0x14) = 0;
  *(undefined4 *)(puVar7 + 3) = 0;
  *(undefined4 *)(puVar7 + 4) = 8;
  bVar2 = false;
  *(undefined4 *)((int)puVar7 + 0x24) = 1;
  bVar3 = false;
  *(undefined4 *)(puVar7 + 5) = 0;
  *(undefined4 *)((int)puVar7 + 0x2c) = 0xffffffff;
  *(undefined4 *)(puVar7 + 6) = 0;
  *(undefined4 *)((int)puVar7 + 0x34) = 0;
  *(undefined4 *)(puVar7 + 7) = 0;
  *(undefined4 *)((int)puVar7 + 0x3c) = 0xffffffff;
  *(undefined4 *)(puVar7 + 8) = 0xffffffff;
  *(undefined4 *)((int)puVar7 + 0x44) = 0xffffffff;
  *(undefined4 *)(puVar7 + 9) = 0;
  *(undefined4 *)((int)puVar7 + 0x4c) = 0;
  piVar1 = (int *)param_2;
  iVar8 = (**(code **)(*(int *)piVar1[1] + 0xbc))();
  if ((iVar8 < 0) || (9 < iVar8)) {
    uVar9 = 0;
  }
  else {
    uVar9 = *(undefined4 *)((iVar8 + 0x5f) * 4 + DAT_83574a08);
  }
  lVar4 = FUN_82dcf808(piVar1[1],uVar9);
  uVar11 = lVar4 - 1;
  if ((uVar11 & 0xffffffff) < 4) {
    if ((int)uVar11 == 0) {
LAB_82dc97f8:
      bVar3 = true;
    }
    else {
      if ((lVar4 == 2) || (uVar11 == 2)) {
        lVar5 = func_0x82c8be48(piVar1[1]);
        if ((int)lVar4 == 2) {
          uVar6 = FUN_82e62378();
        }
        else {
          uVar6 = func_0x8293bb20(lVar5 + 0xc0);
        }
        (**(code **)(*piVar1 + 0x5c))(&local_1e0,param_2,uVar6,0);
        cVar10 = func_0x82b6f5d8(&local_1e0);
        if (cVar10 == '\0') {
          iVar8 = FUN_82b9f008(piVar1[1],10,&local_1e0,0,1);
          if (iVar8 == 0) {
            iVar8 = *piVar1;
            local_1fc = (undefined4)uVar6;
            local_1f4 = 0;
            FUN_82efcac0(auStack_220,&local_1b0,0x20);
            uVar6 = (**(code **)(iVar8 + 0x194))
                              (auStack_c0,param_2,local_1e0,local_1d8,local_1d0,local_1c8,local_1c0,
                               local_1b8);
            FUN_82dc7d20(auStack_110,param_2,uVar6,0);
            goto LAB_82dc985c;
          }
          goto LAB_82dc97f8;
        }
      }
      bVar2 = true;
    }
  }
LAB_82dc985c:
  iVar8 = FUN_82b8f880(piVar1[1],10);
  if ((iVar8 == 0) || (*(short *)(iVar8 + 10) != 0x1fb)) {
    iVar8 = func_0x82edbf90(DAT_83576fd0,0x3fb);
    local_1f0 = (longlong)iVar8;
    if ((float)local_1f0 <= *(float *)(piVar1[1] + 0x3094)) goto LAB_82dc98b8;
  }
  if (!bVar2) {
    if (!bVar3) {
      return puVar7;
    }
    FUN_82efcac0(puVar7,(ulonglong)*(uint *)(piVar1[1] + 0x6f14) + 0x330,0x50);
    *(undefined4 *)((int)puVar7 + 0x4c) = 1;
    *(undefined4 *)(puVar7 + 1) = 0;
    FUN_82c06cc0(uVar13,*(undefined4 *)(piVar1[1] + 0x6ecc),puVar7,7,0,0xffffffffffffffff,
                 0xffffffffffffffff);
    iVar8 = piVar1[1];
    FUN_82ec55c0(param_2);
    uVar9 = FUN_82ba5c28();
    iVar8 = func_0x82c8be48(iVar8);
    *(undefined4 *)(iVar8 + 0x68) = 0;
    *(undefined4 *)(iVar8 + 100) = uVar9;
    iVar8 = func_0x82c8be48(piVar1[1]);
    *(undefined4 *)(iVar8 + 0x18c) = 1;
    lVar4 = func_0x82c8be48(piVar1[1]);
    func_0x82e62060(lVar4 + 0x120);
    lVar4 = func_0x82c8be48(piVar1[1]);
    func_0x82e62310(lVar4 + 0xc0);
    iVar8 = func_0x82c8be48(piVar1[1]);
    *(undefined4 *)(iVar8 + 0x14c) = 1;
    func_0x82c8be48(piVar1[1]);
    FUN_82dd0cc8();
    FUN_82ec55c0(param_2);
    iVar8 = func_0x82c8be48();
    *(undefined4 *)(iVar8 + 0x18c) = 0;
    FUN_82ec55c0(param_2);
    lVar4 = func_0x82c8be48();
    func_0x82e62060(lVar4 + 0x120);
    FUN_82ec55c0(param_2);
    lVar4 = func_0x82c8be48();
    func_0x82e62310(lVar4 + 0xc0);
    FUN_82ec55c0(param_2);
    iVar8 = func_0x82c8be48();
    local_1f4 = 1;
    *(undefined4 *)(iVar8 + 0x14c) = 3;
    local_1fc = 0;
    FUN_82efcac0(auStack_218,puVar7 + 7,0x18);
    FUN_82dcf9e8(piVar1[1],*puVar7,puVar7[1],puVar7[2],puVar7[3],puVar7[4],puVar7[5],puVar7[6]);
    FUN_82efcac0(&local_1e0,puVar7,0x50);
    uVar13 = FUN_82ec55c0(param_2);
    FUN_82efcac0(auStack_218,auStack_1a8,0x18);
    local_1f4 = 1;
    local_1fc = 0;
    FUN_82dcfb20(uVar13,local_1e0,local_1d8,local_1d0,local_1c8,local_1c0,local_1b8,local_1b0);
    uVar13 = FUN_82ec55c0(param_2);
    iVar8 = FUN_82dc0e28(param_2,uVar13,1);
    if (iVar8 == 0) {
      uVar13 = FUN_82ec55c0(param_2);
      FUN_82dc0030(uVar13,1);
    }
    else {
      piVar1[0x78] = 1;
    }
    FUN_82dc0030(piVar1[1],1);
    iVar8 = FUN_82b9a478(piVar1[1],0);
    if (iVar8 != 0) {
      return puVar7;
    }
    piVar1[0x79] = 0;
    return puVar7;
  }
LAB_82dc98b8:
  iVar8 = piVar1[1];
  FUN_82efcac0(auStack_160,(ulonglong)*(uint *)(iVar8 + 0x6f14) + 0x330,0x50);
  iVar8 = FUN_82ba1240(iVar8,auStack_160,0x1e);
  if (iVar8 == 0) {
    FUN_82baa568(piVar1[1],10,0);
  }
  else {
    local_21c = 1;
    local_158 = 0x1e;
    FUN_82ba1b58(uVar13,0xbff0000000000000,0x4020000000000000,piVar1[1],auStack_160);
  }
  iVar8 = func_0x82c8be48(piVar1[1]);
  *(undefined4 *)(iVar8 + 0x18c) = 0;
  uVar13 = func_0x82c8be48(piVar1[1]);
  FUN_82dd2d48(uVar13,2);
  iVar8 = func_0x82c8be48(piVar1[1]);
  *(undefined4 *)(iVar8 + 0x14c) = 3;
  uVar11 = (ulonglong)(uint)piVar1[1];
  func_0x82c1cbc0(uVar11 + 0x5220);
  func_0x82c1cbc0(uVar11 + 0x524c);
  func_0x82c1cbc0(uVar11 + 0x5278);
  lVar4 = func_0x82c8be48(piVar1[1]);
  func_0x82e62020(lVar4 + 0x120);
  lVar4 = func_0x82c8be48(piVar1[1]);
  func_0x82e62310(lVar4 + 0xc0);
  iVar8 = DAT_835329a0;
  if (DAT_835329a0 != 0) {
    puVar12 = local_188;
    local_188[0] = 0;
    lVar4 = 8;
    do {
      puVar12 = puVar12 + 1;
      *puVar12 = 0;
      lVar4 = lVar4 + -1;
    } while (lVar4 != 0);
    local_190 = 0x35;
    local_18c = *(undefined4 *)(piVar1[1] + 0x664);
    FUN_82d53c70(iVar8,&local_190);
  }
  return puVar7;
}

