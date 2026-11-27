// rea decompile_all
// name: FUN_82dd2d48
// address: 0x82dd2d48
// body: available
// range: 0x82dd2d48-0x82dd41fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f9e449f45f1bf6a48c896e9ee782add0d5696af803c63becbc2ebd0dff84b838
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_start_probe/seeds.tsv (sha256 65ec5b98343352bc572fae4db2d2628c8aa18f1605fb9a2fc734f5bf25241171: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82dd2d48(undefined8 param_1,ulonglong param_2)

{
  bool bVar1;
  short sVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int *piVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined8 uVar5;
  undefined4 uVar11;
  uint *puVar12;
  undefined2 uVar15;
  int iVar13;
  int iVar14;
  undefined8 uVar6;
  ulonglong uVar16;
  uint uVar17;
  ushort *puVar18;
  undefined4 *puVar19;
  int iVar20;
  undefined8 uVar21;
  undefined8 uVar22;
  undefined8 uVar23;
  int *piVar24;
  longlong lVar25;
  ulonglong local_340 [2];
  undefined4 local_330;
  undefined4 local_32c;
  undefined4 local_328;
  ushort local_324;
  undefined2 uStack_322;
  undefined4 local_320;
  int local_318;
  undefined4 local_310;
  undefined4 local_30c;
  undefined4 local_308;
  undefined4 local_300;
  undefined4 local_2fc;
  undefined4 local_2f8;
  ushort local_2f4;
  ushort uStack_2f2;
  undefined4 local_2d0;
  undefined4 local_2cc;
  undefined4 local_2c8;
  undefined2 local_2c4;
  undefined2 uStack_2c2;
  undefined4 local_2c0;
  int local_2b8;
  undefined4 local_2b0;
  undefined4 local_2ac;
  undefined4 local_2a8;
  undefined4 local_2a0;
  int local_29c;
  undefined4 local_298;
  ushort local_294;
  ushort uStack_292;
  undefined4 local_270;
  undefined4 local_26c;
  undefined4 local_268;
  ushort local_264;
  ushort uStack_262;
  undefined4 local_240;
  undefined4 local_23c;
  undefined4 local_238;
  ushort local_234;
  ushort uStack_232;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined4 local_1fc;
  undefined4 local_1f8;
  undefined4 local_1f4;
  undefined4 local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  undefined4 local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined4 local_1d4;
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168 [10];
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138 [10];
  undefined4 local_110 [68];
  
  piVar7 = (int *)FUN_82efc8d4();
  iVar8 = (**(code **)(*(int *)*piVar7 + 0xbc))();
  if ((iVar8 < 0) || (9 < iVar8)) {
    piVar24 = (int *)0x0;
  }
  else {
    piVar24 = *(int **)((iVar8 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar8 = func_0x82c8be48(piVar24);
  uVar21 = 0;
  uVar23 = 0xffffffffffffffff;
  uVar3 = *(undefined4 *)(iVar8 + 0x70);
  iVar9 = func_0x822c2840(*piVar7);
  iVar10 = func_0x822c2840(piVar24);
  iVar8 = DAT_8344ac98;
  iVar20 = (int)param_2;
  if ((iVar20 == 1) || (iVar20 == 3)) {
    piVar7[3] = 0;
    piVar7[0x13] = 0;
  }
  uVar11 = DAT_83576fe8;
  if (3 < (param_2 & 0xffffffff)) goto LAB_82dd4150;
  bVar1 = iVar20 != 0;
  if (param_2 == 1 && bVar1) {
    uVar22 = 800;
    uVar23 = 0x321;
    if (iVar8 != 0) {
      func_0x82b8acd0(iVar8,*(undefined4 *)(*piVar7 + 0x664));
      iVar10 = piVar7[0x52];
      if (iVar10 == 0) {
        func_0x82b94b00(iVar8,*(undefined4 *)(*piVar7 + 0x664));
        iVar10 = func_0x82b9f300(*piVar7);
        if (((iVar10 != 0) && (*(int *)(iVar10 + 0x14) != 0)) &&
           ((*(uint *)(*(int *)(iVar10 + 0x14) + 0x1c) & 0x100) != 0)) {
          func_0x82b88300(DAT_8344ac98,*(undefined4 *)(*piVar7 + 0x664));
        }
        iVar14 = func_0x82b9c8a8(*piVar7,piVar7 + 0x68);
        iVar10 = DAT_835329a0;
        if ((iVar14 != 0) && ((*(uint *)(iVar14 + 0x44) & 0xf8000000) != 0)) {
          if (DAT_835329a0 != 0) {
            puVar19 = &local_2f8;
            local_2f8 = 0;
            lVar25 = 8;
            do {
              puVar19 = puVar19 + 1;
              *puVar19 = 0;
              lVar25 = lVar25 + -1;
            } while (lVar25 != 0);
            local_300 = 9;
            local_2fc = *(undefined4 *)(*piVar7 + 0x664);
            iVar13 = func_0x82b9f300();
            if (((iVar13 != 0) &&
                (puVar19 = *(undefined4 **)(iVar13 + 0x14), puVar19 != (undefined4 *)0x0)) &&
               (local_2f8 = *puVar19, (puVar19[0xf] & 0xfc000000) == 0x8000000)) {
              local_300 = 6;
            }
            uStack_2f2 = 0;
            puVar18 = &local_2f4;
            local_2f4 = 0;
            lVar25 = 7;
            do {
              puVar18 = puVar18 + 2;
              puVar18[0] = 0;
              puVar18[1] = 0;
              lVar25 = lVar25 + -1;
            } while (lVar25 != 0);
            iVar13 = func_0x82b9f300(*piVar7);
            if ((iVar13 != 0) && (iVar13 = *(int *)(iVar13 + 0x14), iVar13 != 0)) {
              if ((*(uint *)(iVar13 + 0x3c) & 0xfc000000) == 0x8000000) {
                local_2f4 = (ushort)(*(uint *)(iVar13 + 0x3c) >> 0x14) & 0x3f;
              }
              uStack_2f2 = ((ushort)*(undefined4 *)(iVar13 + 0x1c) & 0x100) << 7 |
                           uStack_2f2 & 0x7fff;
            }
            uStack_2f2 = ((ushort)piVar7[0xb] & 1) << 0xe | uStack_2f2 & 0xbfff;
            func_0x82d53c70(iVar10,&local_300);
          }
          uVar17 = *(uint *)(iVar14 + 0x3c) >> 0x1a;
          if (uVar17 == 2) {
            uVar6 = func_0x82ccf5d8(iVar14,*(undefined4 *)(*piVar7 + 0x664));
            uVar5 = func_0x82b33760();
            func_0x82b38530(uVar5,uVar6,0);
          }
          else if (uVar17 == 3) {
            uVar17 = *(uint *)(iVar14 + 0x3c) >> 0x14 & 0x3f;
            if (uVar17 == 5) {
              func_0x82b33760();
              func_0x82b37c90();
            }
            else if (uVar17 == 7) {
              uVar11 = *(undefined4 *)(*piVar7 + 0x664);
              uVar6 = func_0x82b33760();
              func_0x82b37c20(uVar6,uVar11);
            }
          }
        }
        iVar10 = *(int *)(*piVar7 + 0x6ee4);
        if (*(int *)(iVar10 + 0x334) == 2) {
          uVar16 = (ulonglong)*(uint *)(iVar10 + 0x330);
        }
        else {
          uVar16 = 0xffffffffffffffff;
        }
        local_1c0 = func_0x82dbff70(*piVar7,0,uVar16);
        local_1b8 = 0;
        local_1bc = 2;
        local_1b4 = 0xffffffff;
        local_1ac = 0;
        local_1b0 = 0;
        local_1a8 = 0;
        local_1a4 = 0;
        local_1a0 = 8;
        local_19c = 1;
        local_198 = 0;
        local_194 = 0xffffffff;
        local_190 = 0;
        local_18c = 0;
        local_188 = 0;
        local_184 = 0xffffffff;
        local_180 = 0xffffffff;
        local_17c = 0xffffffff;
        local_178 = 0;
        local_174 = 0;
        iVar10 = func_0x822c1278(*piVar7,&local_1c0);
        if ((iVar10 == 0) || ((*(short *)(iVar10 + 2) != 6 && (*(short *)(iVar10 + 2) != 7)))) {
          if (iVar9 != 0) {
            sVar2 = *(short *)(iVar9 + 2);
            if ((sVar2 == 6) || (sVar2 == 7)) {
              func_0x82dcf300(iVar8,*(undefined4 *)(*piVar7 + 0x664));
              if (*(int *)(*piVar7 + 0x39f4) != 0) {
                func_0x82df8598(*(int *)(*piVar7 + 0x39f4),0,0,4,0);
              }
            }
            else if ((sVar2 == 8) || (sVar2 == 9)) {
              func_0x82dcf368(iVar8,*(undefined4 *)(*piVar7 + 0x664));
              func_0x82b8c758(iVar8);
              func_0x82b8c710(iVar8);
              if (DAT_83574a68 != 0) {
                uVar17 = *(uint *)(*piVar7 + 0x664);
                if (((-1 < (int)uVar17) && ((int)uVar17 < 2)) &&
                   (*(int *)((int)(((ulonglong)uVar17 + 1 & 0xffffffff) << 2) + DAT_83574a68) != 0))
                {
                  if (((int)uVar17 < 0) || (1 < (int)uVar17)) {
                    uVar11 = 0;
                  }
                  else {
                    uVar11 = *(undefined4 *)
                              ((int)(((ulonglong)uVar17 + 1 & 0xffffffff) << 2) + DAT_83574a68);
                  }
                  func_0x82bb59f8(uVar11,10,0);
                  iVar9 = (**(code **)(*(int *)*piVar7 + 0xbc))();
                  if ((iVar9 < 0) || (1 < iVar9)) {
                    uVar11 = 0;
                  }
                  else {
                    uVar11 = *(undefined4 *)((iVar9 + 1) * 4 + DAT_83574a68);
                  }
                  func_0x82bb59f8(uVar11,0xb,0);
                }
              }
              if (*(int *)(*piVar7 + 0x39f4) != 0) {
                func_0x82df8598(*(int *)(*piVar7 + 0x39f4),0,0,4,0);
              }
            }
          }
        }
        else {
          func_0x82b8adb0(iVar8,*(undefined4 *)(*piVar7 + 0x664));
          if (*(int *)(*piVar7 + 0x39f4) != 0) {
            func_0x82df8598(*(int *)(*piVar7 + 0x39f4),0,0,10,0);
          }
          iVar9 = DAT_835329a0;
          if (DAT_835329a0 != 0) {
            puVar19 = local_138;
            local_138[0] = 0;
            lVar25 = 8;
            do {
              puVar19 = puVar19 + 1;
              *puVar19 = 0;
              lVar25 = lVar25 + -1;
            } while (lVar25 != 0);
            local_140 = 0x1a;
            local_13c = *(undefined4 *)(*piVar7 + 0x664);
            func_0x82d53c70(iVar9,&local_140);
          }
        }
      }
      else if (iVar10 == 1) {
        if ((iVar9 != 0) && ((*(short *)(iVar9 + 2) == 6 || (*(short *)(iVar9 + 2) == 7)))) {
          func_0x82b8c680(iVar8);
          if (*(int *)(*piVar7 + 0x39f4) != 0) {
            func_0x82df8598(*(int *)(*piVar7 + 0x39f4),0,0,0xc,0);
          }
        }
      }
      else if (((iVar10 == 3) && (iVar9 != 0)) &&
              ((*(short *)(iVar9 + 2) == 6 || (*(short *)(iVar9 + 2) == 7)))) {
        func_0x82b8c680(iVar8);
        func_0x82b94108(iVar8,*(undefined4 *)(*piVar7 + 0x664));
        iVar9 = func_0x82b9f300(*piVar7);
        if (((iVar9 != 0) && (*(int *)(iVar9 + 0x14) != 0)) &&
           ((*(uint *)(*(int *)(iVar9 + 0x14) + 0x1c) & 0x100) != 0)) {
          func_0x82b88300(DAT_8344ac98,*(undefined4 *)(*piVar7 + 0x664));
        }
        func_0x82c5def8(iVar8,*(undefined4 *)(*piVar7 + 0x664));
        func_0x82c5dfb0(iVar8,*(undefined4 *)(*piVar7 + 0x664));
        if (iVar9 == 0) {
          uVar11 = 0;
          uVar4 = *(undefined4 *)(*piVar7 + 0x664);
        }
        else {
          uVar11 = **(undefined4 **)(iVar9 + 0x14);
          uVar4 = *(undefined4 *)(*piVar7 + 0x664);
        }
        func_0x82b8a550(iVar8,uVar4,uVar11);
        iVar10 = DAT_835329a0;
        if (DAT_835329a0 != 0) {
          puVar19 = &local_2c8;
          local_2c8 = 0;
          lVar25 = 8;
          do {
            puVar19 = puVar19 + 1;
            *puVar19 = 0;
            lVar25 = lVar25 + -1;
          } while (lVar25 != 0);
          local_2d0 = 0xf;
          local_2cc = *(undefined4 *)(*piVar7 + 0x664);
          if ((iVar9 != 0) && (*(undefined4 **)(iVar9 + 0x14) != (undefined4 *)0x0)) {
            local_2c8 = **(undefined4 **)(iVar9 + 0x14);
          }
          uStack_2c2 = 0;
          local_2c0 = 0;
          local_2b8 = 0;
          local_2b0 = 0;
          local_2ac = 0;
          local_2a8 = 0;
          if ((iVar9 != 0) && (*(int *)(iVar9 + 0x14) != 0)) {
            local_2b8 = (*(uint *)(*(int *)(iVar9 + 0x14) + 0x1c) & 0x100) << 0x17;
          }
          local_2c4 = 0;
          func_0x82d53c70(iVar10,&local_2d0);
        }
        func_0x82b3c8f8(local_110);
        func_0x82b7fe80(local_110);
        local_110[0] = *(undefined4 *)(*piVar7 + 0x664);
        puVar12 = (uint *)func_0x82b87688(iVar8,*(undefined4 *)(*piVar7 + 0x664),1);
        if (puVar12 == (uint *)0x0) {
LAB_82dd353c:
          func_0x82b80278(DAT_83574a08,0x2e,local_110,1,0);
        }
        else {
          iVar9 = func_0x82eda338(0xffffffff83574900,
                                  (ulonglong)*(uint *)(iVar8 + 0x798) - (ulonglong)*puVar12);
          local_340[0] = (ulonglong)iVar9;
          if (3.0 < (float)(longlong)local_340[0] / DAT_833c80f8) goto LAB_82dd353c;
        }
        iVar9 = *piVar7;
        if ((*(int *)(iVar9 + 0x5638) == 0x42333100) || (*(int *)(iVar9 + 0x5638) == 0x42333300)) {
          func_0x82b33760();
          func_0x82b3bc50();
        }
        else {
          uVar6 = func_0x82b9c8a8(iVar9,(ulonglong)*(uint *)(iVar9 + 0x6ee4) + 0x330);
          uVar6 = func_0x82ccf5d8(uVar6,*(undefined4 *)(*piVar7 + 0x664));
          uVar5 = func_0x82b33760();
          func_0x82b38530(uVar5,uVar6,0);
        }
      }
    }
    if (piVar7[0x52] == 0) {
      iVar9 = func_0x82dd1760(piVar7,*piVar7,1);
      if ((((iVar9 == 0) || (iVar9 == 5)) || (iVar9 == 6)) || ((iVar9 == 7 || (iVar9 == 10)))) {
        func_0x82b6f038(DAT_8344ac80,*(undefined4 *)(*piVar7 + 0x664));
        func_0x82b6f028(DAT_8344ac80,*(undefined4 *)(*piVar7 + 0x664));
        if (iVar8 != 0) {
          func_0x82b8a938(iVar8,*(undefined4 *)(*piVar7 + 0x664));
          if ((iVar9 == 5) || (iVar9 == 6)) {
            func_0x82b8ab80(iVar8,*(undefined4 *)(*piVar7 + 0x664));
          }
          iVar9 = func_0x82b87ca8(iVar8,*(undefined4 *)(*piVar7 + 0x664));
          if (iVar9 != 0) {
            func_0x82b90ab0(iVar8,9);
          }
        }
      }
      else if (((((iVar9 == 2) || (iVar9 == 3)) || (iVar9 == 4)) || ((iVar9 == 9 || (iVar9 == 0xb)))
               ) && (iVar8 != 0)) {
        func_0x82b8a9d0(iVar8,*(undefined4 *)(*piVar7 + 0x664));
      }
    }
    if (DAT_8353280c != 0) {
      func_0x82ce6ec0(DAT_8353280c,0x35);
    }
  }
  else if ((param_2 == 2 && bVar1) || (bVar1)) {
    if ((((piVar7[0x22] == 0) && (iVar20 == 2)) && (iVar9 != 0)) &&
       ((*(short *)(iVar9 + 2) == 8 || (*(short *)(iVar9 + 2) == 9)))) {
      local_340[0] = local_340[0] & 0xffffffff;
      uVar15 = func_0x82c5f3a8(*piVar7);
      func_0x82edafa0(uVar11,local_340,uVar15);
      iVar13 = func_0x82b9a478(*piVar7,0);
      iVar14 = *piVar7;
      if (iVar13 == 0) {
        uVar23 = func_0x82b33760();
        func_0x82b380b0(uVar23,*(undefined4 *)(iVar14 + 0x5638),local_340[0]._0_4_);
      }
      else {
        uVar23 = func_0x82b33760();
        func_0x82b37fd8(uVar23,*(undefined4 *)(iVar14 + 0x5638));
      }
    }
    iVar13 = func_0x82b7ac40(iVar9);
    iVar14 = DAT_835329a0;
    if (iVar13 == 0) {
      if (piVar7[0x59] != 0) {
        if (DAT_835329a0 != 0) {
          puVar19 = &local_238;
          local_238 = 0;
          lVar25 = 8;
          do {
            puVar19 = puVar19 + 1;
            *puVar19 = 0;
            lVar25 = lVar25 + -1;
          } while (lVar25 != 0);
          local_240 = 0xc;
          local_23c = *(undefined4 *)(*piVar7 + 0x664);
          iVar8 = func_0x82b9f300();
          if ((iVar8 != 0) && (*(undefined4 **)(iVar8 + 0x14) != (undefined4 *)0x0)) {
            local_238 = **(undefined4 **)(iVar8 + 0x14);
          }
          uStack_232 = 0;
          puVar18 = &local_234;
          local_234 = 0;
          lVar25 = 7;
          do {
            puVar18 = puVar18 + 2;
            puVar18[0] = 0;
            puVar18[1] = 0;
            lVar25 = lVar25 + -1;
          } while (lVar25 != 0);
          iVar8 = func_0x82b9f300(*piVar7);
          if ((iVar8 != 0) && (iVar8 = *(int *)(iVar8 + 0x14), iVar8 != 0)) {
            if ((*(uint *)(iVar8 + 0x3c) & 0xfc000000) == 0x8000000) {
              local_234 = (ushort)(*(uint *)(iVar8 + 0x3c) >> 0x14) & 0x3f;
            }
            uStack_232 = ((ushort)*(undefined4 *)(iVar8 + 0x1c) & 0x100) << 7 | uStack_232 & 0x7fff;
          }
          func_0x82d53c70(iVar14,&local_240);
        }
        goto LAB_82dd4150;
      }
      if ((piVar7[0x22] != 0) || (piVar7[0x21] != 0)) goto LAB_82dd4150;
    }
    uVar22 = 0x321;
    uVar23 = 800;
    iVar14 = func_0x82dd1760(piVar7,piVar24,param_2);
    if ((iVar14 == 0) || ((((iVar14 == 5 || (iVar14 == 6)) || (iVar14 == 7)) || (iVar14 == 10)))) {
      func_0x82b6f038(DAT_8344ac80,*(undefined4 *)(*piVar7 + 0x664));
    }
    func_0x82b6f008(DAT_8344ac80,piVar24[0x199]);
    if (iVar8 != 0) {
      if ((iVar20 != 2) && (iVar20 == 3)) {
        func_0x82b8ad40(iVar8,piVar24[0x199]);
        if (piVar24[0xe7d] != 0) {
          func_0x82df8598(piVar24[0xe7d],0,0,6,0);
        }
      }
      iVar14 = piVar7[0x52];
      if (iVar14 == 0) {
        func_0x82b8c710(iVar8);
        if (iVar20 == 2) {
          func_0x82b94d00(iVar8,*(undefined4 *)(*piVar7 + 0x664));
          iVar14 = func_0x82b9f300(*piVar7);
          if (((iVar14 != 0) && (*(int *)(iVar14 + 0x14) != 0)) &&
             ((*(uint *)(*(int *)(iVar14 + 0x14) + 0x1c) & 0x100) != 0)) {
            func_0x82b88300(DAT_8344ac98,*(undefined4 *)(*piVar7 + 0x664));
          }
          iVar14 = DAT_835329a0;
          if (DAT_835329a0 != 0) {
            puVar19 = &local_268;
            local_268 = 0;
            lVar25 = 8;
            do {
              puVar19 = puVar19 + 1;
              *puVar19 = 0;
              lVar25 = lVar25 + -1;
            } while (lVar25 != 0);
            local_270 = 10;
            local_26c = *(undefined4 *)(*piVar7 + 0x664);
            iVar13 = func_0x82b9f300();
            if (((iVar13 != 0) &&
                (puVar19 = *(undefined4 **)(iVar13 + 0x14), puVar19 != (undefined4 *)0x0)) &&
               (local_268 = *puVar19, (puVar19[0xf] & 0xfc000000) == 0x8000000)) {
              local_270 = 7;
            }
            puVar18 = &local_264;
            uStack_262 = 0;
            local_264 = 0;
            lVar25 = 7;
            do {
              puVar18 = puVar18 + 2;
              puVar18[0] = 0;
              puVar18[1] = 0;
              lVar25 = lVar25 + -1;
            } while (lVar25 != 0);
            iVar13 = func_0x82b9f300(*piVar7);
            if ((iVar13 != 0) && (iVar13 = *(int *)(iVar13 + 0x14), iVar13 != 0)) {
              if ((*(uint *)(iVar13 + 0x3c) & 0xfc000000) == 0x8000000) {
                local_264 = (ushort)(*(uint *)(iVar13 + 0x3c) >> 0x14) & 0x3f;
              }
              uStack_262 = ((ushort)*(undefined4 *)(iVar13 + 0x1c) & 0x100) << 7 |
                           uStack_262 & 0x7fff;
            }
            func_0x82d53c70(iVar14,&local_270);
          }
          iVar14 = *(int *)(*piVar7 + 0x6ee4);
          if (*(int *)(iVar14 + 0x334) == 2) {
            uVar16 = (ulonglong)*(uint *)(iVar14 + 0x330);
          }
          else {
            uVar16 = 0xffffffffffffffff;
          }
          local_210 = func_0x82dbff70(*piVar7,0,uVar16);
          local_208 = 0;
          local_20c = 2;
          local_204 = 0xffffffff;
          local_1fc = 0;
          local_200 = 0;
          local_1f8 = 0;
          local_1f4 = 0;
          local_1f0 = 8;
          local_1ec = 1;
          local_1e8 = 0;
          local_1e4 = 0xffffffff;
          local_1e0 = 0;
          local_1dc = 0;
          local_1d8 = 0;
          local_1d4 = 0xffffffff;
          local_1d0 = 0xffffffff;
          local_1cc = 0xffffffff;
          local_1c8 = 0;
          local_1c4 = 0;
          iVar14 = func_0x822c1278(*piVar7,&local_210);
          if ((iVar14 == 0) || ((*(short *)(iVar14 + 2) != 6 && (*(short *)(iVar14 + 2) != 7)))) {
            if ((iVar9 != 0) &&
               (((*(short *)(iVar9 + 2) == 8 || (*(short *)(iVar9 + 2) == 9)) &&
                (iVar9 = func_0x82b9a478(*piVar7,0), iVar9 == 0)))) {
              uVar6 = (**(code **)(*(int *)*piVar7 + 0xbc))();
              func_0x82b8af18(iVar8,uVar6);
            }
          }
          else {
            func_0x82b8ae38(iVar8,*(undefined4 *)(*piVar7 + 0x664));
            iVar9 = DAT_835329a0;
            if (DAT_835329a0 != 0) {
              puVar19 = local_168;
              local_168[0] = 0;
              lVar25 = 8;
              do {
                puVar19 = puVar19 + 1;
                *puVar19 = 0;
                lVar25 = lVar25 + -1;
              } while (lVar25 != 0);
              local_170 = 0x19;
              local_16c = *(undefined4 *)(*piVar7 + 0x664);
              func_0x82d53c70(iVar9,&local_170);
            }
            uVar17 = piVar24[0xc21];
            if (DAT_8333a6c0 == 0) {
              uVar17 = (uint)LZCOUNT(uVar17) >> 5;
            }
            else {
              uVar17 = (int)((ulonglong)uVar17 + 1) - (uVar17 + ((ulonglong)uVar17 + 1 == 0));
            }
            if (uVar17 != 0) {
              iVar9 = piVar24[0x199];
              uVar6 = func_0x82b33760();
              func_0x82b37f08(uVar6,iVar9);
            }
          }
          if (((iVar10 != 0) && ((*(short *)(iVar10 + 2) == 8 || (*(short *)(iVar10 + 2) == 9)))) &&
             (func_0x82dcf3d0(iVar8,piVar24[0x199]), DAT_83574a68 != 0)) {
            iVar8 = ((int *)*piVar7)[0x199];
            if (((-1 < iVar8) && (iVar8 < 2)) && (*(int *)((iVar8 + 1) * 4 + DAT_83574a68) != 0)) {
              iVar8 = (**(code **)(*(int *)*piVar7 + 0xbc))();
              if ((iVar8 < 0) || (1 < iVar8)) {
                uVar11 = 0;
              }
              else {
                uVar11 = *(undefined4 *)((iVar8 + 1) * 4 + DAT_83574a68);
              }
              func_0x82bb59f8(uVar11,0xc,0);
              iVar8 = *(int *)(*piVar7 + 0x664);
              if ((iVar8 < 0) || (1 < iVar8)) {
                uVar11 = 0;
              }
              else {
                uVar11 = *(undefined4 *)((iVar8 + 1) * 4 + DAT_83574a68);
              }
              func_0x82bb59f8(uVar11,0xd,0);
            }
          }
          if (*(int *)(*piVar7 + 0x39f4) != 0) {
            func_0x82df8598(*(int *)(*piVar7 + 0x39f4),0,0,0xb,0);
          }
        }
        else if (iVar20 == 3) {
          if (((iVar9 == 0) || ((*(short *)(iVar9 + 2) != 8 && (*(short *)(iVar9 + 2) != 9)))) &&
             (func_0x82b94ee8(iVar8,piVar24[0x199]), iVar14 = DAT_835329a0, DAT_835329a0 != 0)) {
            puVar19 = &local_298;
            local_298 = 0;
            lVar25 = 8;
            do {
              puVar19 = puVar19 + 1;
              *puVar19 = 0;
              lVar25 = lVar25 + -1;
            } while (lVar25 != 0);
            local_2a0 = 0xb;
            local_29c = piVar24[0x199];
            iVar13 = func_0x82b9f300(*piVar7);
            if (((iVar13 != 0) &&
                (puVar19 = *(undefined4 **)(iVar13 + 0x14), puVar19 != (undefined4 *)0x0)) &&
               (local_298 = *puVar19, (puVar19[0xf] & 0xfc000000) == 0x8000000)) {
              local_2a0 = 8;
            }
            uStack_292 = 0;
            puVar18 = &local_294;
            local_294 = 0;
            lVar25 = 7;
            do {
              puVar18 = puVar18 + 2;
              puVar18[0] = 0;
              puVar18[1] = 0;
              lVar25 = lVar25 + -1;
            } while (lVar25 != 0);
            iVar13 = func_0x82b9f300(*piVar7);
            if ((iVar13 != 0) && (iVar13 = *(int *)(iVar13 + 0x14), iVar13 != 0)) {
              if ((*(uint *)(iVar13 + 0x3c) & 0xfc000000) == 0x8000000) {
                local_294 = (ushort)(*(uint *)(iVar13 + 0x3c) >> 0x14) & 0x3f;
              }
              uStack_292 = ((ushort)*(undefined4 *)(iVar13 + 0x1c) & 0x100) << 7 |
                           uStack_292 & 0x7fff;
            }
            func_0x82d53c70(iVar14,&local_2a0);
          }
          if ((iVar9 != 0) && ((*(short *)(iVar9 + 2) == 8 || (*(short *)(iVar9 + 2) == 9)))) {
            func_0x82b8aea8(iVar8,piVar24[0x199]);
          }
          if ((iVar10 != 0) &&
             (((*(short *)(iVar10 + 2) == 8 || (*(short *)(iVar10 + 2) == 9)) &&
              (func_0x82dcf438(iVar8,piVar24[0x199]), DAT_83574a68 != 0)))) {
            iVar8 = ((int *)*piVar7)[0x199];
            if (((-1 < iVar8) && (iVar8 < 2)) && (*(int *)((iVar8 + 1) * 4 + DAT_83574a68) != 0)) {
              iVar8 = (**(code **)(*(int *)*piVar7 + 0xbc))();
              if ((iVar8 < 0) || (1 < iVar8)) {
                uVar11 = 0;
              }
              else {
                uVar11 = *(undefined4 *)((iVar8 + 1) * 4 + DAT_83574a68);
              }
              func_0x82bb59f8(uVar11,0xe,0);
              iVar8 = *(int *)(*piVar7 + 0x664);
              if ((iVar8 < 0) || (1 < iVar8)) {
                func_0x82bb59f8(0,0xf,0);
              }
              else {
                func_0x82bb59f8(*(undefined4 *)((iVar8 + 1) * 4 + DAT_83574a68),0xf,0);
              }
            }
          }
        }
      }
      else if (iVar14 == 1) {
        func_0x82b8c680(iVar8);
        if (iVar20 == 2) {
          if (*(int *)(*piVar7 + 0x39f4) != 0) {
            func_0x82df8598(*(int *)(*piVar7 + 0x39f4),0,0,0xd,0);
          }
          func_0x82b33760();
          func_0x82b3bcb0();
        }
      }
      else if (((iVar14 == 3) && (func_0x82b8c680(iVar8), iVar20 == 2)) &&
              (func_0x82b942d8(iVar8,*(undefined4 *)(*piVar7 + 0x664)), iVar8 = DAT_835329a0,
              DAT_835329a0 != 0)) {
        puVar19 = &local_328;
        local_328 = 0;
        lVar25 = 8;
        do {
          puVar19 = puVar19 + 1;
          *puVar19 = 0;
          lVar25 = lVar25 + -1;
        } while (lVar25 != 0);
        local_330 = 0x10;
        local_32c = *(undefined4 *)(*piVar7 + 0x664);
        lVar25 = func_0x82c8be58();
        iVar9 = func_0x82b994e8(*piVar7,lVar25 + 0x154);
        if ((iVar9 != 0) && (*(undefined4 **)(iVar9 + 0x14) != (undefined4 *)0x0)) {
          local_328 = **(undefined4 **)(iVar9 + 0x14);
        }
        local_324 = 0;
        uStack_322 = 0;
        local_318 = 0;
        local_310 = 0;
        local_30c = 0;
        local_308 = 0;
        if ((iVar9 != 0) && (*(int *)(iVar9 + 0x14) != 0)) {
          local_318 = (*(uint *)(*(int *)(iVar9 + 0x14) + 0x1c) & 0x100) << 0x17;
        }
        local_320 = 1;
        iVar9 = func_0x82c8be58(*piVar7);
        if (*(int *)(iVar9 + 0x138) == 1) {
          local_324 = 1;
        }
        else {
          local_324 = -(ushort)(*(int *)(iVar9 + 0x138) != 0) & local_324;
        }
        uStack_322 = func_0x82c888b8();
        func_0x82d53c70(iVar8,&local_330);
      }
    }
    if (*(int *)(*piVar7 + 0x39f4) != 0) {
      func_0x82df8598(*(int *)(*piVar7 + 0x39f4),0,0,5,0);
    }
  }
  else {
    uVar22 = 0x198;
    uVar21 = 1;
  }
  func_0x82b98eb0(*piVar7,uVar22,uVar21,0,0);
  if (((int)uVar23 != -1) && ((uint)LZCOUNT(uVar3) >> 5 == 0)) {
    func_0x82b98eb0(piVar24,uVar23,uVar21,0,0);
  }
LAB_82dd4150:
  piVar7[0x1c] = iVar20;
  if ((((DAT_83574a68 != 0) && (piVar24 != (int *)0x0)) && (iVar20 == 2)) && (piVar7[7] != 0)) {
    iVar8 = piVar24[0x199];
    if ((iVar8 < 0) || (1 < iVar8)) {
      iVar8 = 0;
    }
    else {
      iVar8 = *(int *)((iVar8 + 1) * 4 + DAT_83574a68);
    }
    iVar9 = (**(code **)(*piVar24 + 0xbc))(piVar24);
    if ((iVar9 < 0) || (1 < iVar9)) {
      *(undefined4 *)(iVar8 + 0x3b7c) = 1;
      uRam00003b84 = 1;
    }
    else {
      iVar9 = *(int *)((iVar9 + 1) * 4 + DAT_83574a68);
      *(undefined4 *)(iVar8 + 0x3b7c) = 1;
      *(undefined4 *)(iVar9 + 0x3b84) = 1;
    }
  }
  return;
}

