// rea decompile_all
// name: FUN_82db2648
// address: 0x82db2648
// body: available
// range: 0x82db2648-0x82db2eab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82db2648(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  int *piVar2;
  bool bVar3;
  undefined4 *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 *puVar12;
  undefined8 uVar4;
  longlong lVar5;
  int iVar13;
  ulonglong uVar6;
  char cVar14;
  undefined4 *puVar15;
  uint uVar16;
  double dVar17;
  double dVar18;
  undefined1 auStack_1d0 [8];
  undefined1 auStack_1c8 [28];
  undefined4 local_1ac;
  undefined4 local_1a4;
  undefined4 local_19c;
  undefined4 local_190;
  undefined4 uStack_18c;
  undefined4 local_188;
  undefined4 uStack_184;
  undefined4 local_180;
  undefined4 uStack_17c;
  undefined4 local_178;
  undefined4 uStack_174;
  undefined4 local_170;
  undefined4 uStack_16c;
  undefined4 local_168;
  undefined4 uStack_164;
  undefined4 local_160;
  undefined4 uStack_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138 [10];
  undefined8 local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined1 auStack_e0 [32];
  undefined1 auStack_c0 [8];
  int local_b8;
  
  puVar7 = (undefined4 *)FUN_82efc8e8();
  local_188 = 0;
  local_190 = 0xffffffff;
  dVar18 = 0.0;
  local_180 = 0;
  uStack_18c = 2;
  uStack_174 = 0;
  uStack_184 = 0xffffffff;
  uStack_17c = 0;
  local_178 = 0;
  local_170 = 8;
  uStack_16c = 1;
  local_168 = 0;
  uStack_164 = 0xffffffff;
  local_160 = 0;
  uStack_15c = 0;
  local_158 = 0;
  local_154 = 0xffffffff;
  local_150 = 0xffffffff;
  local_14c = 0xffffffff;
  local_148 = 0;
  local_144 = 0;
  piVar2 = (int *)param_2;
  iVar8 = func_0x822c2840(piVar2[1]);
  if ((iVar8 == 0) ||
     ((((*(short *)(iVar8 + 2) != 1 && (sVar1 = *(short *)(iVar8 + 4), sVar1 != 500)) &&
       (sVar1 != 600)) &&
      (((sVar1 != 0x44c && (*(short *)(iVar8 + 2) != 5)) && ((sVar1 != 2000 && (sVar1 != 0x514))))))
     )) {
    iVar8 = func_0x82ec55c0(param_2);
  }
  else {
    iVar8 = piVar2[1];
  }
  iVar9 = func_0x822c2840(piVar2[1]);
  if ((iVar9 == 0) ||
     (((*(short *)(iVar9 + 2) != 1 && (sVar1 = *(short *)(iVar9 + 4), sVar1 != 500)) &&
      ((sVar1 != 600 &&
       ((((sVar1 != 0x44c && (*(short *)(iVar9 + 2) != 5)) && (sVar1 != 2000)) && (sVar1 != 0x514)))
       ))))) {
    iVar9 = piVar2[1];
  }
  else {
    iVar9 = func_0x82ec55c0(param_2);
  }
  if ((iVar8 == 0) || (iVar9 == 0)) {
    puVar7[4] = (float)dVar18;
    *puVar7 = 0xffffffff;
    puVar7[7] = (float)dVar18;
    puVar7[1] = 2;
    puVar7[2] = 0;
    puVar7[3] = 0xffffffff;
    puVar7[5] = 0;
    puVar7[6] = 0;
    puVar7[8] = 8;
    puVar7[9] = 1;
    puVar7[10] = 0;
    puVar7[0xb] = 0xffffffff;
    puVar7[0xc] = 0;
    puVar7[0xd] = 0;
    puVar7[0xe] = 0;
    puVar7[0xf] = 0xffffffff;
    puVar7[0x10] = 0xffffffff;
    puVar7[0x11] = 0xffffffff;
    puVar7[0x12] = 0;
    puVar7[0x13] = 0;
    return puVar7;
  }
  iVar11 = *(int *)(iVar8 + 0x6ee4);
  iVar13 = iVar11 + 0x330;
  iVar10 = func_0x82db15a8(iVar8);
  if ((iVar10 == 0) || (bVar3 = true, *(int *)(iVar11 + 0x338) != 0)) {
    bVar3 = false;
  }
  iVar11 = func_0x82db0240(piVar2[1]);
  if (!bVar3) {
    if (iVar11 != 0) {
      lVar5 = (ulonglong)*(uint *)(iVar8 + 0x6ee4) + 0x330;
      iVar9 = func_0x82ba1240(iVar8,lVar5,0x1e);
      if ((iVar9 != 0) && (FUN_82efcac0(auStack_c0,lVar5,0x50), local_b8 == 0)) {
        uVar16 = *(uint *)(iVar8 + 0x3084);
        if (DAT_8333a6c0 == 0) {
          uVar16 = (uint)LZCOUNT(uVar16) >> 5;
        }
        else {
          uVar16 = (int)((ulonglong)uVar16 + 1) - (uVar16 + ((ulonglong)uVar16 + 1 == 0));
        }
        if (uVar16 != 0) {
          FUN_82efcac0(&local_190,lVar5,0x50);
          local_188 = 0x1e;
        }
      }
    }
    goto LAB_82db2e8c;
  }
  iVar11 = func_0x82c8be48(iVar8);
  if (*(int *)(iVar11 + 0x70) == 0) {
    func_0x82dd4b20();
    *(undefined4 *)(iVar11 + 0x14c) = 2;
  }
  if (*(int *)(iVar11 + 0x14c) == 2) {
    iVar10 = *(int *)(iVar11 + 0x70);
    if (iVar10 == 2) {
      FUN_82efcac0(&local_190,iVar13,0x50);
      local_188 = 1;
      *(undefined4 *)(iVar11 + 0x14c) = 3;
    }
    else if (iVar10 == 3) {
      FUN_82efcac0(&local_190,iVar13,0x50);
      local_188 = 2;
      *(undefined4 *)(iVar11 + 0x14c) = 3;
      puVar12 = (undefined4 *)func_0x82b9c8a8(iVar8,&local_190);
      func_0x82ba12d8(auStack_c0,iVar9,iVar13,*(undefined4 *)(iVar11 + 0x188));
      cVar14 = func_0x82904660(auStack_c0);
      if (cVar14 != '\0') {
        FUN_82efcac0(&local_190,auStack_c0,0x50);
        iVar10 = func_0x822c1278(iVar9,&local_190);
        if ((iVar10 != 0) &&
           ((*(short *)(iVar10 + 10) == 0x25f || (*(short *)(iVar10 + 10) == 0x26b)))) {
          FUN_82efcac0(&local_110,&local_190,0x50);
          uVar4 = func_0x82c8be68(iVar9);
          FUN_82efcac0(auStack_1d0,auStack_e0,0x20);
          local_1ac = 4;
          local_19c = 0;
          func_0x82cf9508(dVar18,uVar4,iVar9,local_110,local_108,local_100,local_f8,local_f0,
                          local_e8);
        }
        puVar12 = (undefined4 *)func_0x82b9c8a8(iVar9,&local_190);
      }
      if (puVar12 != (undefined4 *)0x0) {
        func_0x82c5ffc0(0x47efffffe0000000,iVar9,puVar12,5);
      }
      func_0x822c1278(iVar8,&local_190);
      iVar10 = func_0x82c1d3d8();
      if (iVar10 != 0) {
        lVar5 = func_0x82b33760();
        func_0x82cce190(lVar5 + 0x80,0x25,1);
      }
      if (DAT_8344ac98 != 0) {
        func_0x82b94ee8(DAT_8344ac98,*(undefined4 *)(iVar9 + 0x664));
      }
      iVar10 = DAT_835329a0;
      if (DAT_835329a0 != 0) {
        puVar15 = local_138;
        local_138[0] = 0;
        lVar5 = 8;
        do {
          puVar15 = puVar15 + 1;
          *puVar15 = 0;
          lVar5 = lVar5 + -1;
        } while (lVar5 != 0);
        local_140 = 0xb;
        local_13c = *(undefined4 *)(iVar9 + 0x664);
        if (puVar12 == (undefined4 *)0x0) {
          iVar13 = func_0x82b9f300(iVar9);
          if ((iVar13 != 0) && (*(undefined4 **)(iVar13 + 0x14) != (undefined4 *)0x0)) {
            local_138[0] = **(undefined4 **)(iVar13 + 0x14);
          }
          func_0x82d53c70(iVar10,&local_140);
        }
        else {
          local_138[0] = *puVar12;
          func_0x82d53c70(iVar10,&local_140);
        }
      }
    }
    else if (iVar10 == 1) {
      FUN_82efcac0(&local_190,iVar13,0x50);
      *(undefined4 *)(iVar11 + 0x14c) = 3;
      cVar14 = func_0x82904660((ulonglong)*(uint *)(piVar2[1] + 0x6ee4) + 0x330);
      if (cVar14 != '\0') {
        iVar10 = piVar2[1];
        local_1ac = 0;
        iVar13 = *(int *)(iVar10 + 0x6ee4);
        FUN_82efcac0(auStack_1c8,iVar13 + 0x368,0x18);
        iVar13 = func_0x82d83c80(iVar10,*(undefined8 *)(iVar13 + 0x330),
                                 *(undefined8 *)(iVar13 + 0x338),*(undefined8 *)(iVar13 + 0x340),
                                 *(undefined8 *)(iVar13 + 0x348),*(undefined8 *)(iVar13 + 0x350),
                                 *(undefined8 *)(iVar13 + 0x358),*(undefined8 *)(iVar13 + 0x360));
        iVar10 = DAT_8344ac98;
        if ((((iVar13 == 0) && (DAT_8344ac98 != 0)) &&
            (iVar13 = func_0x82b994e8(iVar8,(ulonglong)*(uint *)(piVar2[1] + 0x6ee4) + 0x330),
            iVar13 != 0)) &&
           ((*(int *)(iVar13 + 0x14) != 0 && ((*(uint *)(*(int *)(iVar13 + 0x14) + 0x20) & 2) != 0))
           )) {
          func_0x82db0340(iVar10,*(undefined4 *)(piVar2[1] + 0x664));
        }
      }
      uVar6 = func_0x82b9c8a8(iVar8,&local_190);
      if ((uVar6 & 0xffffffff) != 0) {
        func_0x82c5ffc0(0x47efffffe0000000,iVar8,uVar6,4);
      }
      iVar10 = func_0x82b994e8(iVar8,(ulonglong)*(uint *)(piVar2[1] + 0x6ee4) + 0x330);
      if (((iVar10 != 0) && (*(int *)(iVar10 + 0x14) != 0)) &&
         (uVar16 = *(uint *)(*(int *)(iVar10 + 0x14) + 0x3c), (uVar16 & 0xfc000000) == 0xc000000)) {
        uVar16 = uVar16 >> 0x14 & 0x3f;
        if (uVar16 == 3) {
          func_0x82b33760();
          func_0x82b37a48();
        }
        else {
          if (uVar16 == 6) {
            lVar5 = func_0x82b33760();
            uVar4 = 0x26;
          }
          else {
            if (uVar16 != 8) goto LAB_82db2c38;
            lVar5 = func_0x82b33760();
            uVar4 = 0x25;
          }
          func_0x82cce190(lVar5 + 0x80,uVar4,1);
        }
      }
    }
LAB_82db2c38:
    iVar10 = *(int *)(iVar8 + 0x6ee4);
    local_1ac = *(undefined4 *)(iVar11 + 0x70);
    local_1a4 = 1;
    FUN_82efcac0(auStack_1c8,iVar10 + 0x368,0x18);
    func_0x82dcf9e8(iVar8,*(undefined8 *)(iVar10 + 0x330),*(undefined8 *)(iVar10 + 0x338),
                    *(undefined8 *)(iVar10 + 0x340),*(undefined8 *)(iVar10 + 0x348),
                    *(undefined8 *)(iVar10 + 0x350),*(undefined8 *)(iVar10 + 0x358),
                    *(undefined8 *)(iVar10 + 0x360));
    iVar10 = func_0x82b9c8a8(iVar8,&local_190);
    if ((iVar10 != 0) && (dVar17 = (double)func_0x82ef2378(), dVar17 <= dVar18)) {
      iVar10 = *(int *)(iVar8 + 0x6ee4);
      local_1ac = *(undefined4 *)(iVar11 + 0x70);
      local_1a4 = 1;
      FUN_82efcac0(auStack_1c8,iVar10 + 0x368,0x18);
      func_0x82dcfb20(iVar9,*(undefined8 *)(iVar10 + 0x330),*(undefined8 *)(iVar10 + 0x338),
                      *(undefined8 *)(iVar10 + 0x340),*(undefined8 *)(iVar10 + 0x348),
                      *(undefined8 *)(iVar10 + 0x350),*(undefined8 *)(iVar10 + 0x358),
                      *(undefined8 *)(iVar10 + 0x360));
    }
    cVar14 = func_0x82904660(&local_190);
    if (cVar14 != '\0') {
      iVar9 = piVar2[1];
      local_1ac = 0;
      FUN_82efcac0(auStack_1c8,&local_158,0x18);
      iVar9 = func_0x82d83c80(iVar9,CONCAT44(local_190,uStack_18c),CONCAT44(local_188,uStack_184),
                              CONCAT44(local_180,uStack_17c),CONCAT44(local_178,uStack_174),
                              CONCAT44(local_170,uStack_16c),CONCAT44(local_168,uStack_164),
                              CONCAT44(local_160,uStack_15c));
      if (iVar9 != 0) {
        FUN_82efcac0(&local_190,(ulonglong)(uint)piVar2[1] + 0x6130,0x50);
        (**(code **)(*piVar2 + 0x68))(param_2,1);
      }
    }
  }
  uStack_184 = *(undefined4 *)(iVar8 + 0x664);
  iVar8 = *(int *)(piVar2[1] + 0x664);
  if (((-1 < iVar8) && (iVar8 < 2)) &&
     (iVar8 = *(int *)((iVar8 + 1) * 4 + DAT_83574a68), iVar8 != 0)) {
    func_0x82bb59f8(iVar8,0x15,0);
  }
  iVar8 = func_0x82ec55c0(param_2);
  iVar8 = *(int *)(iVar8 + 0x664);
  if (((-1 < iVar8) && (iVar8 < 2)) &&
     (iVar8 = *(int *)((iVar8 + 1) * 4 + DAT_83574a68), iVar8 != 0)) {
    func_0x82bb59f8(iVar8,0x15,0);
  }
LAB_82db2e8c:
  FUN_82efcac0(puVar7,&local_190,0x50);
  return puVar7;
}

