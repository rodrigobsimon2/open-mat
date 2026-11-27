// rea decompile_all
// name: FUN_82d88d08
// address: 0x82d88d08
// body: available
// range: 0x82d88d08-0x82d89647 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62109bd6809abf6b59ac4a535f3bf349d0a28f4992ec69a528b65b70299375fe
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/pending_action_owner_probe/seeds.tsv (sha256 efeb2dc18eec61b843d3c97ba071e6065cceeb97edfd62d844b5c7cd32334283: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d88d08(void)

{
  short sVar1;
  uint uVar2;
  code *pcVar3;
  bool bVar4;
  int *piVar6;
  ulonglong uVar5;
  int iVar7;
  int iVar8;
  undefined4 *puVar9;
  int iVar10;
  int iVar11;
  undefined8 uVar12;
  ulonglong uVar13;
  longlong lVar14;
  int *piVar15;
  longlong lVar16;
  int *piVar17;
  double dVar18;
  double dVar19;
  undefined4 local_170;
  int *local_16c;
  int *local_168;
  float local_160;
  float local_15c;
  float local_158;
  float local_154;
  undefined1 auStack_150 [8];
  int local_148;
  undefined4 local_100;
  int local_fc;
  undefined4 local_f8 [10];
  undefined1 auStack_d0 [8];
  undefined4 local_c8;
  
  piVar6 = (int *)FUN_82efc8e4();
  uVar5 = (**(code **)(*piVar6 + 0x128))();
  iVar7 = (**(code **)(*piVar6 + 0xbc))(piVar6);
  if ((iVar7 < 0) || (9 < iVar7)) {
    piVar15 = (int *)0x0;
  }
  else {
    piVar15 = *(int **)((iVar7 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar7 = piVar6[0x1c8a];
  if (iVar7 == 0) {
    return;
  }
  if ((uVar5 & 0xffffffff) == 0) {
    return;
  }
  if (piVar15 == (int *)0x0) {
    return;
  }
  if ((ulonglong)(uint)piVar15[0x1bb9] == 0) {
    return;
  }
  FUN_82efcac0(auStack_150,(ulonglong)(uint)piVar15[0x1bb9] + 0x330,0x50);
  iVar8 = func_0x82b9c870(piVar15,auStack_150);
  dVar19 = 0.0;
  dVar18 = 1.0;
  *(undefined4 *)(iVar7 + 0x1f8) = 0;
  *(undefined4 *)(iVar7 + 500) = 0;
  *(undefined4 *)(iVar7 + 0x1f0) = 0;
  *(undefined4 *)(iVar7 + 0x1fc) = 0x3f800000;
  *(undefined4 *)(iVar7 + 0x208) = 0;
  *(undefined4 *)(iVar7 + 0x204) = 0;
  *(undefined4 *)(iVar7 + 0x200) = 0;
  *(undefined4 *)(iVar7 + 0x20c) = 0x3f800000;
  puVar9 = (undefined4 *)func_0x82d62e58(uVar5,0);
  puVar9[10] = (float)dVar19;
  puVar9[9] = (float)dVar19;
  *(int **)(iVar7 + 0x1d0) = piVar15;
  puVar9[8] = (float)dVar19;
  puVar9[0xb] = (float)dVar18;
  iVar7 = 0;
  puVar9[0xe] = (float)dVar19;
  puVar9[0xd] = (float)dVar19;
  *puVar9 = piVar15;
  puVar9[0xc] = (float)dVar19;
  puVar9[0xf] = (float)dVar18;
  if (iVar8 != 0) {
    local_158 = (float)dVar19;
    local_15c = (float)dVar19;
    local_160 = (float)dVar19;
    lVar16 = 0;
    local_154 = (float)dVar18;
    iVar7 = 6;
    uVar5 = 0;
    iVar10 = func_0x822c1278(piVar15,auStack_150);
    if ((iVar10 != 0) && (*(short *)(iVar10 + 8) == 0x202)) {
      uVar2 = *(uint *)(iVar8 + 0x18);
      uVar13 = (ulonglong)(*(uint *)(iVar8 + 0x24) >> 8) & 0xf;
      if ((uVar13 < 5) &&
         (iVar7 = (**(code **)(*piVar15 + 0x180))(piVar15), uVar5 = uVar13, iVar7 != 0)) {
        uVar5 = func_0x82b97510(uVar13);
      }
      if (0 < local_148) {
        func_0x82efa298(uVar2 & 0x1f);
      }
      lVar16 = (ulonglong)(uint)piVar6[0xe25] - 1;
      if (piVar6[0xe25] == 10) {
        lVar16 = 0;
      }
      iVar7 = piVar15[0xc10];
    }
    pcVar3 = *(code **)(*piVar6 + 0x1a0);
    piVar6[0xe2a] = piVar6[0xbdd];
    piVar6[0xe27] = piVar6[0xe26];
    (*pcVar3)(dVar19,dVar19,piVar6,piVar15,lVar16,iVar8,auStack_150,piVar6[0xe26],iVar7,uVar5);
    return;
  }
  if (piVar6[0xe25] == 0) goto LAB_82d894f4;
  piVar6[0xe27] = piVar6[0xe26];
  piVar6[0xe2a] = piVar6[0xbdd];
  iVar7 = func_0x822c1278(piVar15,auStack_150);
  uVar5 = func_0x82b9c8a8(piVar15,auStack_150);
  if ((((uVar5 & 0xffffffff) == 0) && (iVar7 != 0)) &&
     ((sVar1 = *(short *)(iVar7 + 4), sVar1 == 4 ||
      (((sVar1 == 0x195 || (sVar1 == 0xd)) || (sVar1 == 0xe)))))) {
    lVar16 = func_0x82c8be58(piVar15);
    FUN_82efcac0(auStack_150,lVar16 + 0x154,0x50);
    iVar7 = func_0x822c1278(piVar15,auStack_150);
    uVar5 = func_0x82b9c8a8(piVar15,auStack_150);
  }
  iVar8 = DAT_83574a08;
  uVar2 = piVar6[0xe25];
  if ((int)uVar2 < 10) {
    lVar14 = (ulonglong)uVar2 - 1;
    lVar16 = -1;
    if ((int)lVar14 < 7) {
      lVar16 = lVar14;
    }
  }
  else {
    lVar16 = -(ulonglong)((ulonglong)uVar2 != 10);
  }
  if (DAT_83574a08 != 0) {
    *(float *)(DAT_83574a08 + 0x3a38) = (float)dVar19;
    *(undefined4 *)(iVar8 + 0x3a3c) = 0;
  }
  piVar17 = piVar6 + 0xbc1;
  FUN_82efca20(piVar17,0,0xe4);
  FUN_82efcac0(piVar17,auStack_150,0x50);
  piVar6[0xbd7] = (int)(float)dVar19;
  piVar6[0xbe2] = (int)(float)dVar19;
  piVar6[0xbd5] = 0;
  piVar6[0xbd6] = 0;
  piVar6[0xbd8] = 0;
  piVar6[0xbda] = 0;
  piVar6[0xbdb] = -1;
  piVar6[0xbdc] = -1;
  iVar10 = (int)lVar16;
  piVar6[0xbdd] = iVar10;
  piVar6[0xbdf] = 2;
  piVar6[0xbe0] = 6;
  piVar6[0xbe1] = 0x20;
  iVar8 = func_0x82d88690(piVar6,lVar16);
  piVar6[0xbe4] = iVar8;
  if ((iVar10 == 3) || (iVar8 = 0, iVar10 == 4)) {
    iVar8 = 1;
  }
  piVar6[0xbe5] = iVar8;
  iVar8 = 0;
  piVar6[0xbe6] = 0;
  piVar6[0xbe7] = 0;
  piVar6[0xbf9] = (int)puVar9;
  if (iVar7 == 0) {
LAB_82d891e0:
    iVar10 = func_0x82b95f50(iVar7);
    if ((iVar10 != 0) || (piVar15[0x14e9] != 0)) {
      uVar12 = 3;
      goto LAB_82d89208;
    }
  }
  else {
    sVar1 = *(short *)(iVar7 + 2);
    if (((sVar1 == 6) || (sVar1 == 7)) && (*(short *)(iVar7 + 8) == 0x204)) {
      uVar12 = 0;
    }
    else {
      if (((sVar1 != 6) && (sVar1 != 7)) || (*(short *)(iVar7 + 8) != 0x1fa)) {
        if (sVar1 == 0xe) {
          iVar8 = func_0x82c7ab68(piVar6,1,uVar5,piVar6[0xe25]);
          iVar10 = (**(code **)(*piVar6 + 0x140))(piVar6);
          if (iVar10 == 0) {
            func_0x82b33760();
            func_0x82b38ae8();
          }
          goto LAB_82d8921c;
        }
        if (((*(short *)(iVar7 + 10) != 0x25e) && (*(short *)(iVar7 + 10) != 0x26e)) &&
           (((sVar1 = *(short *)(iVar7 + 4), sVar1 != 4 && ((sVar1 != 0x195 && (sVar1 != 0xd)))) &&
            (sVar1 != 0xe)))) goto LAB_82d891e0;
      }
      uVar12 = 2;
    }
LAB_82d89208:
    iVar8 = func_0x82c7ab68(piVar6,uVar12,uVar5,piVar6[0xe25]);
  }
LAB_82d8921c:
  piVar6[0xbd9] = iVar8;
  piVar6[0xbe3] = 7;
  iVar10 = func_0x82b96218(piVar6);
  if (iVar10 == 0) {
    if (((((DAT_8333a5a8 != 0) && (piVar6[0xb45] != 0)) && (*(int *)(DAT_83574a08 + 0x300) == 0)) &&
        ((*(int *)(DAT_83574a08 + 0x2fc) == 0 && (*(int *)(DAT_83574a08 + 0x3a48) == 0)))) &&
       (*(int *)(DAT_83574a08 + 0x3d10) == -1)) {
      if ((DAT_8333a700 == 0) && (piVar6[0xb46] != 0)) {
        *(undefined4 *)(DAT_83574a08 + 0x314) = 1;
        iVar10 = DAT_83574a08;
        *(float *)(DAT_83574a08 + 0x318) = (float)dVar19;
        *(int *)(iVar10 + 0x31c) = (int)(float)piVar6[0xb28];
      }
      else {
        *(undefined4 *)(DAT_83574a08 + 0x300) = 1;
        *(int *)(DAT_83574a08 + 0x30c) = piVar6[0x199];
        iVar10 = DAT_83574a08;
        *(float *)(DAT_83574a08 + 0x308) = (float)dVar19;
        *(undefined4 *)(iVar10 + 0x324) = 0;
        iVar10 = DAT_83574a08;
        *(float *)(DAT_83574a08 + 0x318) = (float)dVar19;
        if (piVar6[0xb46] != 0) {
          *(float *)(iVar10 + 800) = (float)dVar19;
        }
        iVar10 = func_0x822c2840(piVar6);
        if (iVar10 == 0) {
LAB_82d8934c:
          *(undefined4 *)(DAT_83574a08 + 0x310) = 0;
        }
        else {
          sVar1 = *(short *)(iVar10 + 2);
          if ((sVar1 == 8) || (sVar1 == 9)) {
            *(undefined4 *)(DAT_83574a08 + 0x310) = 2;
          }
          else {
            if ((sVar1 != 6) && (sVar1 != 7)) goto LAB_82d8934c;
            *(undefined4 *)(DAT_83574a08 + 0x310) = 1;
          }
        }
        iVar10 = *(int *)(DAT_83574a08 + 0x30c);
        if (iVar10 != -1) {
          lVar16 = 0;
          do {
            iVar11 = func_0x82b7b3a8(DAT_83574a08,lVar16);
            if (*(int *)(iVar11 + 0x89c) == 0) {
              if (*(int *)(iVar11 + 0x800) != 0) {
                func_0x82cd2ea8(iVar11 + 0x6a0,iVar10,lVar16);
              }
            }
            else {
              func_0x82cd3080(iVar11 + 0x6a0,iVar10,lVar16);
            }
            lVar16 = lVar16 + 1;
          } while ((int)lVar16 < 2);
        }
        *(int *)(DAT_83574a08 + 0x31c) = (int)(float)piVar6[0xb28];
      }
    }
    if ((0 < piVar6[0xbd9]) && ((DAT_8333a600 == 0 || (*(int *)(DAT_83574a08 + 0x2fc) == 0)))) {
      local_170 = 0;
      local_16c = piVar6;
      local_168 = piVar17;
      func_0x82bc2ba8(DAT_83574a08,0,&local_170);
    }
    if ((piVar6[0xb47] != 0) || (piVar6[0xb48] != 0)) {
      func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0x2af1d5,0xffffffffc36ef2e3);
    }
    if ((piVar6[0xb45] != 0) && (iVar10 = func_0x822c2840(piVar6), iVar10 != 0)) {
      if ((*(short *)(iVar10 + 10) == 0x25e) || (*(short *)(iVar10 + 10) == 0x26e)) {
        bVar4 = true;
      }
      else {
        bVar4 = false;
      }
      if ((((uint)LZCOUNT(*(ushort *)(iVar10 + 8) - 0x204) >> 5 != 0) || (bVar4)) &&
         (iVar10 = (**(code **)(*piVar6 + 0x140))(piVar6), iVar10 == 0)) {
        uVar12 = func_0x82b33760();
        func_0x82b3a0b0(uVar12,piVar6[0x199]);
        lVar16 = func_0x82b33760();
        func_0x82cce6a8(lVar16 + 0x80,piVar6[0x199],1);
      }
    }
  }
  if (0 < iVar8) {
    func_0x82c752e0(piVar15,auStack_150,1);
  }
LAB_82d894f4:
  iVar8 = func_0x82b95f50(iVar7);
  if (iVar8 != 0) {
    if (piVar6[0x3c0] != 0) {
      FUN_82efcac0(auStack_d0,auStack_150,0x50);
      local_c8 = 10;
      FUN_82efcac0(piVar15 + 0x1968,auStack_d0,0x50);
    }
    iVar8 = (**(code **)(*piVar6 + 0x140))(piVar6);
    if (((iVar8 == 0) && (iVar7 != 0)) &&
       ((*(short *)(iVar7 + 6) == 4 && ((*(short *)(iVar7 + 8) == 2 && (piVar15[0x14e8] == 0)))))) {
      iVar7 = piVar15[0x199];
      uVar12 = func_0x82b33760();
      func_0x82b3a3f0(uVar12,iVar7);
    }
  }
  if (((piVar15[0x14ff] == -1) && (3 < piVar15[0x14e8])) && (piVar15[0x14e8] < 6)) {
    iVar7 = (**(code **)(*piVar6 + 0x140))(piVar6);
    if (iVar7 == 0) {
      iVar7 = piVar15[0x199];
      uVar12 = func_0x82b33760();
      func_0x82b3a350(uVar12,iVar7);
    }
    func_0x82cf2540(DAT_83532818,1,1);
    iVar7 = DAT_835329a0;
    if (DAT_835329a0 != 0) {
      puVar9 = local_f8;
      local_f8[0] = 0;
      lVar16 = 8;
      do {
        puVar9 = puVar9 + 1;
        *puVar9 = 0;
        lVar16 = lVar16 + -1;
      } while (lVar16 != 0);
      local_100 = 0x33;
      local_fc = piVar15[0x199];
      func_0x82d53c70(iVar7,&local_100);
    }
  }
  return;
}

