// rea decompile_all
// name: FUN_82233078
// address: 0x82233078
// body: available
// range: 0x82233078-0x822330d7 inclusive
// range: 0x8223314c-0x822341bf inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82233078(void)

{
  float fVar1;
  int *piVar4;
  undefined8 uVar2;
  char cVar7;
  int iVar5;
  undefined8 uVar3;
  int iVar6;
  longlong lVar8;
  undefined *local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  
  piVar4 = (int *)FUN_82efc8f4();
  if (piVar4[0x4f] < 0x1b) {
    FUN_8222de88();
    return;
  }
  uVar2 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  iVar5 = piVar4[0x4f];
  switch(iVar5) {
  case 0x1b:
    (**(code **)(*DAT_83574a10 + 0x50))(DAT_83574a10,0);
    (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,0x12,1);
    (**(code **)(*DAT_83574a10 + 0x34))(DAT_83574a10,0xffffffffffffffff);
    piVar4[0x4f] = 0x1c;
    break;
  case 0x1c:
    iVar6 = (**(code **)(*DAT_83574a10 + 0x38))();
    if (iVar6 != 0) {
      iVar6 = func_0x82ecea20(DAT_835748f4);
      if ((iVar6 != 0) || (iVar6 = func_0x82ecea78(DAT_835748f4), iVar6 != 0)) {
        iVar6 = 0x1d;
        goto LAB_82234190;
      }
      piVar4[0x4f] = 0x1d;
      iVar6 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x25);
      if (iVar6 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x25,0);
      }
      iVar6 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,100);
      if (iVar6 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,100,0);
      }
    }
    break;
  case 0x1d:
    if (((DAT_83574a00 == 0) || (cVar7 = func_0x82ee8980(), cVar7 != '\v')) || (DAT_83577410 != 0))
    {
      iVar6 = 0x1f;
      goto LAB_82234190;
    }
    uVar3 = func_0x8279c6c8();
    func_0x8279d358(6);
    func_0x82232348();
    piVar4[0x4f] = 0x1e;
    func_0x8279d358(uVar3);
    break;
  case 0x1e:
    uVar3 = func_0x8279c6c8();
    func_0x8279d358(6);
    iVar6 = func_0x82eeb858(DAT_83577410);
    if (iVar6 == 0) {
      piVar4[0x4f] = 0x1f;
    }
    func_0x8279d358(uVar3);
    break;
  case 0x1f:
    if (DAT_83574a00 != 0) {
      cVar7 = func_0x82ee8980();
      if ((cVar7 == '\n') &&
         (((*(int *)(*(int *)(DAT_8335d4a0 + 0x4c) + 4) != 0 ||
           (iVar6 = func_0x82ecea20(DAT_835748f4), iVar6 != 0)) ||
          (iVar6 = func_0x82ecea78(DAT_835748f4), iVar6 != 0)))) {
        *(undefined4 *)(DAT_83574a54 + 0x370) = 0;
        piVar4[0x4f] = 0x37;
        break;
      }
      cVar7 = func_0x82ee8980(DAT_83574a00);
      if ((cVar7 == '\v') || (cVar7 = func_0x82ee8980(DAT_83574a00), cVar7 == '\n')) {
        func_0x82eea060(DAT_83574a00);
        func_0x82ee8998(DAT_83574a00);
        if ((piVar4[0x81] == 0) && ((piVar4[0x5c] == 0 && (piVar4[0x76] == 0)))) {
          func_0x82748d38();
          func_0x82228758(piVar4);
        }
      }
    }
    iVar6 = 0x20;
    goto LAB_82234190;
  case 0x20:
    func_0x82748dc8();
    func_0x82bde078(DAT_8344add0);
    func_0x82bddf88(DAT_8344add0,800,2,1);
    if (((piVar4[0x81] == 0) && (piVar4[0x5c] == 0)) && ((piVar4[0x76] == 0 && (piVar4[0x49] == 0)))
       ) {
      func_0x82ee9f88(DAT_83574a00);
      func_0x82232fc8(piVar4);
      FUN_827d26f8(DAT_833dfa84,0xffffffff97b55a9c,3);
      func_0x82b33760();
      func_0x82b3b030();
      iVar6 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x25);
      if (iVar6 != 0) {
        local_5c = 0;
        local_58 = 0xffffffff;
        local_60 = &DAT_82001298;
        local_54 = 0xbf800000;
        iVar6 = func_0x82ecea20(DAT_835748f4);
        if ((iVar6 == 0) && (iVar6 = func_0x82ecea78(DAT_835748f4), iVar6 == 0)) {
          (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x25,&local_60);
        }
        local_60 = &DAT_82001168;
        piVar4[0x58] = 0;
      }
      *(undefined4 *)(DAT_83574a54 + 0x364) = 0;
      piVar4[0x4f] = 0x21;
    }
    else {
      piVar4[0x81] = 1;
      piVar4[0x43] = 0;
      piVar4[0x49] = 0;
      piVar4[0x4f] = 0x2b;
    }
    break;
  case 0x21:
    piVar4[0x58] = (int)(DAT_833c80f0 * DAT_8333a044 + (float)piVar4[0x58]);
    func_0x822b74f0(DAT_8335c890,7,0);
    iVar6 = func_0x822b7650(DAT_8335c890,0);
    if (iVar6 != 0) {
      func_0x82eea060(DAT_83574a00);
      piVar4[0x4f] = 0x22;
    }
    break;
  case 0x22:
    fVar1 = DAT_833c80f0 * DAT_8333a044 + (float)piVar4[0x58];
    piVar4[0x58] = (int)fVar1;
    if (180.0 < fVar1) {
      iVar6 = 0x23;
      goto LAB_82234190;
    }
    break;
  case 0x23:
    if (((piVar4[0x81] == 0) && (piVar4[0x5c] == 0)) && (piVar4[0x76] == 0)) {
      (**(code **)(*DAT_83574a10 + 0x50))(DAT_83574a10,0);
      (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,9,1);
      (**(code **)(*DAT_83574a10 + 0x34))(DAT_83574a10,0xffffffffffffffff);
      piVar4[0x4f] = 0x24;
    }
    else {
      piVar4[0x43] = 0;
      piVar4[0x49] = 0;
      piVar4[0x4f] = 0x2b;
      func_0x822ba848(DAT_8335c890);
    }
    break;
  case 0x24:
    iVar6 = (**(code **)(*DAT_83574a10 + 0x38))();
    if (iVar6 != 0) {
      iVar6 = 0x25;
      goto LAB_82234190;
    }
    break;
  case 0x25:
    if (((piVar4[0x81] == 0) && (piVar4[0x5c] == 0)) && (piVar4[0x76] == 0)) {
      if (DAT_83574a14 != (int *)0x0) {
        iVar6 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x10);
        if (iVar6 == 0) {
          (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x10,1);
        }
        (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x10,0);
      }
      iVar6 = 0x26;
      goto LAB_82234190;
    }
    (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,9,1);
    piVar4[0x43] = 0;
    piVar4[0x49] = 0;
    piVar4[0x4f] = 0x2b;
    break;
  case 0x26:
    if ((DAT_83574a14 == (int *)0x0) ||
       (iVar6 = (**(code **)(*DAT_83574a14 + 0x9c))(DAT_83574a14,0x10), iVar6 != 0)) {
      *(undefined4 *)(DAT_83574a54 + 0x370) = 0;
      piVar4[0x4f] = 0x27;
    }
    break;
  case 0x27:
    if (((piVar4[0x81] == 0) && (piVar4[0x5c] == 0)) && (piVar4[0x76] == 0)) {
      func_0x822b9598(DAT_8335c890,0);
      piVar4[0x4f] = 0x28;
    }
    else {
      piVar4[0x4f] = 0x2b;
      func_0x822ba848(DAT_8335c890);
    }
    break;
  case 0x28:
    iVar6 = func_0x822b9758(DAT_8335c890);
    if (iVar6 != 0) {
      if (piVar4[0x5c] == 0) break;
      *(undefined4 *)(DAT_8335c890 + 0x91c) = 0;
      func_0x822baef8(DAT_8335c890,0);
    }
    iVar6 = func_0x82233020(piVar4);
    if (iVar6 != 0) {
      if ((*(int *)(DAT_8335c890 + 0x950) == 2) || (*(int *)(DAT_8335c890 + 0x950) == 3)) {
        piVar4[0x81] = 1;
      }
      DAT_83574990 = 0;
      func_0x82be0148(0xffffffff83575ea0);
      func_0x82746a80(DAT_833c80a8,0,0,0,0xff);
      func_0x82746ae0(DAT_833c80a8,0,0,0,0,0,0x34);
      piVar4[0x4f] = 0x29;
      (**(code **)(*piVar4 + 0x4c))(piVar4);
      if (DAT_833dfa84 != 0) {
        FUN_827d28b8();
      }
    }
    break;
  case 0x29:
    if (((piVar4[0x81] == 0) && (piVar4[0x5c] == 0)) && (piVar4[0x76] == 0)) {
      if (DAT_83574a14 != (int *)0x0) {
        func_0x82748d38();
        (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x10,0);
        (**(code **)(*DAT_83574a14 + 0xa0))(DAT_83574a14,0x10);
      }
      piVar4[0x4f] = 0x2a;
      FUN_827d26f8(DAT_833dfa84,0xffffffff879d1ae1,3);
      func_0x82b33760();
      func_0x82b3b070();
    }
    else {
      iVar6 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x10);
      if (iVar6 != 0) {
        (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0x10);
      }
      (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,9,1);
      piVar4[0x43] = 0;
      piVar4[0x49] = 0;
      piVar4[0x4f] = 0x2b;
    }
    break;
  case 0x2a:
    if (DAT_83574a14 == (int *)0x0) {
      piVar4[0x4f] = 0x2b;
    }
    else {
      iVar6 = (**(code **)(*DAT_83574a14 + 0x90))(DAT_83574a14,0x10);
      if (iVar6 != 0) {
        iVar6 = (**(code **)(*DAT_83574a14 + 0xb8))(DAT_83574a14,0x10);
        if (iVar6 != 0) {
          piVar4[0x81] = 1;
        }
        func_0x82748dc8();
        piVar4[0x4f] = 0x2b;
        (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0x10);
        (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,9,1);
      }
    }
    if (piVar4[0x4f] == 0x2b) {
      func_0x82b33760();
      func_0x82b33c68();
    }
    break;
  case 0x2b:
    func_0x82ee9f88(DAT_83574a00);
    iVar6 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x25);
    if (iVar6 != 0) {
      iVar6 = (**(code **)(*DAT_83574a14 + 0x6c))(DAT_83574a14,0x25);
      if ((((iVar6 != 0) &&
           (iVar6 = (**(code **)(*DAT_83574a14 + 0x90))(DAT_83574a14,0x25), iVar6 == 0)) &&
          (piVar4[0x81] == 0)) && ((piVar4[0x5c] == 0 && (piVar4[0x76] == 0)))) goto LAB_822341b0;
      (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0x25);
      (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,100);
      (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,0x12,1);
    }
    iVar6 = func_0x82233020(piVar4);
    if (iVar6 == 0) goto LAB_822341b0;
    iVar6 = FUN_827d2ac0(DAT_833dfa84,0x76efd16a);
    if (iVar6 == 0) {
      FUN_827d26f8(DAT_833dfa84,0x76efd16a,3);
    }
    lVar8 = 0;
    piVar4[0x49] = 0;
    piVar4[0x43] = 0;
    if ((DAT_83574a00 != 0) && (cVar7 = func_0x82ee8980(), cVar7 == '\v')) {
      do {
        func_0x82bcd468(DAT_83574a0c,lVar8);
        lVar8 = lVar8 + 1;
      } while ((int)lVar8 < 10);
    }
    iVar6 = 0x37;
LAB_82234190:
    piVar4[0x4f] = iVar6;
    break;
  case 0x2c:
    fVar1 = DAT_833c80f0 * DAT_8333a044 + (float)piVar4[0x58];
    piVar4[0x58] = (int)fVar1;
    if (60.0 < fVar1) {
      (**(code **)(*piVar4 + 0xbc))(piVar4);
      (**(code **)*piVar4)(piVar4,1);
      func_0x82eeb418(0);
      func_0x8279d358(uVar2);
      return;
    }
    break;
  case 0x2d:
    func_0x82748d38();
    func_0x8222b020(piVar4);
    piVar4[0x4f] = 0xf;
    if ((DAT_83574940 != 3) || ((DAT_8357490c & 0x400) != 0)) {
      iVar6 = func_0x82ed0c00();
      if (iVar6 == 0) {
        *(undefined4 *)(DAT_83574a54 + 0x370) = 1;
        *(undefined4 *)(DAT_83574a54 + 0x364) = 0;
      }
      else {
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
        DAT_83574998 = 1;
        *(undefined4 *)(DAT_83574a54 + 0x370) = 1;
        *(undefined4 *)(DAT_83574a54 + 0x364) = 0;
        func_0x82ee9bb0(DAT_83574a00,0xffffffffffffffff,0,0x1b,0);
        piVar4[0x4f] = 5;
        (**(code **)(*DAT_83574a10 + 0x50))(DAT_83574a10,0);
        (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,8,1);
        (**(code **)(*DAT_83574a10 + 0x34))(DAT_83574a10,0xffffffffffffffff);
      }
    }
    break;
  case 0x2e:
    fVar1 = DAT_833c80f0 * DAT_8333a044 + (float)piVar4[0x58];
    piVar4[0x58] = (int)fVar1;
    if (60.0 < fVar1) {
      DAT_83574998 = 1;
      func_0x8225d470();
      iVar6 = func_0x8225e0b8();
      if (iVar6 != 0) goto LAB_822341b0;
      func_0x8222f898();
      func_0x82227738();
      iVar6 = 0x2f;
      goto LAB_82234190;
    }
    break;
  case 0x33:
    (**(code **)(*DAT_83574a10 + 0x50))(DAT_83574a10,0);
    (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,0x11,1);
    (**(code **)(*DAT_83574a10 + 0x34))(DAT_83574a10,0xffffffffffffffff);
    piVar4[0x4f] = 0x34;
    break;
  case 0x34:
    iVar6 = (**(code **)(*DAT_83574a10 + 0x38))();
    if (iVar6 != 0) {
      if (DAT_83574a00 != 0) {
        func_0x82eea060();
        func_0x82ee8998(DAT_83574a00);
      }
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x26,0);
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x26,0);
      piVar4[0x4f] = 0x13;
      piVar4[0x58] = 0;
      uVar3 = func_0x82b31bd8();
      FUN_82b31be8(uVar3,0x14);
      func_0x82b33760();
      func_0x82b3b180();
      if (DAT_83574900 == 0x16) {
        FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff93cc9587,3);
      }
    }
    break;
  case 0x36:
    iVar6 = func_0x822b7650(DAT_8335c890,0);
    if (iVar6 != 0) {
      func_0x82eea060(DAT_83574a00);
      func_0x82ee8998(DAT_83574a00);
      iVar6 = 9;
      goto LAB_82234190;
    }
    break;
  case 0x37:
    if (piVar4[0x5c] != 0) {
      if ((DAT_83574a00 != 0) && (iVar5 = func_0x82ee89e8(), iVar5 == 0)) {
        func_0x82ee9bb0(DAT_83574a00,0xffffffffffffffff,0,0x1b,0);
      }
      piVar4[0x56] = 3;
      piVar4[0x54] = 0;
      func_0x8279d358(uVar2);
      return;
    }
    piVar4[100] = 1;
    func_0x82746a80(DAT_833c80a8,0,0,0,0xff);
    func_0x82746ae0(DAT_833c80a8,0,0,0,0,0,0x34);
    DAT_83574998 = 0;
    func_0x82b48500(2);
    *(undefined4 *)(DAT_83574a54 + 0x370) = 1;
    *(undefined4 *)(DAT_83574a54 + 0x364) = 0;
    DAT_83574944 = DAT_83574944 + '\x01';
    piVar4[0x56] = 1;
    piVar4[0x4d] = 2;
    func_0x82746ae0(DAT_833c80a8,0,0,0,0,0,0x34);
    func_0x8222b560(piVar4);
    func_0x82b48708(1);
  }
  func_0x8222ce88(piVar4,iVar5);
  if (piVar4[0x4f] != iVar5) {
    piVar4[0x50] = iVar5;
  }
LAB_822341b0:
  func_0x8279d358(uVar2);
  return;
}

