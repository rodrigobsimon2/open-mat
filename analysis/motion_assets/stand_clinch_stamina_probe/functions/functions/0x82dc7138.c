// rea decompile_all
// name: FUN_82dc7138
// address: 0x82dc7138
// body: available
// range: 0x82dc7138-0x82dc7d1f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e777e37d4d34669d369abb5f222af39f92465c7d54dec84727be97bc6f8813c1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82dc727c to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc73a4 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc76c8 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc7784 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc7828 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc791c to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc7984 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc79f4 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc7b30 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc7d1c to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stand_clinch_stamina_probe/seeds.tsv (sha256 d670df2587af8120b1eeddd619446942c6b1c349362354250199478f68fbc63f: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler fai
// limitations_truncated: true; decompile-index.json keeps the complete list
// pseudocode: provider-specific; not original source


void FUN_82dc7138(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  short sVar1;
  undefined4 *puVar6;
  char cVar12;
  int iVar7;
  int iVar8;
  longlong lVar2;
  int iVar9;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined4 uVar10;
  ulonglong uVar5;
  int iVar11;
  undefined4 *puVar13;
  double dVar14;
  undefined8 in_stack_00000020;
  undefined4 uStack00000028;
  undefined4 uStack0000002c;
  undefined8 in_stack_00000030;
  undefined4 uStack00000038;
  undefined4 uStack0000003c;
  undefined8 in_stack_00000040;
  undefined8 in_stack_00000048;
  undefined4 in_stack_00000068;
  undefined4 in_stack_0000006c;
  undefined4 in_stack_00000074;
  int in_stack_0000007c;
  undefined1 auStack_118 [40];
  ulonglong local_f0;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8 [10];
  undefined1 auStack_b0 [176];
  
  puVar6 = (undefined4 *)FUN_82efc8f0();
  dVar14 = 0.0;
  puVar6[4] = 0;
  puVar6[7] = 0;
  puVar6[0x16] = 0;
  puVar6[2] = 0;
  puVar6[0x17] = 0;
  *puVar6 = 0xffffffff;
  puVar6[1] = 2;
  puVar6[3] = 0xffffffff;
  puVar6[5] = 0;
  puVar6[6] = 0;
  puVar6[8] = 8;
  puVar6[9] = 1;
  puVar6[10] = 0;
  puVar6[0xb] = 0xffffffff;
  puVar6[0xc] = 0;
  puVar6[0xd] = 0;
  puVar6[0xe] = 0;
  puVar6[0xf] = 0xffffffff;
  puVar6[0x10] = 0xffffffff;
  puVar6[0x11] = 0xffffffff;
  puVar6[0x12] = 0;
  puVar6[0x13] = 0;
  puVar6[0x14] = 0x10;
  puVar6[0x15] = 0;
  puVar6[0x18] = 4;
  in_stack_00000020 = param_3;
  _uStack00000028 = param_4;
  in_stack_00000030 = param_5;
  _uStack00000038 = param_6;
  in_stack_00000040 = param_7;
  in_stack_00000048 = param_8;
  cVar12 = func_0x82b6f5d8(&stack0x00000020);
  if (cVar12 == '\0') {
    iVar11 = (int)param_2;
    iVar7 = func_0x82dc62f8(*(undefined4 *)(iVar11 + 4),7,1,1);
    iVar8 = func_0x822c1278(*(undefined4 *)(iVar11 + 4),&stack0x00000020);
    iVar9 = in_stack_0000007c;
    if (iVar8 != 0) {
      sVar1 = *(short *)(iVar8 + 8);
      if (((sVar1 == 0x1f6) || (sVar1 == 0x202)) || (sVar1 == 0x20d)) {
        iVar8 = *(int *)(iVar11 + 4);
        if (iVar7 != 0) {
          *(undefined4 *)(iVar8 + 0x3c08) = 1;
          *(undefined4 *)(iVar8 + 0x3c04) = in_stack_00000074;
          FUN_82efc940(puVar6);
          return;
        }
        if (*(int *)(iVar8 + 0x3c08) == 1) {
          *(undefined4 *)(iVar8 + 0x3c04) = 0xffffffff;
          *(undefined4 *)(iVar8 + 0x3c08) = 0;
        }
        iVar7 = *(int *)(iVar11 + 4);
        iVar8 = *(int *)(iVar7 + 0x3040);
        if ((iVar8 != 0) && (in_stack_0000006c = 1, in_stack_0000007c == 0)) {
          func_0x82c06cc0(dVar14,*(undefined4 *)(iVar7 + 0x6ecc),&stack0x00000020,1,
                          *(undefined4 *)(iVar7 + 0x3040),10,0xffffffffffffffff);
          iVar7 = *(int *)(iVar11 + 4);
          *(undefined4 *)(iVar7 + 0x5160) = *(undefined4 *)(iVar7 + 0x5158);
          FUN_82efcac0(iVar7 + 0x5164,&stack0x00000020,0x50);
        }
        puVar6[0x14] = 10;
        FUN_82efcac0(puVar6,&stack0x00000020,0x50);
        lVar2 = func_0x82efa278(iVar8);
        puVar6[0x18] = 2;
        puVar6[0x17] = uStack0000003c;
        uVar10 = *(undefined4 *)(iVar11 + 4);
        puVar6[0x15] = (-(uint)(lVar2 != 0) & 5) + 1;
        dVar14 = (double)func_0x82b98d58(uVar10,10);
        puVar6[0x16] = (float)dVar14;
        if (iVar9 == 0) {
          if (iVar8 != 0) {
            lVar2 = func_0x82efa230(iVar8);
            iVar9 = (uint)(lVar2 != 0) * 0x10 +
                    *(int *)((puVar6[0x14] + 0x1bbb) * 4 + *(int *)(iVar11 + 4));
            *(undefined4 *)(iVar9 + 0x10a8) = 0;
            *(undefined4 *)(iVar9 + 0x10ac) = 0;
          }
          func_0x82dc1270(param_2,*(undefined4 *)(iVar11 + 4),&stack0x00000020);
          FUN_82efc940(puVar6);
          return;
        }
      }
      else if (((sVar1 == 0x1fa) || (sVar1 == 0x203)) ||
              ((sVar1 == 0x204 || ((sVar1 == 0x201 || (sVar1 == 0x209)))))) {
        iVar9 = func_0x82ba1240(*(undefined4 *)(iVar11 + 4),&stack0x00000020,10);
        if (iVar9 != 0) {
          _uStack00000028 = CONCAT44(10,uStack0000002c);
        }
        uVar10 = (**(code **)(**(int **)(iVar11 + 4) + 0x180))();
        _uStack00000038 = CONCAT44(uVar10,uStack0000003c);
        in_stack_00000068 = 1;
        _uStack00000028 = CONCAT44(uStack00000028,*(undefined4 *)(*(int *)(iVar11 + 4) + 0x664));
        if (in_stack_0000007c == 0) {
          iVar9 = func_0x82c8be48(*(int *)(iVar11 + 4));
          uVar3 = func_0x82d72fa0(*(undefined4 *)(*(int *)(iVar11 + 4) + 0x5158));
          func_0x82dcf280(iVar9,uVar3);
          uVar3 = 0;
          if (*(short *)(iVar8 + 10) == 0x1fb) {
            uVar3 = 3;
          }
          else {
            sVar1 = *(short *)(iVar8 + 8);
            if ((sVar1 == 0x203) || (sVar1 == 0x204)) {
              uVar3 = 1;
            }
            else if (((sVar1 == 0x201) || (sVar1 == 0x209)) || (sVar1 == 0x202)) {
              uVar3 = 2;
            }
            else if (sVar1 == 0x1fa) {
              uVar3 = 0;
            }
          }
          func_0x82dd4388(iVar9,uVar3,&stack0x00000020,0);
          if (DAT_8333a5a0 == 1) {
            iVar7 = func_0x82dafba0(iVar9);
            if (iVar7 == 0) {
              iVar7 = func_0x822c1278(*(undefined4 *)(iVar11 + 4),&stack0x00000020);
              if (((iVar7 == 0) || (*(short *)(iVar7 + 10) != 500)) &&
                 ((iVar7 = func_0x822c1278(*(undefined4 *)(iVar11 + 4),&stack0x00000020), iVar7 == 0
                  || (*(short *)(iVar7 + 10) != 0x1fb)))) {
                func_0x82e61c40(iVar9 + 0x74,*(undefined4 *)(iVar11 + 4),in_stack_00000074);
              }
              else {
                func_0x82e61c40(iVar9 + 0x74,*(undefined4 *)(iVar11 + 4),0);
              }
            }
            else {
              func_0x82dcf210(iVar9,*(undefined4 *)(iVar11 + 4),in_stack_00000074);
            }
          }
          else {
            iVar7 = *(int *)(iVar11 + 4);
            *(undefined4 *)(iVar7 + 0x5160) = *(undefined4 *)(iVar7 + 0x5158);
            FUN_82efcac0(iVar7 + 0x5164,&stack0x00000020,0x50);
            *(undefined4 *)(iVar9 + 0x170) = 1;
          }
          *(undefined4 *)(iVar9 + 0x18c) = 0;
        }
        puVar6[0x14] = 10;
        FUN_82efcac0(puVar6,&stack0x00000020,0x50);
        puVar6[0x15] = 1;
        puVar6[0x18] = 2;
        dVar14 = (double)func_0x82b98d58(*(undefined4 *)(iVar11 + 4),10);
        puVar6[0x16] = (float)dVar14;
      }
      else {
        if ((*(short *)(iVar8 + 4) == 4) || (*(short *)(iVar8 + 4) == 0x195)) {
          iVar9 = func_0x82b9c8a8(*(undefined4 *)(iVar11 + 4),&stack0x00000020);
          if ((iVar9 != 0) && ((*(uint *)(iVar9 + 0x24) & 0xc0) != 0)) {
            _uStack00000038 = CONCAT44((uint)LZCOUNT(uStack00000038) >> 5,uStack0000003c);
          }
          in_stack_0000006c = 1;
          if (in_stack_0000007c == 0) {
            func_0x82c06cc0(dVar14,*(undefined4 *)(*(int *)(iVar11 + 4) + 0x6ecc),&stack0x00000020,7
                            ,0,0xffffffffffffffff,0xffffffffffffffff);
            iVar9 = func_0x82dc5ef8(*(undefined4 *)(iVar11 + 4));
            if (((iVar9 != 0) || (iVar9 = func_0x82dc6040(*(undefined4 *)(iVar11 + 4)), iVar9 != 0))
               || (iVar9 = func_0x82dc61a0(*(undefined4 *)(iVar11 + 4)), iVar9 != 0)) {
              func_0x82baa568(*(undefined4 *)(iVar11 + 4),10,0);
              iVar9 = func_0x82c8be48(*(undefined4 *)(iVar11 + 4));
              func_0x82dd2d48(iVar9,2);
              func_0x82e62060(iVar9 + 0x120);
              *(undefined4 *)(iVar9 + 0x14c) = 3;
            }
            uVar10 = *(undefined4 *)(iVar11 + 4);
            uVar3 = func_0x82c8be58(uVar10);
            func_0x82c8ba38(uVar3,uVar10,&stack0x00000020);
            uVar3 = func_0x82c8be58(*(undefined4 *)(iVar11 + 4));
            func_0x828fbb08(uVar3,1);
            uVar3 = func_0x82c88220(1,*(undefined4 *)(iVar11 + 4),iVar8);
            uVar4 = func_0x82c8be58(*(undefined4 *)(iVar11 + 4));
            func_0x82c888b0(uVar4,uVar3);
            uVar4 = func_0x82c8be58(*(undefined4 *)(iVar11 + 4));
            func_0x82c888a0(uVar4,uVar3);
            uVar10 = *(undefined4 *)(iVar11 + 4);
            FUN_82efcac0(auStack_b0,&stack0x00000020,0x50);
            lVar2 = func_0x82c8be58(uVar10);
            FUN_82efcac0(lVar2 + 0x154,auStack_b0,0x50);
            uVar10 = func_0x82c885f8(*(undefined4 *)(iVar11 + 4),&stack0x00000020);
            iVar9 = func_0x82c8be58(*(undefined4 *)(iVar11 + 4));
            *(undefined4 *)(iVar9 + 0x144) = uVar10;
            FUN_82efcac0(auStack_118,&stack0x00000048,0x28);
            func_0x82dc3888(auStack_b0,param_2,*(undefined4 *)(iVar11 + 4),in_stack_00000020,
                            _uStack00000028,in_stack_00000030,_uStack00000038,in_stack_00000040);
            if (DAT_83574a68 != 0) {
              iVar9 = (**(code **)(**(int **)(iVar11 + 4) + 0xbc))();
              if ((-1 < iVar9) && (iVar9 < 2)) {
                if (*(int *)((iVar9 + 1) * 4 + DAT_83574a68) != 0) {
                  iVar9 = (**(code **)(**(int **)(iVar11 + 4) + 0xbc))();
                  if ((iVar9 < 0) || (1 < iVar9)) {
                    uVar10 = 0;
                  }
                  else {
                    uVar10 = *(undefined4 *)((iVar9 + 1) * 4 + DAT_83574a68);
                  }
                  func_0x82bb59f8(uVar10,6,0);
                }
              }
            }
            iVar9 = *(int *)(iVar11 + 4);
            *(undefined4 *)(iVar9 + 0x5160) = *(undefined4 *)(iVar9 + 0x5158);
            FUN_82efcac0(iVar9 + 0x5164,&stack0x00000020,0x50);
            iVar9 = func_0x822c1278(*(undefined4 *)(iVar11 + 4),&stack0x00000020);
            if (((iVar9 == 0) || ((*(short *)(iVar9 + 2) != 6 && (*(short *)(iVar9 + 2) != 7)))) &&
               (uVar5 = func_0x82dbc6a8(*(undefined4 *)(*(int *)(iVar11 + 4) + 0x5528)),
               (uVar5 & 0xffffffff) != 0)) {
              FUN_82efcac0(auStack_b0,&stack0x00000020,0x50);
              FUN_82efcac0(uVar5 + 0x1f0,auStack_b0,0x50);
            }
          }
          puVar6[0x14] = 0x10;
          FUN_82efcac0(puVar6,&stack0x00000020,0x50);
          puVar6[0x15] = 0;
          FUN_82efc940(puVar6);
          return;
        }
        if (sVar1 == 0x206) {
          iVar9 = func_0x82ba1240(*(undefined4 *)(iVar11 + 4),&stack0x00000020,10);
          if (iVar9 != 0) {
            _uStack00000028 = CONCAT44(10,uStack0000002c);
          }
          uVar10 = (**(code **)(**(int **)(iVar11 + 4) + 0x180))();
          _uStack00000038 = CONCAT44(uVar10,uStack0000003c);
          in_stack_0000006c = 1;
          if (in_stack_0000007c == 0) {
            func_0x82c06cc0(dVar14,*(undefined4 *)(*(int *)(iVar11 + 4) + 0x6ecc),&stack0x00000020,8
                            ,0,10,0xffffffffffffffff);
            iVar11 = *(int *)(iVar11 + 4);
            *(undefined4 *)(iVar11 + 0x5160) = *(undefined4 *)(iVar11 + 0x5158);
            FUN_82efcac0(iVar11 + 0x5164,&stack0x00000020,0x50);
          }
          puVar6[0x14] = 10;
          FUN_82efcac0(puVar6,&stack0x00000020,0x50);
          puVar6[0x15] = 0;
          puVar6[0x18] = 0;
          FUN_82efc940(puVar6);
          return;
        }
        if ((sVar1 == 0x1fc) || (sVar1 == 0x1fd)) {
          uVar10 = (**(code **)(**(int **)(iVar11 + 4) + 0x180))();
          _uStack00000038 = CONCAT44(uVar10,uStack0000003c);
          if (in_stack_0000007c == 0) {
            iVar9 = *(int *)(iVar11 + 4);
            *(undefined4 *)(iVar9 + 0x5160) = *(undefined4 *)(iVar9 + 0x5158);
            FUN_82efcac0(iVar9 + 0x5164,&stack0x00000020,0x50);
            func_0x82b98eb0(*(undefined4 *)(iVar11 + 4),0x198,1,0,0);
          }
          puVar6[0x14] = 10;
          FUN_82efcac0(puVar6,&stack0x00000020,0x50);
          dVar14 = (double)func_0x82b98d58(*(undefined4 *)(iVar11 + 4),10);
          puVar6[0x16] = (float)dVar14;
          puVar6[0x15] = 1;
          FUN_82efc940(puVar6);
          return;
        }
        if (sVar1 == 0x208) {
          if (((double)*(float *)(*(int *)(iVar11 + 4) + 0x3b88) <= dVar14) && (DAT_8333b5e8 == 0))
          {
            uVar3 = func_0x82d861c8(*(undefined4 *)(*(int *)(iVar11 + 4) + 0x552c),6);
            func_0x82b7fe00(auStack_b0,&stack0x00000020,uVar3);
            uVar10 = (**(code **)(**(int **)(iVar11 + 4) + 0x180))();
            _uStack00000038 = CONCAT44(uVar10,uStack0000003c);
            if ((in_stack_0000007c == 0) &&
               (((iVar9 = func_0x82dc5ef8(*(undefined4 *)(iVar11 + 4)), iVar9 != 0 ||
                 (iVar9 = func_0x82dc6040(*(undefined4 *)(iVar11 + 4)), iVar9 != 0)) ||
                (iVar9 = func_0x82dc61a0(*(undefined4 *)(iVar11 + 4)), iVar9 != 0)))) {
              func_0x82baa568(*(undefined4 *)(iVar11 + 4),10,0);
              iVar11 = func_0x82c8be48(*(undefined4 *)(iVar11 + 4));
              func_0x82dd2d48(iVar11,2);
              func_0x82e62060(iVar11 + 0x120);
              *(undefined4 *)(iVar11 + 0x14c) = 3;
            }
            puVar6[0x14] = 0x10;
            FUN_82efcac0(puVar6,&stack0x00000020,0x50);
            FUN_82efc940(puVar6);
            return;
          }
        }
        if (sVar1 == 0x1f5) {
LAB_82dc794c:
          uVar10 = (**(code **)(**(int **)(iVar11 + 4) + 0x180))();
          _uStack00000038 = CONCAT44(uVar10,uStack0000003c);
          puVar6[0x14] = 0x10;
          FUN_82efcac0(puVar6,&stack0x00000020,0x50);
          FUN_82efc940(puVar6);
          return;
        }
        if (sVar1 == 500) {
          iVar9 = func_0x822c2840(*(undefined4 *)(iVar11 + 4));
          if ((iVar9 != 0) && (*(short *)(iVar9 + 8) == 0x1f5)) goto LAB_82dc794c;
        }
        else if (sVar1 == 0x20b) {
          iVar9 = func_0x82dbfd80(param_2,*(undefined4 *)(iVar11 + 4));
          if (iVar9 == 0) {
            uVar10 = (**(code **)(**(int **)(iVar11 + 4) + 0x180))();
            _uStack00000038 = CONCAT44(uVar10,uStack0000003c);
            puVar6[0x14] = 8;
            FUN_82efcac0(puVar6,&stack0x00000020,0x50);
            dVar14 = (double)func_0x82b98d58(*(undefined4 *)(iVar11 + 4),8);
            puVar6[0x16] = (float)dVar14;
            puVar6[0x15] = 0;
            puVar6[0x18] = 0;
            FUN_82efc940(puVar6);
            return;
          }
        }
        else if (sVar1 == 0x20c) {
          uVar10 = (**(code **)(**(int **)(iVar11 + 4) + 0x180))();
          _uStack00000038 = CONCAT44(uVar10,uStack0000003c);
          if ((in_stack_0000007c == 0) &&
             (iVar9 = func_0x82b9c8a8(*(undefined4 *)(iVar11 + 4),&stack0x00000020), iVar9 != 0)) {
            dVar14 = (double)func_0x82ef2470();
            local_f0 = (ulonglong)*(ushort *)(iVar9 + 0x28) & 0x7f;
            FUN_82c79db8((double)(float)(dVar14 * -1.0),(double)((float)local_f0 * 0.01),
                         *(undefined4 *)(iVar11 + 4));
          }
          func_0x82b98eb0(*(undefined4 *)(iVar11 + 4),0x198,0,0,0);
          func_0x82ec55c0(param_2);
          func_0x82c8be48();
          func_0x82dd0dc8();
          puVar6[0x14] = 10;
          FUN_82efcac0(puVar6,&stack0x00000020,0x50);
          dVar14 = (double)func_0x82b98d58(*(undefined4 *)(iVar11 + 4),10);
          puVar6[0x16] = (float)dVar14;
          puVar6[0x15] = 0;
          puVar6[0x18] = 0;
          iVar9 = DAT_835329a0;
          if (DAT_835329a0 != 0) {
            puVar13 = local_d8;
            local_d8[0] = 0;
            lVar2 = 8;
            do {
              puVar13 = puVar13 + 1;
              *puVar13 = 0;
              lVar2 = lVar2 + -1;
            } while (lVar2 != 0);
            local_e0 = 0x36;
            local_dc = *(undefined4 *)(*(int *)(iVar11 + 4) + 0x664);
            func_0x82d53c70(iVar9,&local_e0);
            FUN_82efc940(puVar6);
            return;
          }
        }
      }
    }
  }
  FUN_82efc940(puVar6);
  return;
}

