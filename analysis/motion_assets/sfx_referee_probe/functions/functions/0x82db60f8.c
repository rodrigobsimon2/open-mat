// rea decompile_all
// name: FUN_82db60f8
// address: 0x82db60f8
// body: available
// range: 0x82db60f8-0x82db6bcb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 *
FUN_82db60f8(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
            undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  short sVar1;
  int iVar2;
  uint *puVar3;
  int *piVar4;
  bool bVar5;
  undefined4 *puVar7;
  char cVar13;
  int iVar8;
  int iVar9;
  uint uVar10;
  longlong lVar6;
  undefined4 uVar11;
  int iVar12;
  undefined8 uVar14;
  bool bVar15;
  undefined4 *puVar16;
  double dVar17;
  double dVar18;
  undefined8 in_stack_00000020;
  int iStack00000028;
  undefined4 uStack0000002c;
  undefined8 in_stack_00000030;
  undefined8 in_stack_00000038;
  undefined8 in_stack_00000040;
  undefined8 in_stack_00000048;
  undefined4 in_stack_00000068;
  undefined4 in_stack_0000006c;
  int in_stack_00000074;
  int in_stack_0000007c;
  uint local_b0 [2];
  ulonglong local_a8;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98 [38];
  
  puVar7 = (undefined4 *)FUN_82efc8ec();
  dVar18 = 0.0;
  puVar7[4] = 0;
  puVar7[7] = 0;
  puVar7[0x15] = 0;
  puVar7[0x16] = 0x41000000;
  puVar7[5] = 0;
  puVar7[0x18] = 0;
  puVar7[6] = 0;
  puVar7[8] = 8;
  puVar7[9] = 1;
  puVar7[0x12] = 0;
  puVar7[0x13] = 0;
  *puVar7 = 0xffffffff;
  puVar7[1] = 2;
  puVar7[2] = 0;
  puVar7[3] = 0xffffffff;
  puVar7[10] = 0;
  puVar7[0xd] = 0;
  puVar7[0xb] = 0xffffffff;
  puVar7[0xc] = 0;
  puVar7[0xe] = 0;
  puVar7[0xf] = 0xffffffff;
  puVar7[0x10] = 0xffffffff;
  puVar7[0x11] = 0xffffffff;
  puVar7[0x14] = 0x10;
  puVar7[0x17] = 0;
  puVar7[0x19] = 4;
  in_stack_00000020 = param_3;
  _iStack00000028 = param_4;
  in_stack_00000030 = param_5;
  in_stack_00000038 = param_6;
  in_stack_00000040 = param_7;
  in_stack_00000048 = param_8;
  cVar13 = func_0x82b6f5d8(&stack0x00000020);
  if (cVar13 != '\0') {
    return puVar7;
  }
  piVar4 = (int *)param_2;
  bVar5 = false;
  iVar8 = func_0x82b9ed88(piVar4[1],0xb,1,1);
  if (((iVar8 != 0) && (iVar8 = func_0x82b8f880(piVar4[1],0xb), iVar8 != 0)) &&
     ((*(short *)(iVar8 + 10) == 0x268 || (*(short *)(iVar8 + 10) == 0x26c)))) {
    bVar5 = true;
  }
  iVar8 = *(int *)(piVar4[1] + 0x3c7c);
  iVar9 = func_0x822c1278(piVar4[1],&stack0x00000020);
  iVar12 = in_stack_00000074;
  if (iVar9 == 0) {
    return puVar7;
  }
  sVar1 = *(short *)(iVar9 + 10);
  if (sVar1 == 0x25c) {
    iVar9 = piVar4[1];
    bVar15 = false;
    if ((((iVar9 != -0x563e) && (*(short *)(iVar9 + 0x5648) == 0x26e)) &&
        (iVar2 = *(int *)(*(int *)(iVar9 + 0x6ee4) + 0x4c0), iVar2 != 0)) &&
       ((puVar3 = *(uint **)(iVar2 + 0x14), puVar3 != (uint *)0x0 &&
        ((ulonglong)*puVar3 / 0x2400000 == 1)))) {
      bVar15 = true;
    }
    if (bVar5) {
      *(int *)(iVar9 + 0x3c9c) = in_stack_00000074;
      *(undefined4 *)(iVar9 + 0x3ca0) = 3;
      if (!bVar15) {
        return puVar7;
      }
LAB_82db62dc:
      iVar9 = func_0x82b9a478(piVar4[1],0);
      if ((iVar9 == 0) && (iVar9 = (**(code **)(*piVar4 + 0xfc))(param_2), iVar9 != 0)) {
        uVar10 = (**(code **)(*piVar4 + 0x11c))(param_2);
        iVar9 = piVar4[1];
        if (uVar10 != (iVar8 != 0)) {
          *(int *)(iVar9 + 0x3c9c) = iVar12;
          goto LAB_82db6338;
        }
        if ((*(int *)(iVar9 + 0x3ca0) == 2) || (*(int *)(iVar9 + 0x3ca0) == 1)) {
          *(undefined4 *)(iVar9 + 0x3c9c) = 0xffffffff;
          *(undefined4 *)(iVar9 + 0x3ca0) = 0;
        }
      }
    }
    else if (bVar15) goto LAB_82db62dc;
    iVar8 = *(int *)(piVar4[1] + 0x3040);
    iVar9 = func_0x82ec55c0(param_2);
    iVar12 = in_stack_0000007c;
    if (*(int *)(iVar9 + 0x38bc) == 0) {
      if (in_stack_0000007c == 0) {
        func_0x82c06cc0(dVar18,*(undefined4 *)(piVar4[1] + 0x6ecc),&stack0x00000020,2,
                        *(undefined4 *)(piVar4[1] + 0x3040),10,0xffffffffffffffff);
      }
      in_stack_0000006c = 1;
    }
    if (iVar12 == 0) {
      iVar9 = piVar4[1];
      *(undefined4 *)(iVar9 + 0x5160) = *(undefined4 *)(iVar9 + 0x5158);
      FUN_82efcac0(iVar9 + 0x5164,&stack0x00000020,0x50);
    }
    dVar17 = (double)in_stack_00000038._4_4_;
    if (dVar18 < dVar17) {
      in_stack_00000048 = CONCAT44(6,in_stack_00000048._4_4_);
    }
    if (iVar12 == 0) {
      *(undefined4 *)(piVar4[1] + 0x3cb0) = 0;
    }
    puVar7[0x14] = 10;
    FUN_82efcac0(puVar7,&stack0x00000020,0x50);
    puVar7[0x15] = (float)dVar17;
    dVar18 = (double)func_0x82b98d58(piVar4[1],10);
    puVar7[0x18] = (float)dVar18;
    puVar7[0x17] = 0;
    puVar7[0x19] = 0;
    if ((iVar12 == 0) && (iVar8 != 0)) {
      lVar6 = func_0x82efa230(iVar8);
      iVar8 = (uint)(lVar6 != 0) * 0x10 + *(int *)((puVar7[0x14] + 0x1bbb) * 4 + piVar4[1]);
      *(undefined4 *)(iVar8 + 0x10a8) = 0;
      *(undefined4 *)(iVar8 + 0x10ac) = 0;
    }
  }
  else {
    if ((sVar1 == 0x25e) || (sVar1 == 0x26e)) {
      bVar15 = iVar8 == 1;
      local_a8 = 0xa0000000b;
      iVar12 = *(int *)((int)&local_a8 + (uint)bVar15 * 4);
      iVar9 = func_0x82ba1240(piVar4[1],&stack0x00000020,iVar12);
      iStack00000028 = iVar12;
      if (iVar9 == 0) {
        iStack00000028 = *(int *)((int)&local_a8 + ((uint)bVar15 << 2 ^ 4));
        func_0x82ba1240(piVar4[1],&stack0x00000020);
      }
      uVar11 = (**(code **)(*(int *)piVar4[1] + 0x180))();
      iVar9 = piVar4[1];
      in_stack_00000038 = CONCAT44(uVar11,in_stack_00000038._4_4_);
      in_stack_00000068 = 1;
      uStack0000002c = *(undefined4 *)(iVar9 + 0x664);
      if (bVar5) {
        *(undefined4 *)(iVar9 + 0x3ca0) = 3;
        *(int *)(iVar9 + 0x3c9c) = in_stack_00000074;
        return puVar7;
      }
      iVar9 = func_0x82b9a478(iVar9,0);
      if ((iVar9 != 0) || (iVar9 = (**(code **)(*piVar4 + 0xfc))(param_2), iVar9 == 0)) {
LAB_82db65e8:
        if (in_stack_0000007c == 0) {
          local_b0[0] = (uint)bVar15;
          iVar8 = func_0x82c8be48(piVar4[1]);
          func_0x82dd4388(iVar8,0,&stack0x00000020,local_b0);
          if (DAT_8333a5a0 == 1) {
            iVar12 = func_0x82dafba0(iVar8);
            if (iVar12 == 0) {
              func_0x82e61c40(iVar8 + 0x74,piVar4[1],in_stack_00000074);
            }
            else {
              func_0x82dcf210(iVar8);
            }
          }
          else {
            iVar12 = piVar4[1];
            *(undefined4 *)(iVar12 + 0x5160) = *(undefined4 *)(iVar12 + 0x5158);
            FUN_82efcac0(iVar12 + 0x5164,&stack0x00000020,0x50);
            *(undefined4 *)(iVar8 + 0x170) = 1;
          }
        }
        puVar7[0x14] = 10;
        FUN_82efcac0(puVar7,&stack0x00000020,0x50);
        puVar7[0x17] = 0;
        puVar7[0x19] = 0;
        dVar18 = (double)func_0x82b98d58(piVar4[1],10);
        puVar7[0x18] = (float)dVar18;
        return puVar7;
      }
      iVar9 = piVar4[1];
      if (iStack00000028 == iVar12) {
        if ((*(int *)(iVar9 + 0x3ca0) == 2) || (*(int *)(iVar9 + 0x3ca0) == 1)) {
          *(undefined4 *)(iVar9 + 0x3c9c) = 0xffffffff;
          *(undefined4 *)(iVar9 + 0x3ca0) = 0;
        }
        goto LAB_82db65e8;
      }
    }
    else {
      if ((sVar1 != 0x25f) && (sVar1 != 0x26b)) {
        if (sVar1 == 0x25b) {
          uVar10 = piVar4[1];
          bVar15 = false;
          if (((((ulonglong)uVar10 != 0xffffffffffffa9c2) && (*(short *)(uVar10 + 0x5648) == 0x26e))
              && (iVar8 = *(int *)(*(int *)(uVar10 + 0x6ee4) + 0x4c0), iVar8 != 0)) &&
             ((puVar3 = *(uint **)(iVar8 + 0x14), puVar3 != (uint *)0x0 &&
              ((ulonglong)*puVar3 / 0x2400000 == 1)))) {
            bVar15 = true;
          }
          if (bVar5) {
            *(int *)(uVar10 + 0x3c9c) = in_stack_00000074;
            *(undefined4 *)(uVar10 + 0x3ca0) = 3;
            if (!bVar15) {
              return puVar7;
            }
          }
          uVar11 = (**(code **)(*(int *)piVar4[1] + 0x180))();
          in_stack_00000038 = CONCAT44(uVar11,in_stack_00000038._4_4_);
          uVar14 = 1;
          iVar8 = iStack00000028 / 10 + (iStack00000028 >> 0x1f);
          iVar8 = iStack00000028 + (iVar8 - (iVar8 >> 0x1f)) * -10;
          if ((iVar8 == 3) || (iVar8 == 4)) {
            uVar14 = 0;
          }
          if (in_stack_0000007c != 0) {
            return puVar7;
          }
          iVar8 = func_0x82b9f008(piVar4[1],8,&stack0x00000020,uVar14,0);
          if (iVar8 != 0) {
            return puVar7;
          }
          if ((*(int *)(piVar4[1] + 0x3c1c) == 0) || (*(int *)(piVar4[1] + 0x3c70) != iVar12)) {
            func_0x82ec55c0(param_2);
            iVar8 = func_0x82ba4bd8();
            if (iVar8 != 0) {
              iVar8 = func_0x82ec55c0(param_2);
              *(undefined4 *)(iVar8 + 0x3cb0) = 1;
            }
          }
          FUN_82efcac0((ulonglong)(uint)piVar4[1] + 0x3c20,&stack0x00000020,0x50);
          *(undefined4 *)(piVar4[1] + 0x3c1c) = 1;
          *(int *)(piVar4[1] + 0x3c70) = iVar12;
          piVar4[0x18] = 1;
          return puVar7;
        }
        if (sVar1 == 0x259) {
          uVar11 = (**(code **)(*(int *)piVar4[1] + 0x180))();
          in_stack_00000038 = CONCAT44(uVar11,in_stack_00000038._4_4_);
          puVar7[0x14] = 0x10;
          FUN_82efcac0(puVar7,&stack0x00000020,0x50);
          return puVar7;
        }
        if (sVar1 != 0x26d) {
          return puVar7;
        }
        iVar12 = func_0x82b9a478(piVar4[1],0);
        if ((iVar12 == 0) && (iVar12 = (**(code **)(*piVar4 + 0xfc))(param_2), iVar12 != 0)) {
          iVar12 = piVar4[1];
          if (iVar8 == 1) {
            *(undefined4 *)(iVar12 + 0x3ca0) = 1;
            *(int *)(iVar12 + 0x3c9c) = in_stack_00000074;
            return puVar7;
          }
          if (*(int *)(iVar12 + 0x3ca0) == 1) {
            *(undefined4 *)(iVar12 + 0x3c9c) = 0xffffffff;
            *(undefined4 *)(iVar12 + 0x3ca0) = 0;
          }
        }
        uVar11 = (**(code **)(*(int *)piVar4[1] + 0x180))();
        in_stack_00000038 = CONCAT44(uVar11,in_stack_00000038._4_4_);
        if ((in_stack_0000007c == 0) &&
           (iVar8 = func_0x82b9c8a8(piVar4[1],&stack0x00000020), iVar8 != 0)) {
          dVar18 = (double)func_0x82ef2470();
          local_a8 = (ulonglong)*(ushort *)(iVar8 + 0x28) & 0x7f;
          func_0x82c79db8((double)(float)(dVar18 * -1.0),(double)((float)local_a8 * 0.01),piVar4[1])
          ;
        }
        func_0x82b98eb0(piVar4[1],0x198,0,0,0);
        func_0x82ec55c0(param_2);
        func_0x82c8be48();
        func_0x82dd0dc8();
        puVar7[0x14] = 10;
        FUN_82efcac0(puVar7,&stack0x00000020,0x50);
        dVar18 = (double)func_0x82b98d58(piVar4[1],10);
        puVar7[0x18] = (float)dVar18;
        puVar7[0x17] = 0;
        puVar7[0x19] = 0;
        iVar8 = DAT_835329a0;
        if (DAT_835329a0 == 0) {
          return puVar7;
        }
        puVar16 = local_98;
        local_98[0] = 0;
        lVar6 = 8;
        do {
          puVar16 = puVar16 + 1;
          *puVar16 = 0;
          lVar6 = lVar6 + -1;
        } while (lVar6 != 0);
        local_a0 = 0x36;
        local_9c = *(undefined4 *)(piVar4[1] + 0x664);
        func_0x82d53c70(iVar8,&local_a0);
        return puVar7;
      }
      local_a8 = 0xa0000000b;
      iVar12 = *(int *)((int)&local_a8 + (uint)(iVar8 == 1) * 4);
      iVar9 = func_0x82ba1240(piVar4[1],&stack0x00000020,iVar12);
      iStack00000028 = iVar12;
      if (iVar9 == 0) {
        iStack00000028 = *(int *)((int)&local_a8 + ((uint)(iVar8 == 1) << 2 ^ 4));
        func_0x82ba1240(piVar4[1],&stack0x00000020);
      }
      uVar11 = (**(code **)(*(int *)piVar4[1] + 0x180))();
      in_stack_00000038 = CONCAT44(uVar11,in_stack_00000038._4_4_);
      in_stack_0000006c = 1;
      if (bVar5) {
        iVar8 = piVar4[1];
        *(undefined4 *)(iVar8 + 0x3ca0) = 3;
        *(int *)(iVar8 + 0x3c9c) = in_stack_00000074;
        return puVar7;
      }
      iVar9 = func_0x82b9a478(piVar4[1],0);
      if ((iVar9 != 0) || (iVar9 = (**(code **)(*piVar4 + 0xfc))(param_2), iVar9 == 0)) {
LAB_82db67d8:
        if (in_stack_0000007c == 0) {
          func_0x82c06cc0(dVar18,*(undefined4 *)(piVar4[1] + 0x6ecc),&stack0x00000020,8,0,10,
                          0xffffffffffffffff);
          iVar8 = piVar4[1];
          *(undefined4 *)(iVar8 + 0x5160) = *(undefined4 *)(iVar8 + 0x5158);
          FUN_82efcac0(iVar8 + 0x5164,&stack0x00000020,0x50);
        }
        puVar7[0x14] = 10;
        FUN_82efcac0(puVar7,&stack0x00000020,0x50);
        puVar7[0x17] = 0;
        puVar7[0x19] = 0;
        dVar18 = (double)func_0x82b98d58(piVar4[1],10);
        puVar7[0x18] = (float)dVar18;
        return puVar7;
      }
      iVar9 = piVar4[1];
      if (iStack00000028 == iVar12) {
        if ((*(int *)(iVar9 + 0x3ca0) == 2) || (*(int *)(iVar9 + 0x3ca0) == 1)) {
          *(undefined4 *)(iVar9 + 0x3c9c) = 0xffffffff;
          *(undefined4 *)(iVar9 + 0x3ca0) = 0;
        }
        goto LAB_82db67d8;
      }
    }
    *(int *)(iVar9 + 0x3c9c) = in_stack_00000074;
LAB_82db6338:
    if (iVar8 == 0) {
      *(undefined4 *)(iVar9 + 0x3ca0) = 2;
    }
    else {
      *(undefined4 *)(iVar9 + 0x3ca0) = 1;
    }
  }
  return puVar7;
}

