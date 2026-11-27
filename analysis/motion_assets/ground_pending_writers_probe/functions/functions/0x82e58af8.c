// rea decompile_all
// name: FUN_82e58af8
// address: 0x82e58af8
// body: available
// range: 0x82e58af8-0x82e59503 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 529f524722dbab06ec36f21c643d05da7dbcbef2cc9c2b2c4bd9883fe7aa10e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_pending_writers_probe/seeds.tsv (sha256 559ba5c3030904fb7ac322df8819dddad5ffa6987ae2acfcf49e7efa7b66c325: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e58af8(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char cVar11;
  int iVar8;
  short sVar10;
  longlong lVar2;
  undefined8 uVar3;
  int iVar9;
  uint uVar12;
  int *piVar13;
  undefined8 uVar14;
  int *piVar15;
  undefined4 uVar16;
  ulonglong uVar17;
  double dVar18;
  double dVar19;
  int local_140 [4];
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
  longlong local_f0;
  undefined1 auStack_e0 [224];
  
  puVar4 = (undefined4 *)FUN_82efc8dc();
  iVar9 = (int)param_2;
  iVar5 = func_0x822c2840(*(undefined4 *)(iVar9 + 4));
  iVar6 = (**(code **)(**(int **)(iVar9 + 4) + 0x124))(*(int **)(iVar9 + 4));
  if ((iVar5 == 0) || ((*(short *)(iVar5 + 2) != 8 && (*(short *)(iVar5 + 2) != 9)))) {
    piVar13 = (int *)(iVar6 + 0x130);
  }
  else {
    piVar13 = (int *)(iVar6 + 0x180);
  }
  iVar7 = (**(code **)(**(int **)(iVar9 + 4) + 0xbc))();
  if ((iVar7 < 0) || (9 < iVar7)) {
    piVar15 = (int *)0x0;
  }
  else {
    piVar15 = *(int **)((iVar7 + 0x5f) * 4 + DAT_83574a08);
  }
  if (*(int *)(*(int *)(iVar9 + 4) + 0x3d2c) == 0) {
    cVar11 = func_0x82904660(*(int *)(iVar9 + 4) + 0x59d4);
    if (((cVar11 == '\0') ||
        (iVar7 = func_0x82b9ed88(*(undefined4 *)(iVar9 + 4),10,1,1), iVar7 == 0)) ||
       (*(int *)(*(int *)(*(int *)(iVar9 + 4) + 0x6f14) + 0xbbc) == 0)) {
      iVar7 = func_0x82b6dfa8((int)piVar15 + 0x563e);
      if (((((((iVar7 == 0) || (*(int *)(piVar15[0x1bb9] + 0x338) < 10)) ||
             (0xc < *(int *)(piVar15[0x1bb9] + 0x338))) &&
            ((iVar7 = *(int *)(iVar9 + 4), *(int *)(iVar7 + 0xef0) == 0 &&
             (*(int *)(iVar7 + 0xef8) == 0)))) &&
           ((*(int *)(iVar7 + 0xf00) == 0 &&
            (((*(int *)(iVar7 + 0xf04) == 0 && (*(int *)(iVar7 + 0xf08) == 0)) &&
             (iVar8 = func_0x82b7ac98(piVar15), iVar8 == 0)))))) &&
          (((iVar5 != 0 &&
            (((sVar10 = *(short *)(iVar5 + 2), sVar10 == 6 || (sVar10 == 7)) ||
             ((sVar10 == 8 || (sVar10 == 9)))))) ||
           (((*(int *)(iVar7 + 0x6c38) == 0 && (piVar15[0x1b0e] == 0)) && (piVar15[0x1b20] == 0)))))
          ) && ((((iVar5 = func_0x82c1ea20((ulonglong)*(uint *)(iVar7 + 0x6ee4) + 0x294), iVar5 == 0
                  || (*(int *)(piVar15[0x1bb9] + 0xb8c) < 2)) ||
                 (3 < *(int *)(piVar15[0x1bb9] + 0xb8c))) &&
                (sVar10 = func_0x82c5d490(piVar15), sVar10 != 0xfd)))) {
        FUN_82efcac0(local_140,(ulonglong)(uint)piVar15[0x1bb9] + 0x330,0x50);
        iVar5 = func_0x822c1278(piVar15,local_140);
        if ((iVar5 == 0) || (*(short *)(iVar5 + 6) != 0x1a2)) {
          if (piVar15[0xf41] != 0) {
            iVar5 = piVar15[0xf43];
            if (iVar5 < 0x19) {
              if ((0x13 < iVar5) || (iVar5 == 2)) goto LAB_82e58c14;
              if (3 < iVar5) {
                bVar1 = 6 < iVar5;
                goto LAB_82e58e14;
              }
            }
            else if (0x27 < iVar5) {
              bVar1 = 0x2e < iVar5;
LAB_82e58e14:
              if (!bVar1) goto LAB_82e58c14;
            }
            if (((piVar15[0xe65] != 0) && (piVar15[0xe67] == 0)) &&
               ((((sVar10 = func_0x82c5d490(*(undefined4 *)(iVar9 + 4)), sVar10 == 4 ||
                  (((sVar10 == 0xb || (sVar10 == 0xc)) || (sVar10 == 0xd)))) || (sVar10 == 0xe)) &&
                (iVar5 = func_0x82e38e38(param_2), iVar5 != 0)))) goto LAB_82e58c14;
          }
          dVar19 = 0.0;
          if ((*(int *)(iVar6 + 0x90) != 0) || (*piVar13 != 0)) {
            iVar7 = 0;
            uVar14 = 0;
            bVar1 = false;
            iVar5 = func_0x82ba4bd8(piVar15);
            if (((iVar5 != 0) && ((*(int *)(iVar5 + 0x580) == 0 && (*(int *)(iVar5 + 0x57c) == 0))))
               && (*(int *)(iVar5 + 0x88) == 0)) {
              bVar1 = true;
            }
            if ((*(int *)(iVar6 + 0x90) == 0) || (*(int *)(iVar6 + 0x94) != 2)) {
LAB_82e590c4:
              if (!bVar1) goto LAB_82e590cc;
LAB_82e59428:
              iVar5 = func_0x82e39328(piVar15);
              if ((iVar5 == 0) && ((*piVar13 != 0 && (piVar13[1] == 2)))) {
                iVar5 = *(int *)(iVar6 + 0x318);
                iVar6 = func_0x82d51230(iVar6,iVar5);
                if ((iVar6 != 0) || ((-1 < piVar13[3] && (iVar5 == 0)))) {
                  if ((*(int *)(*(int *)(iVar9 + 4) + 0x3994) == 0) ||
                     (iVar5 = func_0x82e38e38(param_2), iVar5 != 0)) {
                    iVar5 = *piVar15;
                    piVar13 = piVar15;
                  }
                  else {
                    iVar5 = **(int **)(iVar9 + 4);
                    piVar13 = *(int **)(iVar9 + 4);
                  }
                  uVar14 = (**(code **)(iVar5 + 0x180))(piVar13);
                  iVar5 = *(int *)(iVar9 + 4);
                  iVar7 = 1;
                  if (*(int *)(iVar5 + 0x31a0) != 0) {
                    *(undefined4 *)(iVar5 + 0x31a8) = *(undefined4 *)(iVar5 + 0x31a0);
                    *(undefined4 *)(*(int *)(iVar9 + 4) + 0x31a0) = 0;
                  }
                  goto LAB_82e591dc;
                }
              }
            }
            else {
              if (bVar1) {
                if ((*(int *)(*(int *)(iVar9 + 4) + 0x3994) != 0) &&
                   ((((sVar10 = func_0x82c5d490(), sVar10 == 4 || (sVar10 == 0xb)) ||
                     (sVar10 == 0xc)) || ((sVar10 == 0xd || (sVar10 == 0xe)))))) {
                  local_130 = (float)dVar19;
                  local_124 = (float)dVar19;
                  local_140[0] = -1;
                  local_140[1] = 2;
                  local_140[2] = 0;
                  local_140[3] = 0xffffffff;
                  local_12c = 0;
                  local_128 = 0;
                  local_120 = 8;
                  local_11c = 1;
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
                  iVar5 = (**(code **)(**(int **)(iVar9 + 4) + 0xbc))();
                  if ((iVar5 < 0) || (9 < iVar5)) {
                    uVar16 = 0;
                  }
                  else {
                    uVar16 = *(undefined4 *)((iVar5 + 0x5f) * 4 + DAT_83574a08);
                  }
                  iVar5 = func_0x82b994e8(*(int *)(iVar9 + 4),
                                          (ulonglong)*(uint *)(*(int *)(iVar9 + 4) + 0x6ee4) + 0x330
                                         );
                  if ((iVar5 != 0) && (*(int *)(iVar5 + 0x14) != 0)) {
                    lVar2 = func_0x82ba4bd8(uVar16);
                    uVar3 = func_0x82b9c968(uVar16,lVar2 + 0x330);
                    iVar8 = func_0x82efa258();
                    if (iVar8 == 0) {
                      iVar8 = func_0x82efa278(uVar3);
                      if (iVar8 == 0) goto LAB_82e590ac;
                      uVar16 = *(undefined4 *)(iVar9 + 4);
                      if ((*(uint *)(*(int *)(iVar5 + 0x14) + 0x1c) & 0x100) == 0) {
                        uVar3 = 0xffffffff82151ad0;
                      }
                      else {
                        uVar3 = 0xffffffff82151acc;
                      }
                    }
                    else {
                      uVar16 = *(undefined4 *)(iVar9 + 4);
                      if ((*(uint *)(*(int *)(iVar5 + 0x14) + 0x1c) & 0x100) == 0) {
                        uVar3 = 0xffffffff82151ad4;
                      }
                      else {
                        uVar3 = 0xffffffff82013094;
                      }
                    }
                    uVar3 = func_0x82d864d8(auStack_e0,uVar16,uVar3);
                    FUN_82efcac0(local_140,uVar3,0x50);
                  }
LAB_82e590ac:
                  cVar11 = func_0x82904660(local_140);
                  if (cVar11 != '\0') {
                    iVar7 = 3;
                  }
                }
                goto LAB_82e590c4;
              }
LAB_82e590cc:
              if ((piVar15[0xc21] == -1) ||
                 ((piVar15[0xe65] != 0 &&
                  ((((sVar10 = func_0x82c5d490(piVar15), sVar10 == 4 || (sVar10 == 0xb)) ||
                    (sVar10 == 0xc)) || ((sVar10 == 0xd || (sVar10 == 0xe)))))))) goto LAB_82e59428;
              iVar5 = func_0x82e3e338(piVar15);
              local_128 = (**(code **)(*piVar15 + 0x180))(piVar15);
              if (iVar5 == 0) {
                uVar12 = (uint)LZCOUNT(local_128) >> 5;
              }
              else {
                uVar12 = (uint)LZCOUNT(local_128) >> 5 ^ 1;
              }
              local_140[0] = uVar12 + 0x36;
              local_130 = (float)dVar19;
              local_140[1] = 2;
              local_124 = (float)dVar19;
              local_140[2] = 0;
              local_140[3] = 0xffffffff;
              local_12c = 0;
              local_120 = 8;
              local_11c = 1;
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
              FUN_82efcac0(piVar15 + 0x1968,local_140,0x50);
              func_0x82c8be58(piVar15);
              func_0x82c8a7d0();
              func_0x82c5ce60(piVar15);
              *(undefined4 *)(*(int *)(iVar9 + 4) + 0x3d2c) = 1;
            }
            if (iVar7 != 0) {
LAB_82e591dc:
              local_130 = (float)dVar19;
              local_124 = (float)dVar19;
              local_140[0] = -1;
              local_140[1] = 2;
              local_140[2] = 0;
              local_140[3] = 0xffffffff;
              local_12c = 0;
              local_128 = 0;
              local_120 = 8;
              local_11c = 1;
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
              iVar5 = func_0x82e39328(*(undefined4 *)(iVar9 + 4));
              if (iVar5 != 0) {
                uVar14 = func_0x82e42468(auStack_e0,param_2,iVar7,uVar14);
                FUN_82efcac0(local_140,uVar14,0x50);
              }
              func_0x82c00b38(*(undefined4 *)(*(int *)(iVar9 + 4) + 0x6ecc),0);
              uVar17 = (ulonglong)*(uint *)(iVar9 + 4);
              func_0x82c1cbc0(uVar17 + 0x5220);
              func_0x82c1cbc0(uVar17 + 0x524c);
              func_0x82c1cbc0(uVar17 + 0x5278);
              func_0x82c1cbc0(piVar15 + 0x1488);
              func_0x82c1cbc0(piVar15 + 0x1493);
              func_0x82c1cbc0(piVar15 + 0x149e);
              uVar14 = 0x43d;
              if (DAT_83574907 != '\x01') {
                uVar14 = 0x26c;
              }
              dVar19 = (double)func_0x82edbfd8(DAT_83576fd0,uVar14);
              dVar18 = (double)func_0x82c73618(*(undefined4 *)(iVar9 + 4));
              iVar5 = func_0x82c8be68(*(undefined4 *)(iVar9 + 4));
              iVar5 = *(int *)(iVar5 + 0x140);
              iVar6 = func_0x82c8be68(*(undefined4 *)(iVar9 + 4));
              local_f0 = (longlong)iVar5;
              func_0x82c79db8(-(double)(float)((double)(float)((double)local_f0 * dVar18) * dVar19),
                              (double)*(float *)(iVar6 + 0x148),*(undefined4 *)(iVar9 + 4));
              uVar14 = 0x43e;
              if (DAT_83574907 != '\x01') {
                uVar14 = 0x26d;
              }
              dVar19 = (double)func_0x82edbfd8(DAT_83576fd0,uVar14);
              dVar18 = (double)func_0x82c73618(piVar15);
              iVar5 = func_0x82c8be68(*(undefined4 *)(iVar9 + 4));
              iVar5 = *(int *)(iVar5 + 0x144);
              iVar9 = func_0x82c8be68(*(undefined4 *)(iVar9 + 4));
              local_f0 = (longlong)iVar5;
              func_0x82c79db8(-(double)(float)((double)(float)((double)local_f0 * dVar18) * dVar19),
                              (double)*(float *)(iVar9 + 0x14c),piVar15);
              uVar17 = (**(code **)(*piVar15 + 0x128))(piVar15);
              if ((uVar17 & 0xffffffff) != 0) {
                func_0x82d62970(uVar17,0,0);
                func_0x82d629d0(uVar17,0,0);
                func_0x82d62a30(uVar17,0);
              }
              FUN_82efcac0(puVar4,local_140,0x50);
              return puVar4;
            }
          }
          puVar4[4] = (float)dVar19;
          puVar4[1] = 2;
          puVar4[7] = (float)dVar19;
          puVar4[8] = 8;
          puVar4[9] = 1;
          goto LAB_82e58c40;
        }
      }
    }
    else {
      *(undefined4 *)(iVar6 + 0x36c) = 0;
      func_0x82d511d8(iVar6);
      func_0x82d51200(iVar6);
    }
  }
LAB_82e58c14:
  puVar4[9] = 1;
  puVar4[8] = 8;
  puVar4[1] = 2;
  puVar4[7] = 0;
  puVar4[4] = 0;
LAB_82e58c40:
  puVar4[2] = 0;
  puVar4[5] = 0;
  puVar4[6] = 0;
  *puVar4 = 0xffffffff;
  puVar4[3] = 0xffffffff;
  puVar4[10] = 0;
  puVar4[0xb] = 0xffffffff;
  puVar4[0xc] = 0;
  puVar4[0xd] = 0;
  puVar4[0xe] = 0;
  puVar4[0xf] = 0xffffffff;
  puVar4[0x10] = 0xffffffff;
  puVar4[0x11] = 0xffffffff;
  puVar4[0x12] = 0;
  puVar4[0x13] = 0;
  return puVar4;
}

