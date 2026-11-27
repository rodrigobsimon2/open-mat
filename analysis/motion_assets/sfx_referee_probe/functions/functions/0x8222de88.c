// rea decompile_all
// name: FUN_8222de88
// address: 0x8222de88
// body: available
// range: 0x8222de88-0x8222debf inclusive
// range: 0x8222df98-0x8222f0fb inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8222de88(void)

{
  float fVar1;
  undefined4 uVar2;
  int *piVar4;
  int iVar5;
  int iVar6;
  byte bVar8;
  undefined8 uVar3;
  char cVar9;
  int iVar7;
  code *pcVar10;
  longlong lVar11;
  double dVar12;
  int local_70;
  int local_6c;
  undefined4 local_68;
  
  piVar4 = (int *)FUN_82efc8f8();
  iVar7 = piVar4[0x4f];
  switch(iVar7) {
  case 0:
    if (piVar4[0x5c] == 0) {
      iVar6 = (**(code **)(*piVar4 + 0x100))(piVar4);
      if (iVar6 == 0) {
        func_0x822b6578(DAT_8335c890);
        piVar4[0x4f] = 2;
      }
      else {
        uVar3 = func_0x8279c6c8();
        func_0x8279d358(0x1b);
        func_0x822b69a0(DAT_8335c890,0x16,*(undefined4 *)(DAT_83574a08 + 0x180));
        func_0x822b69a0(DAT_8335c890,0x17,*(undefined4 *)(DAT_83574a08 + 0x17c));
        func_0x822b94f0(DAT_8335c890,5,2,0);
        piVar4[0x4f] = 1;
        func_0x8279d358(uVar3);
      }
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 1:
    func_0x822b74f0(DAT_8335c890,7,0);
    iVar6 = func_0x822b7650(DAT_8335c890,0);
    if (iVar6 == 0) goto switchD_8222debc_caseD_18;
    if (piVar4[0x5c] == 0) {
      func_0x822b6578(DAT_8335c890);
      piVar4[0x4f] = 2;
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 2:
    if (piVar4[0x5c] == 0) {
      iVar6 = func_0x82ecf7c0();
      if ((((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) &&
          ((DAT_835748f4 < 0x1e || (0x27 < DAT_835748f4)))) &&
         (((iVar6 == 0 || ((_DAT_83574960 & 4) == 0)) &&
          (iVar6 = func_0x822b8ed0(DAT_8335c890), iVar6 == 0)))) goto switchD_8222debc_caseD_18;
      iVar6 = func_0x82ed0a50();
      if (iVar6 != 0) {
        func_0x82748d38();
        func_0x8222ac30(piVar4);
        piVar4[0x4f] = 8;
        func_0x82eea060(DAT_83574a00);
        func_0x82ee8998(DAT_83574a00);
        goto switchD_8222debc_caseD_18;
      }
      if ((DAT_83574a00 != 0) && (cVar9 = func_0x82ee8980(), cVar9 == '\n')) {
        func_0x82748d38();
        func_0x8222ac30(piVar4);
        piVar4[0x4f] = 8;
        goto switchD_8222debc_caseD_18;
      }
LAB_8222e25c:
      piVar4[0x4f] = 8;
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 3:
    iVar6 = (**(code **)(*DAT_83574a14 + 0x90))(DAT_83574a14,0x23);
    if ((iVar6 == 0) || (iVar6 = (**(code **)(*DAT_83574a14 + 0x90))(DAT_83574a14,0x24), iVar6 == 0)
       ) goto switchD_8222debc_caseD_18;
    (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0x23);
    (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0x24);
    (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,0xb,1);
    if (piVar4[0x5c] == 0) {
      func_0x82748d38();
      func_0x8222ac30(piVar4);
      func_0x82b33760();
      func_0x82b33c68();
      goto LAB_8222e25c;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 4:
    if (piVar4[0x5c] == 0) {
      func_0x82ee9f88(DAT_83574a00);
      if (*(int *)(DAT_83574a08 + 0x17c) != 0) {
        func_0x822b69a0(DAT_8335c890,0);
      }
      if (*(int *)(DAT_83574a08 + 0x180) != 0) {
        func_0x822b69a0(DAT_8335c890,1);
      }
      if (*(int *)(DAT_83574a08 + 0x184) != 0) {
        func_0x822b69a0(DAT_8335c890,2);
      }
      func_0x822b94f0(DAT_8335c890,7,2,0);
      (**(code **)(*DAT_83574a10 + 0x50))(DAT_83574a10,0);
      (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,8,1);
      (**(code **)(*DAT_83574a10 + 0x34))(DAT_83574a10,0xffffffffffffffff);
      piVar4[0x4f] = 5;
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 5:
    if (piVar4[0x5c] == 0) {
      iVar6 = func_0x822b75a0(DAT_8335c890,0);
      if (iVar6 != 0) {
        lVar11 = 3;
        do {
          iVar6 = func_0x822b6da0(DAT_8335c890,&local_70,lVar11,0);
          if (iVar6 != 0) {
            iVar6 = local_6c * 0x50e8;
            (&DAT_83541fe0)[local_6c * 0x143a] = local_70 * 100;
            *(undefined4 *)(&DAT_83541ffc + iVar6) = 0;
            *(undefined4 *)(&DAT_83541ff8 + iVar6) = 0xffffffff;
            *(undefined4 *)(&DAT_83541fe8 + iVar6) = 9;
            *(undefined4 *)(&DAT_83541ff8 + iVar6) = local_68;
          }
          lVar11 = lVar11 + 1;
        } while ((int)lVar11 < 10);
        func_0x822b74f0(DAT_8335c890,7,0);
        piVar4[0x4f] = 6;
      }
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 6:
    if (piVar4[0x5c] == 0) {
      iVar6 = (**(code **)(*DAT_83574a10 + 0x38))();
      if (iVar6 != 0) {
        iVar6 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x65);
        if (iVar6 == 0) {
          (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x65,0);
        }
        iVar6 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x16);
        if (iVar6 == 0) {
          (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x16,0);
        }
        iVar6 = func_0x822b7650(DAT_8335c890,0);
        if ((iVar6 != 0) && ((DAT_83574a54 == 0 || (iVar6 = func_0x82bc2cf8(), iVar6 != 0)))) {
          func_0x82eea060(DAT_83574a00);
          func_0x82ee8998(DAT_83574a00);
          cVar9 = '\x03';
          piVar4[0x4f] = 9;
          if (DAT_83574a00 != 0) {
            cVar9 = func_0x82ee8980(DAT_83574a00);
          }
          if ((cVar9 == '\v') || (cVar9 == '\n')) {
            func_0x822cab28();
            func_0x822b9598(DAT_8335c890,0);
            _DAT_83574960 = _DAT_83574960 & 0xffbfffff;
            piVar4[0x72] = DAT_83574928;
            DAT_83574928 = 1;
            piVar4[0x4f] = 7;
          }
        }
      }
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 7:
    iVar6 = func_0x822b9758(DAT_8335c890);
    if (iVar6 == 0) {
      iVar6 = func_0x82ed08e0();
      if (iVar6 != 0) {
        func_0x82b48500(0);
      }
      func_0x82746a80(DAT_833c80a8,0,0,0,0xff);
      func_0x82746ae0(DAT_833c80a8,0,0,0,0,0x1e,0x34);
      piVar4[0x4f] = 0x12;
      if (*(int *)(DAT_83574a08 + 0x17c) != 0) {
        func_0x82b622f8(*(int *)(DAT_83574a08 + 0x17c),5,0,1);
      }
      if (*(int *)(DAT_83574a08 + 0x180) != 0) {
        func_0x82b622f8(*(int *)(DAT_83574a08 + 0x180),5,0,1);
      }
      if (DAT_83574a08 != 0) {
        func_0x82bc2890(DAT_83574a08);
      }
      if (DAT_833c8108 != 0) {
        func_0x82750f48();
      }
      if (DAT_833c810c != 0) {
        func_0x8274bf28();
      }
      uVar2 = DAT_833b98b8;
      _DAT_83574960 = _DAT_83574960 & 0xffdfffff;
      DAT_83574928 = piVar4[0x72];
      uVar3 = func_0x82b7b2f8(DAT_83574a08);
      func_0x8273bd00(uVar2,uVar3,0xffffffffffffffff);
      func_0x822ca508();
      (**(code **)(*piVar4 + 0x4c))(piVar4);
      func_0x822b64d8(DAT_8335c890,0);
    }
    else if (piVar4[0x5c] != 0) {
      *(undefined4 *)(DAT_8335c890 + 0x91c) = 0;
      func_0x822baef8(DAT_8335c890,0);
    }
    goto switchD_8222debc_caseD_18;
  case 8:
    func_0x82748dc8();
    iVar6 = func_0x82ed08e0();
    if (iVar6 == 0) {
      iVar6 = func_0x82eda3e8(0xffffffff83574900);
      if (iVar6 == 0) {
        func_0x82eea060(DAT_83574a00);
      }
      if (piVar4[0x5c] == 0) {
        if ((((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) && (DAT_83574900 != 0xd)) &&
           (DAT_83574900 != 0x15)) {
          piVar4[0x4f] = 0xf;
          goto switchD_8222debc_caseD_18;
        }
        iVar6 = func_0x82ed9e68(0xffffffff83541fe0);
        iVar5 = func_0x82eda3e8(0xffffffff83574900);
        if (((iVar5 == 0) && (iVar6 != 0)) && (DAT_83574a00 != 0)) {
          func_0x82ee8998();
        }
        goto LAB_8222e448;
      }
      pcVar10 = *(code **)(*piVar4 + 0x10c);
    }
    else {
      iVar6 = (**(code **)(*piVar4 + 0xa4))(piVar4,0);
      if (iVar6 == 0) goto switchD_8222debc_caseD_18;
      func_0x82eea060(DAT_83574a00);
      if (piVar4[0x5c] == 0) {
        bVar8 = 3;
        if (DAT_83574a00 != 0) {
          bVar8 = func_0x82ee8980();
        }
        iVar6 = func_0x82ed0c00();
        if (((iVar6 == 0) || (DAT_83574902 == '\x01')) ||
           ((DAT_83574902 == '\x02' || ((bVar8 == 0xb || (bVar8 == 10)))))) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            piVar4[0x4f] = 0xf;
          }
          else {
            piVar4[0x4f] = 9;
            if ((DAT_83574a00 != 0) && (((5 < bVar8 && (bVar8 < 0xb)) || (DAT_83574940 != 0)))) {
              func_0x82ee8998();
            }
          }
        }
        else {
          piVar4[0x4f] = 4;
        }
        goto switchD_8222debc_caseD_18;
      }
      pcVar10 = *(code **)(*piVar4 + 0x10c);
    }
    break;
  case 9:
    if (piVar4[0x5c] == 0) {
      if (*(int *)(DAT_83574a08 + 0x17c) != 0) {
        func_0x82b622f8(*(int *)(DAT_83574a08 + 0x17c),5,0,1);
      }
      if (*(int *)(DAT_83574a08 + 0x180) != 0) {
        func_0x82b622f8(*(int *)(DAT_83574a08 + 0x180),5,0,1);
      }
      (**(code **)(*piVar4 + 0xf0))(piVar4);
      if ((DAT_83574902 == '\x01') || (bVar8 = 0, DAT_83574902 == '\x02')) {
        bVar8 = 1;
      }
      piVar4[0x4f] = (-(uint)bVar8 & 2) + 10;
      if (DAT_8344ac84 != 0) {
        lVar11 = 6;
        do {
          func_0x828d5820(DAT_8344ac84,1,0);
          lVar11 = lVar11 + -1;
        } while (lVar11 != 0);
      }
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 10:
    iVar6 = func_0x82ed0808();
    if ((iVar6 != 0) && (iVar6 = (**(code **)(*piVar4 + 0xa4))(piVar4,1), iVar6 == 0))
    goto switchD_8222debc_caseD_18;
    if (piVar4[0x5c] == 0) {
      piVar4[0x4f] = 0xb;
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 0xb:
    if (piVar4[0x5c] == 0) {
      if (piVar4[0x51] == 0x35) {
        piVar4[0x4f] = 0xf;
      }
      else {
        piVar4[0x4f] = 0xc;
      }
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 0xc:
    iVar6 = func_0x82ed08e0();
    if ((iVar6 != 0) && (iVar6 = (**(code **)(*piVar4 + 0xf4))(piVar4), iVar6 == 0))
    goto switchD_8222debc_caseD_18;
    pcVar10 = *(code **)(*piVar4 + 0xf8);
    break;
  case 0xd:
    if (piVar4[0x5c] == 0) {
      *(undefined4 *)(DAT_83574a54 + 0x370) = 0;
      DAT_83574998 = 1;
      func_0x822cab28();
      func_0x822b9598(DAT_8335c890,0);
      piVar4[0x4f] = 0xe;
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 0xe:
    iVar6 = func_0x822b9758(DAT_8335c890);
    if (iVar6 != 0) {
      if (piVar4[0x5c] == 0) goto switchD_8222debc_caseD_18;
      *(undefined4 *)(DAT_8335c890 + 0x91c) = 0;
      func_0x822baef8(DAT_8335c890,0);
    }
    iVar6 = func_0x82233020(piVar4);
    if (iVar6 != 0) {
      DAT_83574990 = 0;
      func_0x822ca508();
      (**(code **)(*piVar4 + 0x4c))(piVar4);
      func_0x82746a80(DAT_833c80a8,0,0,0,0xff);
      func_0x82746ae0(DAT_833c80a8,0,0,0,0,0,0x34);
      DAT_83574998 = 0;
      piVar4[0x4f] = 0x2d;
    }
    goto switchD_8222debc_caseD_18;
  case 0xf:
    if (piVar4[0x5c] == 0) {
      func_0x82748dc8();
      func_0x82ee9f88(DAT_83574a00);
      if ((DAT_83574900 == 4) || (DAT_83574900 == 5)) {
        FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xfffffffff4277b9e,3);
      }
      piVar4[0x4f] = 0x10;
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 0x10:
    if (piVar4[0x5c] == 0) {
      iVar6 = (**(code **)(*piVar4 + 0xdc))(piVar4);
      if (iVar6 != 0) {
        (**(code **)(*piVar4 + 0xec))(piVar4);
        piVar4[0x4f] = 0x11;
      }
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 0x11:
    pcVar10 = *(code **)(*piVar4 + 0xb0);
    break;
  case 0x12:
    iVar6 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x65);
    if (iVar6 != 0) {
      (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0x65);
    }
    iVar6 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x16);
    if (iVar6 != 0) {
      (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0x16);
    }
    (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,8,1);
    if (piVar4[0x5c] == 0) {
      iVar6 = func_0x82eda3e8(0xffffffff83574900);
      if ((iVar6 == 0) &&
         (((DAT_83574902 != '\x01' && (DAT_83574902 != '\x02')) ||
          (cVar9 = func_0x82ee8980(DAT_83574a00), cVar9 != '\n')))) {
        func_0x82eea060(DAT_83574a00);
      }
      iVar6 = (**(code **)(*piVar4 + 0xb4))(piVar4);
      if (-1 < iVar6) {
        piVar4[0x4f] = iVar6;
        (**(code **)(*piVar4 + 0x88))(piVar4);
      }
      DAT_8326be58 = 0;
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 0x13:
    pcVar10 = *(code **)(*piVar4 + 0xa0);
    break;
  case 0x14:
    cVar9 = func_0x82ee8980(DAT_83574a00);
    if ((cVar9 != '\v') || ((int)DAT_83574944 < (int)(*(ushort *)(DAT_8335e8ac + 0xa4) >> 4 & 0xf)))
    {
      (**(code **)(*piVar4 + 0x8c))(piVar4);
    }
    cVar9 = func_0x82ee8980(DAT_83574a00);
    if ((cVar9 == '\n') && ((DAT_83574902 == '\x01' || (DAT_83574902 == '\x02')))) {
      piVar4[0x4f] = 0x36;
      if (DAT_8335c890 != 0) {
        func_0x822caa60();
        func_0x822282e0(DAT_83574a08);
        func_0x822b74f0(DAT_8335c890,7,0);
      }
    }
    else {
      piVar4[0x4f] = 0x15;
    }
    goto switchD_8222debc_caseD_18;
  case 0x15:
    dVar12 = 60.0;
    iVar6 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x26);
    if (iVar6 != 0) {
      dVar12 = 120.0;
    }
    fVar1 = DAT_833c80f0 * DAT_8333a044 + (float)piVar4[0x58];
    piVar4[0x58] = (int)fVar1;
    if (dVar12 < (double)fVar1) {
      (**(code **)(*piVar4 + 0xbc))(piVar4);
      (**(code **)*piVar4)(piVar4,1);
      iVar7 = func_0x82ed0808();
      if (iVar7 != 0) {
        func_0x82eeb418(3);
        return;
      }
      func_0x82eeb418(0);
      return;
    }
    goto switchD_8222debc_caseD_18;
  case 0x16:
    piVar4[0x4f] = -1;
    (**(code **)(*piVar4 + 0xa0))(piVar4);
    if (piVar4[0x4f] != -1) {
      piVar4[0x4f] = 0x17;
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
    break;
  case 0x17:
    pcVar10 = *(code **)(*piVar4 + 0x20);
    break;
  default:
    goto switchD_8222debc_caseD_18;
  case 0x19:
    piVar4[0x56] = 0;
    piVar4[0x4a] = piVar4[0x52];
    goto switchD_8222debc_caseD_18;
  case 0x1a:
    piVar4[0x56] = 1;
    piVar4[0x4d] = piVar4[0x53];
    goto switchD_8222debc_caseD_18;
  case 0x35:
    if (piVar4[0x5c] == 0) {
      iVar6 = func_0x82ed08e0();
      if (iVar6 != 0) {
        if (DAT_83574a00 != 0) {
          func_0x82eea060();
          bVar8 = func_0x82ee8980(DAT_83574a00);
          if (((5 < bVar8) && (bVar8 < 0xb)) || (DAT_83574940 != 0)) {
            func_0x82ee8998(DAT_83574a00);
          }
        }
        piVar4[0x4f] = 10;
        goto switchD_8222debc_caseD_18;
      }
      iVar6 = func_0x82ed9e68(0xffffffff83541fe0);
      if ((iVar6 != 0) && (func_0x82eea060(DAT_83574a00), DAT_83574a00 != 0)) {
        func_0x82ee8998();
        piVar4[0x4f] = 10;
        goto switchD_8222debc_caseD_18;
      }
LAB_8222e448:
      piVar4[0x4f] = 10;
      goto switchD_8222debc_caseD_18;
    }
    pcVar10 = *(code **)(*piVar4 + 0x10c);
  }
  (*pcVar10)(piVar4);
switchD_8222debc_caseD_18:
  func_0x8222ce88(piVar4,iVar7);
  if (piVar4[0x4f] != iVar7) {
    piVar4[0x50] = iVar7;
  }
  return;
}

