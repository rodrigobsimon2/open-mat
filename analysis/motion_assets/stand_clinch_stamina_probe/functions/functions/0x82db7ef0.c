// rea decompile_all
// name: FUN_82db7ef0
// address: 0x82db7ef0
// body: available
// range: 0x82db7ef0-0x82db892f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e777e37d4d34669d369abb5f222af39f92465c7d54dec84727be97bc6f8813c1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82db892c to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stand_clinch_stamina_probe/seeds.tsv (sha256 d670df2587af8120b1eeddd619446942c6b1c349362354250199478f68fbc63f: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82db7ef0(undefined8 param_1,undefined8 param_2)

{
  int *piVar1;
  bool bVar2;
  undefined8 *puVar6;
  int iVar7;
  longlong lVar3;
  longlong lVar4;
  undefined8 uVar5;
  char cVar10;
  int iVar8;
  undefined4 uVar9;
  ulonglong uVar11;
  undefined4 *puVar12;
  bool bVar13;
  double dVar14;
  undefined8 uVar15;
  double dVar16;
  double dVar17;
  undefined1 auStack_1f0 [8];
  undefined1 auStack_1e8 [28];
  undefined4 local_1cc;
  undefined4 local_1c4;
  ulonglong local_1c0;
  undefined8 local_1b0;
  undefined8 local_1a8;
  undefined8 local_1a0;
  undefined8 local_198;
  undefined8 local_190;
  undefined8 local_188;
  undefined8 local_180;
  undefined1 auStack_178 [24];
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158 [10];
  undefined8 local_130;
  undefined8 local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined8 local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined1 auStack_f8 [24];
  undefined1 auStack_e0 [224];
  
  puVar6 = (undefined8 *)FUN_82efc8f0();
  *(undefined4 *)(puVar6 + 1) = 0;
  *(undefined4 *)puVar6 = 0xffffffff;
  dVar17 = 0.0;
  *(undefined4 *)(puVar6 + 2) = 0;
  *(undefined4 *)((int)puVar6 + 4) = 2;
  *(undefined4 *)((int)puVar6 + 0x1c) = 0;
  *(undefined4 *)((int)puVar6 + 0xc) = 0xffffffff;
  *(undefined4 *)((int)puVar6 + 0x14) = 0;
  *(undefined4 *)(puVar6 + 3) = 0;
  *(undefined4 *)(puVar6 + 4) = 8;
  bVar13 = false;
  *(undefined4 *)((int)puVar6 + 0x24) = 1;
  bVar2 = false;
  *(undefined4 *)(puVar6 + 5) = 0;
  *(undefined4 *)((int)puVar6 + 0x2c) = 0xffffffff;
  *(undefined4 *)(puVar6 + 6) = 0;
  *(undefined4 *)((int)puVar6 + 0x34) = 0;
  *(undefined4 *)(puVar6 + 7) = 0;
  *(undefined4 *)((int)puVar6 + 0x3c) = 0xffffffff;
  *(undefined4 *)(puVar6 + 8) = 0xffffffff;
  *(undefined4 *)((int)puVar6 + 0x44) = 0xffffffff;
  *(undefined4 *)(puVar6 + 9) = 0;
  *(undefined4 *)((int)puVar6 + 0x4c) = 0;
  piVar1 = (int *)param_2;
  iVar7 = (**(code **)(*(int *)piVar1[1] + 0xbc))();
  if ((iVar7 < 0) || (9 < iVar7)) {
    uVar9 = 0;
  }
  else {
    uVar9 = *(undefined4 *)((iVar7 + 0x5f) * 4 + DAT_83574a08);
  }
  lVar3 = func_0x82dcf808(piVar1[1],uVar9);
  uVar11 = lVar3 - 1;
  if (3 < (uVar11 & 0xffffffff)) goto LAB_82db80c8;
  if ((int)uVar11 == 0) {
LAB_82db8070:
    bVar2 = true;
  }
  else {
    if ((lVar3 == 2) || (uVar11 == 2)) {
      lVar4 = func_0x82c8be48(piVar1[1]);
      if ((int)lVar3 == 2) {
        uVar5 = func_0x82e62378();
      }
      else {
        uVar5 = func_0x8293bb20(lVar4 + 0xc0);
      }
      (**(code **)(*piVar1 + 0x5c))(&local_1b0,param_2,uVar5,1);
      cVar10 = func_0x82b6f5d8(&local_1b0);
      if (cVar10 == '\0') {
        iVar7 = func_0x82b9f008(piVar1[1],10,&local_1b0,0,1);
        if (iVar7 == 0) {
          local_1cc = (undefined4)uVar5;
          local_1c4 = 0;
          FUN_82efcac0(auStack_1f0,&local_180,0x20);
          uVar5 = func_0x82db60f8(auStack_e0,param_2,local_1b0,local_1a8,local_1a0,local_198,
                                  local_190,local_188);
          func_0x82db3680(&local_130,param_2,uVar5,0);
          goto LAB_82db80c8;
        }
        goto LAB_82db8070;
      }
    }
    bVar13 = true;
  }
LAB_82db80c8:
  iVar7 = func_0x82edbf90(DAT_83576fd0,0x3fb);
  local_1c0 = (ulonglong)iVar7;
  if (((float)(longlong)local_1c0 <= *(float *)(piVar1[1] + 0x3094)) || (bVar13)) {
    func_0x82baa568(piVar1[1],10,0);
    uVar5 = func_0x82c8be48(piVar1[1]);
    func_0x82dd2d48(uVar5,2);
    iVar7 = func_0x82c8be48(piVar1[1]);
    *(undefined4 *)(iVar7 + 0x14c) = 3;
    lVar3 = func_0x82c8be48(piVar1[1]);
    func_0x82e62020(lVar3 + 0x120);
    lVar3 = func_0x82c8be48(piVar1[1]);
    func_0x82e62310(lVar3 + 0xc0);
    iVar7 = func_0x82c8be48(piVar1[1]);
    if (*(int *)(iVar7 + 0x8c) == 0) {
      uVar11 = (ulonglong)(uint)piVar1[1];
      func_0x82c1cbc0(uVar11 + 0x5220);
      func_0x82c1cbc0(uVar11 + 0x524c);
      func_0x82c1cbc0(uVar11 + 0x5278);
    }
    iVar7 = DAT_835329a0;
    if (DAT_835329a0 != 0) {
      puVar12 = local_158;
      local_158[0] = 0;
      lVar3 = 8;
      do {
        puVar12 = puVar12 + 1;
        *puVar12 = 0;
        lVar3 = lVar3 + -1;
      } while (lVar3 != 0);
      local_160 = 0x35;
      local_15c = *(undefined4 *)(piVar1[1] + 0x664);
      func_0x82d53c70(iVar7,&local_160);
    }
  }
  else if (bVar2) {
    iVar7 = func_0x82ec55c0(param_2);
    if (*(int *)(iVar7 + 0x3084) != -1) {
      iVar7 = func_0x82ec55c0(param_2);
      if ((*(int *)(iVar7 + 0x3c90) == 0) || ((double)*(float *)(iVar7 + 0x3c94) <= dVar17)) {
        bVar13 = *(int *)(piVar1[1] + 0x3c7c) == 1;
      }
      else {
        bVar13 = false;
      }
      uVar5 = func_0x82ec55c0(param_2);
      uVar5 = func_0x82d87440(&local_130,uVar5,bVar13);
      FUN_82efcac0(&local_1b0,uVar5,0x50);
      uVar5 = func_0x82ec55c0(param_2);
      iVar7 = func_0x82ba1240(uVar5,&local_1b0,0);
      if (iVar7 != 0) {
        iVar8 = func_0x82ec55c0(param_2);
        iVar7 = piVar1[1];
        iVar8 = *(int *)(iVar8 + 0x3c7c);
        func_0x82ec55c0(param_2);
        uVar9 = func_0x82ba5c28();
        iVar7 = func_0x82c8be48(iVar7);
        *(undefined4 *)(iVar7 + 100) = uVar9;
        *(uint *)(iVar7 + 0x68) = (uint)LZCOUNT(iVar8 + -1) >> 5;
        func_0x82c8be48(piVar1[1]);
        func_0x82dd4b20();
        lVar3 = func_0x82c8be48(piVar1[1]);
        iVar7 = func_0x82dcf150(lVar3 + 4);
        if (iVar7 == 0) {
          FUN_82efcac0(puVar6,&local_1b0,0x50);
          *(undefined4 *)(puVar6 + 1) = 0;
          uVar9 = (**(code **)(*(int *)piVar1[1] + 0x180))();
          *(undefined4 *)(puVar6 + 3) = uVar9;
          iVar7 = func_0x82ec55c0(param_2);
          *(undefined4 *)((int)puVar6 + 0xc) = *(undefined4 *)(iVar7 + 0x664);
          iVar7 = func_0x82c8be48(piVar1[1]);
          *(undefined4 *)(iVar7 + 0x14c) = 4;
          func_0x82ec55c0(param_2);
          iVar7 = func_0x82c8be48();
          *(undefined4 *)(iVar7 + 0x14c) = 3;
          uVar5 = func_0x82ec55c0(param_2);
          iVar7 = func_0x82b9c8a8(uVar5,&local_1b0);
          if (iVar7 != 0) {
            local_1c0 = (ulonglong)(*(uint *)(iVar7 + 0x28) >> 9) & 0x7f;
            dVar16 = (double)((float)local_1c0 * 0.01);
            dVar14 = (double)func_0x82ef2470();
            dVar14 = -dVar14;
            func_0x82ec55c0(param_2);
            FUN_82c79db8(dVar14,dVar16);
            iVar8 = piVar1[1];
            dVar14 = (double)func_0x82ef2560(iVar7);
            FUN_82c79db8(-dVar14,dVar16,iVar8);
            uVar15 = func_0x82ef2470(iVar7);
            uVar5 = func_0x82ec55c0(param_2);
            func_0x82c602e0(uVar15,uVar5,2);
          }
          iVar7 = piVar1[1];
          FUN_82efcac0(&local_130,(ulonglong)*(uint *)(iVar7 + 0x6f14) + 0x330,0x50);
          local_1c4 = 0;
          local_1cc = 0;
          FUN_82efcac0(auStack_1e8,auStack_f8,0x18);
          func_0x82dcf9e8(iVar7,local_130,local_128,local_120,local_118,local_110,local_108,
                          local_100);
          uVar5 = func_0x82ec55c0(param_2);
          FUN_82efcac0(auStack_1e8,auStack_f8,0x18);
          local_1cc = 0;
          local_1c4 = 0;
          func_0x82dcfb20(uVar5,local_130,local_128,local_120,local_118,local_110,local_108,
                          local_100);
        }
        else {
          uVar5 = func_0x82ec55c0(param_2);
          iVar7 = func_0x82ba1240(uVar5,&local_1b0,1);
          if (iVar7 == 0) {
            FUN_82efcac0(&local_130,(ulonglong)*(uint *)(piVar1[1] + 0x6f14) + 0x330,0x50);
            FUN_82efcac0(puVar6,&local_130,0x50);
            *(undefined4 *)(puVar6 + 1) = 0;
            uVar9 = (**(code **)(*(int *)piVar1[1] + 0x180))();
            *(undefined4 *)(puVar6 + 3) = uVar9;
            *(undefined4 *)((int)puVar6 + 0xc) = *(undefined4 *)(piVar1[1] + 0x664);
            iVar7 = func_0x82c8be48(piVar1[1]);
            *(undefined4 *)(iVar7 + 0x150) = 0;
            iVar7 = func_0x82c8be48(piVar1[1]);
            *(undefined4 *)(iVar7 + 0x14c) = 1;
            func_0x82c8be48(piVar1[1]);
            func_0x82dd0cc8();
          }
          else {
            FUN_82efcac0(puVar6,&local_1b0,0x50);
            *(undefined4 *)(puVar6 + 1) = 1;
            uVar9 = (**(code **)(*(int *)piVar1[1] + 0x180))();
            *(undefined4 *)(puVar6 + 3) = uVar9;
            iVar7 = func_0x82ec55c0(param_2);
            *(undefined4 *)((int)puVar6 + 0xc) = *(undefined4 *)(iVar7 + 0x664);
            iVar7 = func_0x82c8be48(piVar1[1]);
            *(undefined4 *)(iVar7 + 0x150) = 0;
            iVar7 = func_0x82c8be48(piVar1[1]);
            *(undefined4 *)(iVar7 + 0x14c) = 4;
          }
          func_0x82ec55c0(param_2);
          iVar7 = func_0x82c8be48();
          *(undefined4 *)(iVar7 + 0x14c) = 3;
          uVar5 = func_0x82ec55c0(param_2);
          iVar7 = func_0x82b9c8a8(uVar5,&local_1b0);
          if (iVar7 != 0) {
            local_1c0 = (ulonglong)(*(uint *)(iVar7 + 0x28) >> 9) & 0x7f;
            dVar16 = (double)((float)local_1c0 * 0.01);
            dVar14 = (double)func_0x82ef2470();
            dVar14 = -dVar14;
            func_0x82ec55c0(param_2);
            FUN_82c79db8(dVar14,dVar16);
            iVar8 = piVar1[1];
            dVar14 = (double)func_0x82ef2560(iVar7);
            FUN_82c79db8(-dVar14,dVar16,iVar8);
          }
        }
      }
    }
    iVar7 = func_0x82c8be48(piVar1[1]);
    if (*(int *)(iVar7 + 0x14c) == 0) {
      func_0x82b8f880(piVar1[1],10);
      FUN_82efcac0(&local_130,(ulonglong)*(uint *)(piVar1[1] + 0x6f14) + 0x330,0x50);
      FUN_82efcac0(puVar6,&local_130,0x50);
      *(undefined4 *)(puVar6 + 1) = 0;
      uVar9 = (**(code **)(*(int *)piVar1[1] + 0x180))();
      *(undefined4 *)(puVar6 + 3) = uVar9;
      *(undefined4 *)((int)puVar6 + 0xc) = *(undefined4 *)(piVar1[1] + 0x664);
      iVar7 = func_0x82c8be48(piVar1[1]);
      *(undefined4 *)(iVar7 + 0x14c) = 1;
      func_0x82c8be48(piVar1[1]);
      func_0x82dd0cc8();
      func_0x82ec55c0(param_2);
      iVar7 = func_0x82c8be48();
      *(undefined4 *)(iVar7 + 0x14c) = 3;
      iVar8 = func_0x82ec55c0(param_2);
      iVar7 = piVar1[1];
      iVar8 = *(int *)(iVar8 + 0x3c7c);
      func_0x82ec55c0(param_2);
      uVar9 = func_0x82ba5c28();
      iVar7 = func_0x82c8be48(iVar7);
      local_1c4 = 1;
      local_1cc = 0;
      *(undefined4 *)(iVar7 + 100) = uVar9;
      *(uint *)(iVar7 + 0x68) = (uint)LZCOUNT(iVar8 + -1) >> 5;
      FUN_82efcac0(auStack_1e8,puVar6 + 7,0x18);
      func_0x82dcf9e8(piVar1[1],*puVar6,puVar6[1],puVar6[2],puVar6[3],puVar6[4],puVar6[5],puVar6[6])
      ;
      FUN_82efcac0(&local_1b0,puVar6,0x50);
      uVar5 = func_0x82ec55c0(param_2);
      FUN_82efcac0(auStack_1e8,auStack_178,0x18);
      local_1c4 = 1;
      local_1cc = 0;
      func_0x82dcfb20(uVar5,local_1b0,local_1a8,local_1a0,local_198,local_190,local_188,local_180);
    }
  }
  cVar10 = func_0x82904660(puVar6);
  if (cVar10 != '\0') {
    lVar3 = func_0x82c8be48(piVar1[1]);
    func_0x82e62020(lVar3 + 0x120);
    lVar3 = func_0x82c8be48(piVar1[1]);
    func_0x82e62310(lVar3 + 0xc0);
    uVar11 = (ulonglong)(uint)piVar1[1];
    func_0x82c1cbc0(uVar11 + 0x5220);
    func_0x82c1cbc0(uVar11 + 0x524c);
    func_0x82c1cbc0(uVar11 + 0x5278);
    func_0x82ec55c0(param_2);
    lVar3 = func_0x82c8be48();
    func_0x82e62020(lVar3 + 0x120);
    func_0x82ec55c0(param_2);
    lVar3 = func_0x82c8be48();
    func_0x82e62310(lVar3 + 0xc0);
    lVar3 = func_0x82ec55c0(param_2);
    func_0x82c1cbc0(lVar3 + 0x5220);
    func_0x82c1cbc0(lVar3 + 0x524c);
    func_0x82c1cbc0(lVar3 + 0x5278);
    func_0x82db01b8(piVar1[1],1);
    uVar5 = func_0x82ec55c0(param_2);
    func_0x82db01b8(uVar5,1);
    iVar7 = func_0x82b9a478(piVar1[1],0);
    if (iVar7 == 0) {
      piVar1[0x17] = 0;
    }
    iVar7 = piVar1[1];
    *(undefined4 *)(iVar7 + 0x3c80) = 0;
    *(float *)(iVar7 + 0x3c84) = (float)dVar17;
    *(undefined4 *)(iVar7 + 0x3c88) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c8c) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c7c) = 0;
    iVar7 = piVar1[1];
    *(undefined4 *)(iVar7 + 0x3c1c) = 0;
    *(float *)(iVar7 + 0x3c30) = (float)dVar17;
    *(float *)(iVar7 + 0x3c3c) = (float)dVar17;
    *(undefined4 *)(iVar7 + 0x3c20) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c24) = 2;
    *(undefined4 *)(iVar7 + 0x3c28) = 0;
    *(undefined4 *)(iVar7 + 0x3c2c) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c48) = 0;
    *(undefined4 *)(iVar7 + 0x3c54) = 0;
    *(undefined4 *)(iVar7 + 0x3c4c) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c50) = 0;
    *(undefined4 *)(iVar7 + 0x3c58) = 0;
    *(undefined4 *)(iVar7 + 0x3c5c) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c60) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c64) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c70) = 0xfffffffe;
    iVar7 = func_0x82ec55c0(param_2);
    *(float *)(iVar7 + 0x3c84) = (float)dVar17;
    *(undefined4 *)(iVar7 + 0x3c7c) = 0;
    *(undefined4 *)(iVar7 + 0x3c80) = 0;
    *(undefined4 *)(iVar7 + 0x3c88) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c8c) = 0xffffffff;
    iVar7 = func_0x82ec55c0(param_2);
    *(undefined4 *)(iVar7 + 0x3c1c) = 0;
    *(float *)(iVar7 + 0x3c30) = (float)dVar17;
    *(float *)(iVar7 + 0x3c3c) = (float)dVar17;
    *(undefined4 *)(iVar7 + 0x3c20) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c24) = 2;
    *(undefined4 *)(iVar7 + 0x3c28) = 0;
    *(undefined4 *)(iVar7 + 0x3c2c) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c48) = 0;
    *(undefined4 *)(iVar7 + 0x3c54) = 0;
    *(undefined4 *)(iVar7 + 0x3c4c) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c50) = 0;
    *(undefined4 *)(iVar7 + 0x3c58) = 0;
    *(undefined4 *)(iVar7 + 0x3c5c) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c60) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c64) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x3c70) = 0xfffffffe;
  }
  FUN_82efc940(puVar6);
  return;
}

