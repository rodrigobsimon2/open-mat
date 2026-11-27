// rea decompile_all
// name: FUN_82224ff8
// address: 0x82224ff8
// body: available
// range: 0x82224ff8-0x8222502b inclusive
// range: 0x82225084-0x82225c67 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_82224ff8(void)

{
  bool bVar1;
  int *piVar4;
  undefined8 uVar2;
  undefined8 uVar3;
  int iVar5;
  char cVar7;
  int iVar6;
  longlong lVar8;
  
  piVar4 = (int *)FUN_82efc8fc();
  iVar6 = DAT_83577418;
  switch(piVar4[0xf]) {
  case 0:
    if (DAT_83574a08 != (int *)0x0) {
      iVar6 = func_0x82b48a48(DAT_83574a08,0);
      if (iVar6 != 0) {
        piVar4[0xf] = 2;
        piVar4[0xf] = 1;
        return;
      }
      (**(code **)(*DAT_83574a08 + 0x2c))(DAT_83574a08,0);
      func_0x82369628(DAT_8335eec4,0xffffffff82b43f10,DAT_83574a08);
    }
    piVar4[0xf] = 1;
    return;
  case 1:
    if ((DAT_83574a08 != (int *)0x0) && (iVar6 = func_0x82b48a48(DAT_83574a08,1), iVar6 != 0)) {
      piVar4[0xf] = 2;
      return;
    }
    break;
  case 2:
    lVar8 = 0;
    do {
      func_0x82b44aa0(DAT_83574a08,lVar8,1);
      lVar8 = lVar8 + 1;
    } while ((int)lVar8 < 3);
    func_0x82b482b0(DAT_83574a08,0xffffffffffffffff);
    piVar4[0xf] = 3;
    return;
  case 3:
    iVar6 = func_0x82b49618(DAT_83574a08);
    if (iVar6 != 0) {
      func_0x82baace0(DAT_83574a08);
      piVar4[0xf] = 4;
      return;
    }
    break;
  case 4:
    if ((DAT_83574a08 != (int *)0x0) && (iVar6 = func_0x82b48b78(DAT_83574a08,1), iVar6 != 0)) {
      piVar4[0xf] = 5;
      return;
    }
    break;
  case 5:
    bVar1 = true;
    if ((DAT_83574928 - 7U < 9) &&
       ((((DAT_83574928 == 8 || (DAT_83574928 == 9)) || (DAT_83574928 == 10)) ||
        ((DAT_83574928 != 0xb &&
         (((DAT_83574928 == 0xc || (DAT_83574928 == 0xd)) || (DAT_83574928 != 0xe)))))))) {
      bVar1 = false;
    }
    if (DAT_83574a08 != (int *)0x0) {
      if (DAT_83574a08[0x5f] != 0) {
        func_0x82b622f8(DAT_83574a08[0x5f],5,0,1);
      }
      if (DAT_83574a08[0x60] != 0) {
        func_0x82b622f8(DAT_83574a08[0x60],5,0,1);
      }
    }
    if (!bVar1) {
      if ((DAT_83574900 == 0xe) || (DAT_83574900 == 0xf)) {
        func_0x82b33760();
        func_0x82b33f30();
      }
      iVar6 = func_0x82ecf7c0();
      if (iVar6 == 0) {
        func_0x82eee248(1);
        func_0x82eee258(0);
        func_0x82eee2f8(0);
        func_0x82eee318(0);
      }
      piVar4[0xf] = 0xe;
      return;
    }
    piVar4[0xf] = 6;
    return;
  case 6:
    if ((DAT_83574928 == 3) && (DAT_83577418 != 0)) {
      *(undefined4 *)(DAT_83577418 + 0x28) = 1;
      *(undefined4 *)(iVar6 + 0x30) = 0;
      func_0x82eed580(iVar6,0);
    }
    piVar4[0xf] = 7;
    return;
  case 7:
    if (DAT_8333a370 == 0) {
      func_0x822caa60();
      (**(code **)(*piVar4 + 0x78))(piVar4,7,0);
      piVar4[0xf] = 8;
      return;
    }
    goto LAB_822255e8;
  case 8:
    if ((DAT_8333a370 == 0) && (DAT_8335c890 != 0)) {
      iVar6 = func_0x822b75a0(DAT_8335c890,0);
      if (iVar6 == 0) {
        return;
      }
      _DAT_83574960 = _DAT_83574960 | 0x400000;
    }
    piVar4[0xf] = 9;
    return;
  case 9:
    piVar4[0x14] = -1;
    iVar6 = func_0x82ecf7c0();
    if ((iVar6 != 0) && ((DAT_83574902 == '\x01' || (DAT_83574902 == '\x02')))) {
      if ((DAT_83541fe0 / 100 < 0x56e) || (0x56f < DAT_83541fe0 / 100)) {
        if ((0x56d < DAT_835470c8 / 100) && (DAT_835470c8 / 100 < 0x570)) {
          piVar4[0x14] = 1;
        }
      }
      else {
        piVar4[0x14] = 0;
      }
    }
    if (piVar4[0x14] != -1) {
      iVar6 = piVar4[0x13];
      if (iVar6 != 0) {
        func_0x823688b0(iVar6);
        func_0x8279dfd0(iVar6,1);
      }
      piVar4[0x13] = 0;
      uVar3 = func_0x8279c6c8();
      func_0x8279d358(0x1b);
      iVar6 = func_0x82220188(0x470);
      if (iVar6 == 0) {
        uVar2 = 0;
      }
      else {
        uVar2 = func_0x82368090();
      }
      piVar4[0x13] = (int)uVar2;
      func_0x82366880(uVar2,0,0);
      if ((((DAT_83574a08 != (int *)0x0) && (iVar6 = piVar4[0x14], -1 < iVar6)) && (iVar6 < 10)) &&
         (DAT_83574a08[iVar6 + 0x5f] != 0)) {
        func_0x82366890(piVar4[0x13]);
        piVar4[0xf] = 10;
        func_0x8279d358(uVar3);
        return;
      }
      iVar6 = piVar4[0x13];
      if (iVar6 != 0) {
        func_0x823688b0(iVar6);
        func_0x8279dfd0(iVar6,1);
      }
      piVar4[0x13] = 0;
      piVar4[0xf] = 0xb;
      func_0x8279d358(uVar3);
      return;
    }
    goto LAB_822255e8;
  case 10:
    if (piVar4[0x13] != 0) {
      iVar6 = func_0x823668b0();
      if (iVar6 == 0) {
        return;
      }
      if (DAT_83574a10 != (int *)0x0) {
        iVar6 = piVar4[0x14];
        uVar3 = func_0x823668a0(piVar4[0x13],0);
        func_0x82b53410(DAT_83574a10,iVar6 + 0x34U & 0xffff,uVar3);
      }
      iVar6 = piVar4[0x13];
      if (iVar6 != 0) {
        func_0x823688b0(iVar6);
        func_0x8279dfd0(iVar6,1);
      }
      piVar4[0x13] = 0;
      piVar4[0x14] = -1;
    }
LAB_822255e8:
    piVar4[0xf] = 0xb;
    return;
  case 0xb:
    if (DAT_83574a08 != (int *)0x0) {
      func_0x82b46cc0(DAT_83574a08,0);
    }
    iVar6 = func_0x82ed08e0();
    if (((iVar6 != 0) && (cVar7 = func_0x82ee8980(DAT_83574a00), cVar7 != '\n')) &&
       ((DAT_83574902 == '\x01' || (DAT_83574902 == '\x02')))) {
      if (DAT_83574a08[0x5f] != 0) {
        func_0x82b622f8(DAT_83574a08[0x5f],5,0,1);
      }
      if (DAT_83574a08[0x60] != 0) {
        func_0x82b622f8(DAT_83574a08[0x60],5,0,1);
      }
      (**(code **)(*DAT_83574a08 + 0x60))(DAT_83574a08,1,0xffffffffffffffff,0xffffffffffffffff,0);
      DAT_83574a08[0xead] = DAT_83574a08[0xead] | 8;
      func_0x82ee8998(DAT_83574a00);
      DAT_8333a38c = 0;
    }
    piVar4[0xf] = 0xc;
    return;
  case 0xc:
    if (((DAT_83574a14 == (int *)0x0) || (iVar6 = func_0x82ed0808(), iVar6 == 0)) ||
       ((iVar6 = (**(code **)(*DAT_83574a14 + 0x98))(DAT_83574a14,6), iVar6 != 0 &&
        (iVar6 = (**(code **)(*DAT_83574a14 + 0x98))(DAT_83574a14,0xb), iVar6 != 0)))) {
      iVar6 = 1;
    }
    else {
      iVar6 = 0;
    }
    iVar5 = func_0x82ed08e0();
    if (((iVar5 != 0) && (cVar7 = func_0x82ee8980(DAT_83574a00), cVar7 != '\n')) &&
       (((DAT_83574902 == '\x01' || (DAT_83574902 == '\x02')) &&
        (iVar6 = func_0x82b6a328(DAT_83574a08,0xd), iVar6 != 0)))) {
      func_0x82b48500(0);
      iVar5 = DAT_833c80a8;
      if (DAT_833c80a8 != 0) {
        *(undefined4 *)(DAT_833c80a8 + 0x38) = 1;
        func_0x82746ae0(iVar5,0,0,0,0xff,0,0x34);
        func_0x82746c98(0x3ff0000000000000,iVar5);
      }
      DAT_8333a38c = 1;
      if (DAT_83574a08[0x5f] != 0) {
        func_0x82b9ba08();
        (**(code **)(**(int **)(DAT_83574a08[0x5f] + 0xec8) + 0x20))();
      }
      if (DAT_83574a08[0x60] != 0) {
        func_0x82b9ba08();
        (**(code **)(**(int **)(DAT_83574a08[0x60] + 0xec8) + 0x20))();
      }
    }
    bVar1 = true;
    func_0x82b33760();
    iVar5 = func_0x82b33c50();
    if ((iVar5 == 0x617a866f) || (iVar5 == -0x137102ff)) {
      bVar1 = false;
    }
    if (iVar6 != 0) {
      DAT_8326be58 = DAT_833c80f0 * DAT_8333a044 + DAT_8326be58;
      if (4.2949673e+09 < DAT_8326be58) {
        DAT_8326be58 = 4.2949673e+09;
      }
      if (bVar1) {
        FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x2e62d3b4,3);
        DAT_83574a08[0xeac] = DAT_83574a08[0xeac] & 0xfffffff7;
        func_0x82b6a658(DAT_83574a08,0,0,0);
        piVar4[0xf] = 0xd;
        return;
      }
    }
    break;
  case 0xd:
    bVar1 = false;
    iVar6 = func_0x82ed0808();
    if (iVar6 == 0) {
LAB_82225a2c:
      bVar1 = true;
    }
    else {
      iVar6 = func_0x82b6a328(DAT_83574a08,6);
      if ((iVar6 != 0) && (iVar6 = func_0x82b6a328(DAT_83574a08,0xb), iVar6 != 0)) {
        (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,6);
        (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0xb);
        (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,4,1);
        (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,0x2e,1);
        (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,0x33,1);
        func_0x82748dc8();
        goto LAB_82225a2c;
      }
    }
    iVar6 = func_0x82ed08e0();
    if (((iVar6 == 0) || (cVar7 = func_0x82ee8980(DAT_83574a00), cVar7 == '\n')) ||
       ((DAT_83574902 != '\x01' && (DAT_83574902 != '\x02')))) {
      if (!bVar1) {
        return;
      }
    }
    else {
      iVar6 = func_0x82b6a328(DAT_83574a08,0xc);
      if (iVar6 == 0) {
        return;
      }
      iVar6 = func_0x82b6a328(DAT_83574a08,0xd);
      if (iVar6 == 0) {
        return;
      }
      (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0xc);
      (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0xd);
      (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,3,1);
    }
    piVar4[0xf] = 0xe;
    iVar6 = func_0x82ed9e68(0xffffffff83541fe0);
    if ((iVar6 == 0) && (func_0x82eea060(DAT_83574a00), DAT_83574a00 != 0)) {
      func_0x82ee8998();
      return;
    }
    break;
  case 0xf:
  case 0x15:
    if (piVar4[8] == 0) {
      if ((_DAT_83574960 & 0x800000) != 0) {
        if (DAT_83574a08 != (int *)0x0) {
          DAT_83574a08[0xf80] = 1;
        }
        _DAT_83574960 = _DAT_83574960 & 0xff7fffff;
        piVar4[0xf] = 0x10;
      }
      if ((_DAT_83574960 & 0x400000) != 0) {
        if (DAT_83574a08 != (int *)0x0) {
          DAT_83574a08[0xf80] = 1;
        }
        _DAT_83574960 = _DAT_83574960 & 0xffbfffff;
        piVar4[0xf] = 0x11;
        return;
      }
    }
    break;
  case 0x13:
    if (((DAT_8335c890 != 0) && (iVar6 = func_0x822b7650(DAT_8335c890,0), iVar6 != 0)) &&
       (piVar4[0xf] = 0x10, DAT_83574a08 != (int *)0x0)) {
      DAT_83574a08[0xf80] = 1;
    }
    if (DAT_833c80a8 != 0) {
      *(undefined4 *)(DAT_833c80a8 + 0x38) = 1;
      func_0x82746ae0(DAT_833c80a8,0,0,0,0xff,0,0x34);
    }
  }
  return;
}

