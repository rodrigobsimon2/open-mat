// rea decompile_all
// name: entry
// address: 0x82223668
// body: available
// range: 0x82223668-0x822236c7 inclusive
// range: 0x822247c8-0x822247d7 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  ushort uVar1;
  bool bVar2;
  char cVar3;
  int *piVar6;
  undefined8 uVar4;
  undefined8 uVar5;
  uint uVar7;
  char cVar11;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined8 uVar12;
  undefined4 uVar13;
  uint *puVar14;
  uint *puVar15;
  ulonglong uVar16;
  float *pfVar18;
  longlong lVar19;
  uint uStack_70;
  int iStack_6c;
  undefined4 uStack_64;
  uint auStack_60 [24];
  short sVar17;
  
  piVar6 = (int *)FUN_82efc8fc();
  uVar4 = func_0x822d42a8();
  uVar5 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  if (piVar6[4] < 0x19) {
    func_0x82b48708(1);
  }
  switch(piVar6[4]) {
  case 0:
    (**(code **)(*piVar6 + 0x1c))(piVar6);
    uVar7 = piVar6[3];
    if (uVar7 < 6) {
      if (uVar7 == 0) {
        uRam8333a0cc = 0;
        piVar6[4] = 1;
        func_0x8279d358(uVar5);
        return;
      }
      if (((((uVar7 != 1) && (uVar7 != 2)) && (uVar7 != 3)) && ((uVar7 != 4 && (DAT_83574900 != 8)))
          ) && ((DAT_83574900 != 9 && ((DAT_83574902 != '\x01' && (DAT_83574902 != '\x02')))))) {
        uRam8333a0cc = 0;
        func_0x82ee8998(DAT_83574a00);
        piVar6[4] = 0x14;
        func_0x8279d358(uVar5);
        return;
      }
    }
    piVar6[4] = 0x19;
    func_0x8279d358(uVar5);
    break;
  case 1:
    (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,10,1);
    (**(code **)(*DAT_83574a10 + 0x34))(DAT_83574a10,0xffffffffffffffff);
    piVar6[4] = 2;
    func_0x8279d358(uVar5);
    break;
  case 2:
    iVar10 = (**(code **)(*DAT_83574a10 + 0x38))();
    if (iVar10 != 0) {
      piVar6[4] = 0xc;
      func_0x8279d358(uVar5);
      return;
    }
  default:
    goto LAB_822247c8;
  case 10:
    (**(code **)(*piVar6 + 0x34))(piVar6);
    func_0x8279d358(uVar5);
    break;
  case 0xc:
    if (piVar6[0xd] == 0) {
      func_0x82ee8998(DAT_83574a00);
      piVar6[4] = (-(uint)(piVar6[3] != 0) & 0xc) + 0xd;
      func_0x8279d358(uVar5);
      return;
    }
  case 0x19:
LAB_8222432c:
    piVar6[4] = 0x1a;
    func_0x8279d358(uVar5);
    break;
  case 0xd:
    uVar4 = func_0x82b31bd8();
    FUN_82b31be8(uVar4,0x11);
    iVar10 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x1e);
    if (iVar10 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x1e,0);
    }
    (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x1e,0);
    func_0x828f0338(DAT_834458f8,1);
    uRam8333a0cc = 0;
    piVar6[4] = 0xe;
    func_0x8279d358(uVar5);
    break;
  case 0xe:
    iVar10 = (**(code **)(*DAT_83574a14 + 0x90))(DAT_83574a14,0x1e);
    if (iVar10 != 0) {
      uVar7 = func_0x82b4e0d0(DAT_83574a14,0x1e);
      iVar10 = (**(code **)(*DAT_83574a14 + 0x68))(DAT_83574a14,0x1e);
      (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0x1e);
      if (iVar10 != 0) {
        iVar9 = 2;
        if (iVar10 != 2) {
          iVar9 = 1;
        }
        piVar6[0xd] = iVar9;
      }
      if (piVar6[0xd] == 0) {
        if (uVar7 == 0) {
          uVar16 = func_0x8234b168(DAT_8335e8ac,0);
          uVar16 = ((uVar16 & 0xffffffff) >> 0x1f) - 1 & uVar16;
          iVar10 = func_0x8234b1c8(DAT_8335e8ac,uVar16);
          piVar6[0xc] = 0x21;
          uRam83574945 = 0x21;
          cRam83574946 = (char)uVar16;
          piVar6[4] = (-(uint)((*(byte *)(iVar10 + 0x18) & 0x80) != 0) & 0xfffffffe) + 0x11;
          func_0x8279d358(uVar5);
          return;
        }
        if (uVar7 != 1) {
          if (2 < uVar7) {
            piVar6[4] = 0x12;
            func_0x8279d358(uVar5);
            return;
          }
          uVar16 = func_0x8234b168(DAT_8335e8ac,2);
          uVar16 = ((uVar16 & 0xffffffff) >> 0x1f) - 1 & uVar16;
          iVar10 = func_0x8234b1c8(DAT_8335e8ac,uVar16);
          piVar6[0xc] = 0x20;
          uRam83574945 = 0x20;
          cRam83574946 = (char)uVar16;
          piVar6[4] = (-(uint)((*(byte *)(iVar10 + 0x18) & 0x80) != 0) & 0xfffffffe) + 0x11;
          func_0x8279d358(uVar5);
          return;
        }
        uVar16 = func_0x8234b168(DAT_8335e8ac,1);
        uVar16 = ((uVar16 & 0xffffffff) >> 0x1f) - 1 & uVar16;
        iVar10 = func_0x8234b1c8(DAT_8335e8ac,uVar16);
        piVar6[0xc] = 0x1f;
        uRam83574945 = 0x1f;
        cRam83574946 = (char)uVar16;
        piVar6[4] = (-(uint)((*(byte *)(iVar10 + 0x18) & 0x80) != 0) & 0xfffffffe) + 0x11;
        func_0x8279d358(uVar5);
        return;
      }
      goto LAB_8222432c;
    }
    goto LAB_822247c8;
  case 0xf:
    if (piVar6[0xd] == 0) {
      puVar14 = auStack_60;
      lVar19 = 6;
      do {
        puVar14 = puVar14 + 1;
        *puVar14 = 0;
        cVar3 = cRam83574946;
        lVar19 = lVar19 + -1;
      } while (lVar19 != 0);
      puVar15 = auStack_60;
      puVar14 = (uint *)0x83541ea8;
      lVar19 = 6;
      do {
        puVar14 = puVar14 + 1;
        puVar15 = puVar15 + 1;
        *puVar15 = *puVar14;
        lVar19 = lVar19 + -1;
      } while (lVar19 != 0);
      uStack_64 = DAT_835470c8;
      uStack_70 = DAT_8357490c >> 10 & 1;
      auStack_60[0] = (uint)bRam83574903;
      iStack_6c = (int)cVar3;
      cVar11 = func_0x82ee8980(DAT_83574a00);
      iVar10 = DAT_8335e8ac;
      if ((cVar11 == '\v') && (DAT_8335e8ac != 0)) {
        iVar9 = DAT_8335e8ac + 8;
        if (-1 < cVar3) {
          iVar8 = func_0x8234b1c8(DAT_8335e8ac,cVar3);
          uVar1 = *(ushort *)(iVar10 + 0xa4) >> 4 & 0xf;
          uVar4 = func_0x8234b938(DAT_8335e8ac + 0x1fc,uVar1,cVar3);
          iVar10 = func_0x8234b540(DAT_8335e8ac,uVar1,uVar4);
          iStack_6c = (int)cVar3;
          puVar15 = auStack_60;
          puVar14 = (uint *)(iVar8 + -4);
          lVar19 = 6;
          iVar9 = (iVar10 + 5) * 0xc + iVar9;
          uVar1 = *(ushort *)(iVar9 + 8);
          uStack_64 = *(undefined4 *)(iVar9 + 4);
          uStack_70 = uVar1 & 7;
          auStack_60[0] = uVar1 >> 6 & 7;
          do {
            puVar14 = puVar14 + 1;
            puVar15 = puVar15 + 1;
            *puVar15 = *puVar14;
            lVar19 = lVar19 + -1;
          } while (lVar19 != 0);
        }
        FUN_82efcac0(DAT_8335e8ac + 0x420,&uStack_70,0x2c);
      }
      iVar10 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,piVar6[0xc]);
      if (iVar10 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,piVar6[0xc],0);
      }
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,piVar6[0xc],0);
      piVar6[4] = 0x10;
      func_0x8279d358(uVar5);
      return;
    }
    goto LAB_8222432c;
  case 0x10:
    iVar10 = (**(code **)(*DAT_83574a14 + 0x90))(DAT_83574a14,piVar6[0xc]);
    if (iVar10 != 0) {
      iVar10 = (**(code **)(*DAT_83574a14 + 0x68))(DAT_83574a14,piVar6[0xc] & 0xffff);
      if (iVar10 != 0) {
        iVar9 = 2;
        if (iVar10 != 2) {
          iVar9 = 1;
        }
        piVar6[0xd] = iVar9;
      }
      (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,piVar6[0xc]);
      piVar6[4] = (-(uint)(piVar6[0xd] != 0) & 0xd) + 0xd;
      func_0x8279d358(uVar5);
      return;
    }
    goto LAB_822247c8;
  case 0x11:
    piVar6[3] = 2;
    piVar6[4] = 0x19;
    DAT_83574940 = 0xffffffff;
    func_0x8279d358(uVar5);
    break;
  case 0x12:
    (**(code **)(*DAT_83574a10 + 0x50))(DAT_83574a10,0);
    (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,0x12,1);
    (**(code **)(*DAT_83574a10 + 0x34))(DAT_83574a10,0xffffffffffffffff);
    piVar6[4] = 0x13;
    func_0x8279d358(uVar5);
    break;
  case 0x13:
    iVar10 = (**(code **)(*DAT_83574a10 + 0x38))();
    if (iVar10 != 0) {
      piVar6[4] = 0x14;
      func_0x8279d358(uVar5);
      return;
    }
    goto LAB_822247c8;
  case 0x14:
    piVar6[8] = 0x43340000;
    piVar6[9] = 0x44160000;
    piVar6[7] = 0;
    func_0x82b33760();
    func_0x82b3b378();
    piVar6[4] = (-(uint)(piVar6[0xd] != 0) & 5) + 0x15;
    func_0x8279d358(uVar5);
    break;
  case 0x15:
    pfVar18 = (float *)(piVar6 + 7);
    if ((float)piVar6[7] < (float)piVar6[9]) {
      *pfVar18 = DAT_833c80f0 * DAT_8333a044 + (float)piVar6[7];
    }
    bVar2 = true;
    func_0x82b33760();
    iVar10 = func_0x82b33c50();
    if ((iVar10 == 0x6eddaeb0) || (iVar10 == 0x6eddaeb3)) {
      bVar2 = false;
    }
    iVar10 = func_0x8279f778(DAT_8333a048);
    if (((*pfVar18 < (float)piVar6[9]) || (!bVar2)) && (piVar6[0xd] == 0)) {
      if ((piVar6[0xf] == 0) ||
         (((*(uint *)(iVar10 + 0xc) & 0x100) == 0 && ((*(uint *)(iVar10 + 0xc) & DAT_83322404) == 0)
          ))) goto LAB_822247c8;
      FUN_827d26f8(DAT_833dfa84,0x3e2ab9ba,3);
      *pfVar18 = (float)piVar6[9];
      func_0x82b33760();
      func_0x82b33830();
      piVar6[0xf] = 0;
      piVar6[6] = 1;
    }
    iVar10 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x25);
    if (iVar10 == 0) {
      piVar6[4] = 0x17;
      func_0x8279d358(uVar5);
    }
    else {
      (**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,0x25,0);
      piVar6[4] = 0x16;
      func_0x8279d358(uVar5);
    }
    break;
  case 0x16:
    iVar10 = (**(code **)(*DAT_83574a14 + 0x90))(DAT_83574a14,0x25);
    if (iVar10 != 0) {
      (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0x25);
      (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,0x12,1);
      piVar6[4] = 0x17;
      func_0x8279d358(uVar5);
      return;
    }
    goto LAB_822247c8;
  case 0x17:
    (**(code **)(*piVar6 + 0x28))(piVar6);
    uVar12 = func_0x82b31bd8();
    FUN_82b31be8(uVar12,0);
    uVar12 = func_0x82b31bd8();
    FUN_82b31be8(uVar12,0x10);
    uVar12 = func_0x822d4420(uVar4);
    piVar6[10] = (int)uVar12;
    if (-1 < (int)uVar12) {
      if (*(uint *)(DAT_833c80b4 + 0x18) < 0x32) {
        uVar13 = 0;
      }
      else {
        uVar13 = *(undefined4 *)(*(int *)(DAT_833c80b4 + 0x1c) + 0xc4);
      }
      func_0x822d5770(uVar4,uVar12,0x32,uVar13,0,0);
    }
    piVar6[4] = 0x18;
    func_0x8279d358(uVar5);
    break;
  case 0x18:
    if ((piVar6[10] < 0) || (iVar10 = func_0x822d4780(uVar4), iVar10 != 0)) {
      piVar6[4] = 0x19;
      piVar6[10] = -1;
      func_0x8279d358(uVar5);
      return;
    }
    iVar10 = func_0x822d4470(uVar4,piVar6[10]);
    if ((iVar10 != 0) &&
       (((iVar10 = func_0x8279f778(DAT_8333a048), piVar6[5] != 0 &&
         ((*(uint *)(iVar10 + 0xc) & DAT_83322404) != 0)) || (piVar6[0xd] != 0)))) {
      if ((*(uint *)(iVar10 + 0xc) & DAT_83322404) != 0) {
        FUN_827d26f8(DAT_833dfa84,0x3e2ab9ba,3);
      }
      func_0x822d4508(uVar4,piVar6[10]);
      piVar6[5] = 0;
      piVar6[6] = 1;
      func_0x8279d358(uVar5);
      return;
    }
    goto LAB_822247c8;
  case 0x1a:
    if (DAT_83574a00 != 0) {
      func_0x82ee9bb0(DAT_83574a00,0xffffffffffffffff,0,0x1b,0);
    }
    if (((2 < piVar6[3]) && (piVar6[3] < 6)) && (DAT_8335d4a0 != 0)) {
      func_0x82309610(*(undefined4 *)(DAT_8335d4a0 + 0x4c),DAT_83574944);
    }
    iVar10 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x1e);
    if (iVar10 != 0) {
      (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0x1e);
    }
    piVar6[4] = 0x1b;
    func_0x8279d358(uVar5);
    break;
  case 0x1b:
    if (*(int *)(iRam833c8104 + 0x9c) != 0) {
      if (piVar6[0xb] != 0) {
        piVar6[0xb] = piVar6[0xb] + -1;
        func_0x8279d358(uVar5);
        return;
      }
      iVar10 = func_0x82eced38();
      if ((iVar10 != 0) && (((piVar6[0xd] != 0 || (piVar6[3] == 0)) && (iRam8344ac4c != 0)))) {
        func_0x82b43948();
      }
      func_0x8222f898(0);
      func_0x82227738();
      if (piVar6[0xd] != 0) {
        if (piVar6[0xd] == 2) {
          func_0x829f93f0(DAT_834458f8,0xfffffffffaf0ca5b);
          if (DAT_8335e8ac != 0) {
            func_0x82308a00();
          }
        }
        else {
          func_0x829f93f0(DAT_834458f8,0xfffffffffabc0263);
        }
      }
      if (piVar6[3] == 0) {
        if (DAT_8344ac48 != 0) {
          func_0x822235b0();
        }
        if (DAT_83577410 != 0) {
          func_0x82eeb9e0();
        }
        func_0x822d4590(uVar4);
        piVar6[4] = 0x1c;
        func_0x8279d358(uVar5);
        return;
      }
      if (DAT_8344ac48 != 0) {
        func_0x82b41208();
      }
      piVar6[4] = 0x1c;
      func_0x8279d358(uVar5);
      return;
    }
    goto LAB_822247c8;
  case 0x1c:
    if ((((DAT_833dfa84 == 0) || (iVar10 = *(int *)(DAT_833dfa84 + 0x38), iVar10 == 0)) ||
        ((iVar9 = func_0x827d3c48(iVar10), iVar9 != 0 &&
         (iVar10 = func_0x827d4580(iVar10), iVar10 != 0)))) &&
       ((iVar10 = func_0x82eced38(), iVar10 == 0 ||
        ((((piVar6[0xd] == 0 && (piVar6[3] != 0)) || (iRam8344ac4c == 0)) ||
         (iVar10 = func_0x82b43280(), iVar10 != 0)))))) {
      if ((piVar6[3] == 0) && (DAT_83577410 != 0)) {
        iVar10 = func_0x82eeba40();
        if (iVar10 != 0) goto LAB_822247c8;
        func_0x82223038();
      }
      if (*(int *)(iRam833c8104 + 0x9c) != 0) {
        func_0x8225d470();
        iVar10 = func_0x8225e0b8();
        if (iVar10 == 0) {
          (**(code **)(*piVar6 + 0x2c))(piVar6);
          if (piVar6[0xd] == 1) {
            piVar6[0xe] = 1;
            piVar6[3] = -2;
            piVar6[4] = 0x1d;
            func_0x8279d358(uVar5);
            return;
          }
          (**(code **)(*piVar6 + 0x30))(piVar6);
          iVar10 = piVar6[3];
          if (iVar10 == 1) {
            DAT_83574944 = DAT_83574944 + '\x01';
LAB_82224784:
            uVar4 = func_0x8279c6c8();
            func_0x8279d358(6);
            iVar10 = func_0x82220188(0x210);
            if (iVar10 != 0) {
              func_0x82231fb8();
            }
            func_0x8279d358(uVar4);
          }
          else {
            if (iVar10 == 2) goto LAB_82224784;
            if (iVar10 == 3) {
              if (DAT_8335d4a0 != 0) {
                iVar10 = func_0x82308d40(*(undefined4 *)(DAT_8335d4a0 + 0x4c));
                if (iVar10 == 0) goto LAB_82224784;
                if (iVar10 == 1) {
                  if (DAT_83574a00 != 0) {
                    func_0x82ee9f88();
                  }
                  func_0x822270b0();
                }
              }
            }
            else {
              if ((iVar10 == 5) &&
                 (iVar10 = func_0x82302e28(*(undefined4 *)(DAT_8335d4a0 + 0x18)), iVar10 != 0)) {
                sVar17 = (short)*(undefined4 *)(iVar10 + 0x20);
                uVar16 = (ulonglong)sVar17;
                if ((uVar16 & 0xffffffff) < 4) {
                  if (sVar17 == 0) {
                    uVar4 = func_0x82b31bd8();
                    uVar12 = 0xb;
                  }
                  else if (uVar16 == 1) {
                    uVar4 = func_0x82b31bd8();
                    uVar12 = 9;
                  }
                  else if (uVar16 == 2) {
                    uVar4 = func_0x82b31bd8();
                    uVar12 = 10;
                  }
                  else {
                    uVar4 = func_0x82b31bd8();
                    uVar12 = 0xc;
                  }
                  FUN_82b31be8(uVar4,uVar12);
                }
              }
              if ((piVar6[0xd] != 2) && (DAT_83574a00 != 0)) {
                func_0x82ee9f88();
              }
              func_0x822270b0();
            }
          }
          (**(code **)*piVar6)(piVar6,1);
        }
      }
    }
LAB_822247c8:
    func_0x8279d358(uVar5);
  }
  return;
}

