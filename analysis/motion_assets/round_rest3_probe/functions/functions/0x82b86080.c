// rea decompile_all
// name: FUN_82b86080
// address: 0x82b86080
// body: available
// range: 0x82b86080-0x82b868db inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b86080(void)

{
  bool bVar1;
  int iVar2;
  bool bVar3;
  undefined4 uVar4;
  int iVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  undefined8 uVar5;
  longlong lVar6;
  longlong lVar7;
  undefined4 uVar13;
  char cVar14;
  ulonglong uVar8;
  longlong lVar15;
  undefined4 *puVar17;
  ulonglong uVar16;
  float *pfVar18;
  int *piVar19;
  double dVar20;
  undefined8 local_a0;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88 [34];
  
  iVar9 = FUN_82efc8f0();
  if ((*(int *)(iVar9 + 0x3a48) == 0) && (*(int *)(iVar9 + 0x3d10) == -1)) {
    iVar12 = (int)*(float *)(iVar9 + 0x3dd8);
    local_a0 = (ulonglong)iVar12;
    if ((iVar12 < 0) && (iVar12 = 0, *(int *)(iVar9 + 0x2dc) < 0)) {
      *(undefined4 *)(iVar9 + 0x2dc) = 0;
      uVar10 = func_0x82eda700(0xffffffff83574900,0);
      *(uint *)(iVar9 + 0x2e0) = uVar10 & 0xffff;
    }
    iVar11 = func_0x82eda660(0xffffffff83574900,*(undefined4 *)(iVar9 + 0x2dc));
    if ((DAT_8357490a != 0) && (DAT_8333a3ac == 0)) {
      if (DAT_8333a3b0 == 0) {
        if (iVar12 < iVar11) {
          return;
        }
      }
      else {
        DAT_8333a3b0 = 0;
        if ((*(uint *)(iVar9 + 0x3aec) & 1) != 0) {
          FUN_82b6a658(iVar9,0xf,1,0);
        }
        if ((*(uint *)(iVar9 + 0x3ae8) & 1) != 0) {
          FUN_82b6a658(iVar9,0xe,1,0);
        }
      }
      if ((*(int **)(iVar9 + 0x3aa4) != (int *)0x0) &&
         (iVar12 = (**(code **)(**(int **)(iVar9 + 0x3aa4) + 0x24))(), iVar12 != 0)) {
        (**(code **)(**(int **)(iVar9 + 0x3aa4) + 0xc))();
      }
      local_a0 = local_a0 & 0xffffffff00000000;
      if (((*(int *)(iVar9 + 0x17c) == 0) ||
          (uVar13 = DAT_8333a890, uVar4 = DAT_8333a890,
          *(int *)(*(int *)(iVar9 + 0x17c) + 0x6c38) == 0)) &&
         (uVar8 = func_0x82ecf7e8(0,0), uVar13 = DAT_8333a888, uVar4 = DAT_8333a88c,
         (uVar8 & 1) != 0)) {
        uVar13 = DAT_8333a88c;
        uVar4 = DAT_8333a888;
      }
      local_a0 = CONCAT44(uVar13,uVar4);
      iVar12 = 0;
      pfVar18 = (float *)&local_a0;
      dVar20 = 0.0;
      piVar19 = (int *)(iVar9 + 0x17c);
      do {
        iVar11 = *piVar19;
        if (iVar11 != 0) {
          if ((1 < iVar12) || ((double)*pfVar18 <= dVar20)) {
            *(undefined4 *)(iVar11 + 0x39ec) = 1;
          }
          else {
            *(float *)(iVar11 + 0x39f0) = *pfVar18;
          }
          *(undefined4 *)(*piVar19 + 0x39dc) = 0xffffffff;
          func_0x82c8d4f8(*piVar19);
        }
        iVar12 = iVar12 + 1;
        pfVar18 = pfVar18 + 1;
        piVar19 = piVar19 + 1;
      } while (iVar12 < 10);
      func_0x82c35498();
      iVar12 = *(int *)(iVar9 + 0x17c);
      if (((*(int *)(iVar12 + 0x2c94) != 0) || (*(int *)(iVar12 + 0x2c98) != 0)) ||
         ((*(int *)(*(int *)(iVar9 + 0x180) + 0x2c94) != 0 ||
          (*(int *)(*(int *)(iVar9 + 0x180) + 0x2c98) != 0)))) {
        uVar5 = func_0x82b33760();
        func_0x82b33d18(uVar5,0);
      }
      lVar6 = func_0x82b33760();
      iVar12 = func_0x82cce0f8(lVar6 + 0x80,0);
      if (iVar12 != 0) {
        uVar5 = func_0x82b33760();
        func_0x82b33d18(uVar5,1);
      }
      lVar6 = 0;
      do {
        lVar7 = func_0x82b33760();
        func_0x82cce678(lVar7 + 0x80,lVar6);
        lVar6 = lVar6 + 1;
      } while ((int)lVar6 < 2);
      if ((DAT_8344ac7c != 0) && (DAT_8335d4a0 != 0)) {
        if ((*(int *)(DAT_8335d4a0 + 0x50) == 2) || (*(int *)(DAT_8335d4a0 + 0x50) == 5)) {
          func_0x822fceb8(*(undefined4 *)(DAT_8335d4a0 + 0x44));
        }
        if (*(int *)(DAT_8335d4a0 + 0x50) == 3) {
          func_0x82b6dd68(DAT_8344ac7c,5,2);
        }
      }
      iVar12 = DAT_835329a0;
      if (DAT_835329a0 != 0) {
        local_8c = 0xffffffff;
        puVar17 = local_88;
        local_88[0] = 0;
        lVar6 = 8;
        do {
          puVar17 = puVar17 + 1;
          *puVar17 = 0;
          lVar6 = lVar6 + -1;
        } while (lVar6 != 0);
        local_90 = 0x22;
        func_0x82d53c70(iVar12,&local_90);
        if ((DAT_83574904 != 0) && ((int)(uint)DAT_83574904 <= *(int *)(iVar9 + 0x2dc) + 1)) {
          local_8c = 0xffffffff;
          puVar17 = local_88;
          local_88[0] = 0;
          lVar6 = 8;
          do {
            puVar17 = puVar17 + 1;
            *puVar17 = 0;
            lVar6 = lVar6 + -1;
          } while (lVar6 != 0);
          local_90 = 0x24;
          func_0x82d53c70(iVar12,&local_90);
        }
      }
      iVar12 = DAT_8344ac98;
      if (DAT_8344ac98 != 0) {
        if (DAT_8344add0 != 0) {
          func_0x82b8cbf0(DAT_8344ac98,*(undefined4 *)(DAT_8344add0 + 0x40),
                          *(undefined4 *)(iVar9 + 0x2dc));
        }
        func_0x82b8b868(iVar12,0);
        func_0x82b8b868(iVar12,1);
        func_0x82b8cdd8(iVar12);
        func_0x82b8a168(iVar12);
        func_0x82b89b18(iVar12);
        func_0x82b8ea70(iVar12);
        func_0x82b885d0(iVar12);
      }
      if (*(int *)(iVar9 + 0x3a50) < 0) {
        if ((DAT_83574904 == 0) || (*(int *)(iVar9 + 0x2dc) + 1 < (int)(uint)DAT_83574904)) {
          uVar13 = FUN_82cebdb8(*(undefined4 *)(iVar9 + 0x3edc),100);
          *(undefined4 *)(iVar9 + 0x3d10) = uVar13;
          *(float *)(iVar9 + 0x3d14) = (float)dVar20;
          iVar12 = *(int *)(iVar9 + 0x2dc) + 1;
          if ((int)((uint)DAT_83574905 + (uint)DAT_83574904) <= iVar12) {
            iVar12 = (uint)DAT_83574905 + (uint)DAT_83574904;
          }
          *(int *)(iVar9 + 0x2dc) = iVar12;
          uVar10 = func_0x82eda700(0xffffffff83574900);
          *(uint *)(iVar9 + 0x2e0) = uVar10 & 0xffff;
          if (DAT_8335c890 != 0) {
            func_0x822b5010();
          }
          iVar12 = func_0x82b7baa8(iVar9,0);
          if (iVar12 != 0) {
            *(undefined4 *)(iVar12 + 0x74e0) = 2;
          }
          func_0x82b6fb78(DAT_8344ac80);
          func_0x82b6e4a0(DAT_8344ac80,*(undefined4 *)(iVar9 + 0x2dc));
          *(undefined4 *)(DAT_8344ac80 + 0x120) = 0;
          func_0x82b33760();
          func_0x82b3af38();
          uVar5 = func_0x82b33760();
          func_0x828d5820(uVar5,1);
          if (DAT_8353280c != 0) {
            func_0x82ce7208(DAT_8353280c,1);
          }
          uVar5 = func_0x82babc18();
          func_0x82babd08(uVar5,0x10);
          *(float *)(iVar9 + 0x3dd8) = (float)dVar20;
          *(float *)(iVar9 + 0x3de8) = (float)dVar20;
          *(undefined4 *)(iVar9 + 0x2f4) = 0;
          *(float *)(iVar9 + 0x3dec) = (float)dVar20;
          if (DAT_835769e0 != 0) {
            func_0x82bc6778();
          }
          *(undefined4 *)(iVar9 + 0x340) = 1;
          *(undefined4 *)(iVar9 + 0x348) = 1;
        }
        else {
          func_0x82b6fb78(DAT_8344ac80);
          *(undefined4 *)(DAT_8344ac80 + 0x120) = 0;
          uVar5 = func_0x82b31bd8();
          func_0x82b31be8(uVar5,0x19);
          lVar6 = func_0x82b6fdc8(DAT_8344ac80);
          iVar12 = (int)lVar6;
          if ((((iVar12 == 6) || (iVar12 == 7)) || (iVar12 == 8)) || (bVar1 = false, iVar12 == 9)) {
            bVar1 = true;
          }
          bVar3 = DAT_83574905 != 0;
          iVar11 = func_0x82b6f0d8(DAT_8344ac80);
          if (((bVar1) && (bVar3)) && (iVar11 == 0)) {
            *(int *)(iVar9 + 0x3a60) = iVar12;
            *(undefined4 *)(iVar9 + 0x3a48) = 1;
            *(uint *)(iVar9 + 0x3d70) = *(uint *)(iVar9 + 0x3d70) | 0x4000;
            uVar13 = FUN_82cebdb8(*(undefined4 *)(iVar9 + 0x3edc),300);
            *(float *)(iVar9 + 0x3d14) = (float)dVar20;
            *(undefined4 *)(iVar9 + 0x3d10) = uVar13;
            iVar12 = *(int *)(iVar9 + 0x2dc) + 1;
            if ((int)((uint)DAT_83574905 + (uint)DAT_83574904) <= iVar12) {
              iVar12 = (uint)DAT_83574905 + (uint)DAT_83574904;
            }
            *(int *)(iVar9 + 0x2dc) = iVar12;
            uVar10 = func_0x82eda700(0xffffffff83574900);
            *(uint *)(iVar9 + 0x2e0) = uVar10 & 0xffff;
            iVar12 = func_0x82b7baa8(iVar9,0);
            if (iVar12 != 0) {
              *(undefined4 *)(iVar12 + 0x74e0) = 5;
            }
            func_0x82b6e4a0(DAT_8344ac80,*(undefined4 *)(iVar9 + 0x2dc));
            func_0x82b33760();
            func_0x82b3ae60();
            if (DAT_8353280c != 0) {
              func_0x82ce7208(DAT_8353280c,2);
            }
            uVar5 = func_0x82babc18();
            func_0x82babd08(uVar5,0x10);
            *(float *)(iVar9 + 0x3dec) = (float)dVar20;
            *(float *)(iVar9 + 0x3dd8) = (float)dVar20;
            *(float *)(iVar9 + 0x3de8) = (float)dVar20;
            *(undefined4 *)(iVar9 + 0x2f4) = 0;
            if (DAT_835769e0 != 0) {
              func_0x82bc6778();
            }
          }
          else {
            iVar12 = 0;
            if (((DAT_83574a00 != 0) && (cVar14 = func_0x82ee8980(), cVar14 == '\n')) &&
               (DAT_8335d4a0 != 0)) {
              iVar12 = func_0x822dd350();
            }
            iVar11 = DAT_8344ac80;
            if ((((DAT_83574900 == 0x12) || (DAT_83574900 == 0x14)) || (iVar12 != 0)) && (bVar1)) {
              lVar7 = 0;
              if (DAT_83574900 == 0x14) {
                uVar8 = func_0x827a87d8(0);
              }
              else {
                uVar8 = func_0x827a87d0();
                uVar8 = uVar8 + ((uVar8 & 0xffffffff) / 100) * -100;
              }
              uVar16 = lVar6 - 6;
              DAT_83541ec0 = 1;
              if ((uVar16 & 0xffffffff) < 4) {
                bVar1 = (int)uVar16 != 0;
                if (((lVar6 == 7 && bVar1) || (uVar16 == 2 && bVar1)) || (bVar1)) {
                  lVar7 = 1;
                }
                else {
                  lVar7 = 2;
                }
              }
              lVar6 = (ulonglong)*(uint *)(iVar11 + 4) - 1;
              if (-1 < lVar6) {
                lVar15 = lVar6 * 0x19c;
                do {
                  iVar12 = *(int *)(iVar11 + 8) + (int)lVar15;
                  if ((*(int *)(iVar12 + 0x198) != 5) &&
                     (*(int *)(iVar12 + 400) == *(int *)(iVar12 + 0x194))) {
                    lVar7 = lVar7 + -1;
                    iVar2 = (((int)uVar8 >> 0x1f) + (uint)(0x31 < uVar8) + 100) * 4;
                    *(int *)(iVar2 + iVar12) = *(int *)(iVar2 + iVar12) + -1;
                    if (lVar7 < 1) break;
                  }
                  lVar6 = lVar6 + -1;
                  lVar15 = lVar15 + -0x19c;
                } while (-1 < lVar6);
              }
              lVar6 = func_0x82b6fdc8(DAT_8344ac80);
            }
            func_0x82b85b10(iVar9,0xffffffffffffffff,lVar6);
          }
        }
      }
    }
  }
  return;
}

