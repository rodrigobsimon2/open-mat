// rea decompile_all
// name: FUN_82b7e758
// address: 0x82b7e758
// body: available
// range: 0x82b7e758-0x82b7e7f7 inclusive
// range: 0x82b7ed4c-0x82b7ed5f inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b7e758(void)

{
  float fVar1;
  int iVar3;
  longlong lVar2;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint *puVar7;
  undefined8 uVar8;
  double dVar9;
  uint auStack_50 [20];
  
  iVar3 = FUN_82efc900();
  iVar5 = iRam8335d5b0;
  uVar8 = 0;
  if (iRam8335d5b0 == 0) {
    return 1;
  }
  lVar2 = func_0x8279f748(DAT_8333a048);
  iVar4 = func_0x8279f778(-(uint)(lVar2 != 0) & DAT_8333a048);
  uVar6 = *(uint *)(iVar4 + 0xc) & uRam83322404;
  switch(*(undefined4 *)(iVar3 + 0x338)) {
  case 0:
    iVar4 = func_0x82319c18(iRam8335d5b0);
    if (iVar4 == 0) {
      *(undefined4 *)(iVar3 + 0x338) = 9;
      return 0;
    }
    *(undefined4 *)(iVar3 + 0x338) = 1;
  case 1:
    iVar4 = func_0x82b4d818(piRam83574a14,0x52);
    if (iVar4 == 0) {
      func_0x82b4d460(piRam83574a14);
      func_0x82b4c5c0(piRam83574a10);
      cRam83574945 = (char)*(undefined4 *)(iVar5 + 0x27f8) + '\x1f';
      *(undefined4 *)(iVar3 + 0x338) = 2;
      uVar8 = 0;
      *(undefined4 *)(iVar3 + 0x330) = 0x26;
      *(undefined4 *)(iVar5 + 0x28b0) = 0xffffffff;
    }
    break;
  case 2:
    func_0x82b29f28(uRam8344a8ac,0xf,0x1b);
    uVar8 = 0;
    *(undefined4 *)(iVar3 + 0x338) = 3;
    break;
  case 3:
    iVar5 = func_0x82b29b00(uRam8344a8ac,0xf);
    if (iVar5 == 0) {
      return 0;
    }
    goto LAB_82b7e918;
  case 4:
    uVar6 = 0x11;
    if (*(int *)(iVar5 + 0x27f8) == 3) {
      iVar5 = func_0x82319d38(iVar5,3);
      if (iVar5 < 0) {
        *(undefined4 *)(iVar3 + 0x338) = 8;
        return 0;
      }
      uVar6 = 0x16;
      *(undefined4 *)(iVar3 + 0x330) = 0x57;
    }
    else {
      auStack_50[1] = 0x11;
      auStack_50[0] = 0x26;
      auStack_50[2] = 0x56;
      iVar4 = 0;
      auStack_50[3] = 0x16;
      puVar7 = auStack_50;
      do {
        if (*puVar7 == *(uint *)(iVar3 + 0x330)) {
          uVar6 = auStack_50[iVar4 * 2 + 1];
          if (iVar4 == 0) {
            cRam83574945 = (char)*(undefined4 *)(iVar5 + 0x27f8) + '\x1f';
          }
          break;
        }
        iVar4 = iVar4 + 1;
        puVar7 = puVar7 + 2;
      } while (iVar4 < 2);
    }
    (**(code **)(*piRam83574a10 + 0x10))(piRam83574a10,uVar6 & 0xffff,1);
    (**(code **)(*piRam83574a10 + 0x34))(piRam83574a10,0xffffffffffffffff);
    uVar8 = 0;
    *(undefined4 *)(iVar3 + 0x338) = 5;
    break;
  case 5:
    iVar5 = (**(code **)(*piRam83574a10 + 0x38))();
    if (iVar5 != 0) {
      iVar5 = (**(code **)(*piRam83574a14 + 0x80))(piRam83574a14,*(undefined4 *)(iVar3 + 0x330));
      if (iVar5 == 0) {
        (**(code **)(*piRam83574a14 + 0x7c))(piRam83574a14,*(undefined4 *)(iVar3 + 0x330),0);
      }
      (**(code **)(*piRam83574a14 + 0x88))(piRam83574a14,*(undefined4 *)(iVar3 + 0x330),0);
      uVar8 = 0;
      *(undefined4 *)(iVar3 + 0x338) = 6;
    }
    break;
  case 6:
    iVar5 = *(int *)(iVar3 + 0x330);
    fVar1 = DAT_833c80f0 + *(float *)(iVar3 + 0x33c);
    *(float *)(iVar3 + 0x33c) = fVar1;
    if (iVar5 == 0x57) {
      if (fVar1 < 120.0) {
        return 0;
      }
    }
    else if (fVar1 < 60.0) {
      return 0;
    }
    dVar9 = 0.0;
    if ((iVar5 != 0x26) || (fVar1 <= 180.0)) {
      if (uVar6 == 0) {
        return 0;
      }
    }
    else {
      *(undefined4 *)(iVar3 + 0x33c) = 0;
    }
    (**(code **)(*piRam83574a14 + 0x8c))(piRam83574a14,iVar5,0);
    *(float *)(iVar3 + 0x33c) = (float)dVar9;
    *(undefined4 *)(iVar3 + 0x338) = 7;
    func_0x82c6e7b8(0x1b);
    uVar8 = 0;
    break;
  case 7:
    iVar4 = (**(code **)(*piRam83574a14 + 0x90))(piRam83574a14,*(undefined4 *)(iVar3 + 0x330));
    if (iVar4 == 0) {
      return 0;
    }
    (**(code **)(*piRam83574a14 + 0x84))(piRam83574a14,*(undefined4 *)(iVar3 + 0x330));
    *(undefined4 *)(iVar3 + 0x338) = 8;
    if (*(int *)(iVar3 + 0x330) == 0x26) {
      *(undefined4 *)(iVar3 + 0x330) = 0x56;
      *(undefined4 *)(iVar3 + 0x338) = 4;
      return 0;
    }
    if (*(int *)(iVar5 + 0x27f8) != 3) {
      iVar5 = func_0x82319ad8(iVar5);
      if (iVar5 == 0) {
        return 0;
      }
      *(undefined4 *)(iVar3 + 0x330) = 0x26;
      *(undefined4 *)(iVar3 + 0x338) = 4;
      return 0;
    }
LAB_82b7e918:
    uVar8 = 0;
    *(undefined4 *)(iVar3 + 0x338) = 4;
    break;
  case 8:
    func_0x82b29aa8(uRam8344a8ac,0xf);
    uVar8 = 0;
    *(undefined4 *)(iVar3 + 0x338) = 9;
    break;
  case 9:
    func_0x82c547c8(uRam834501cc);
    iVar5 = func_0x82c576a8(uRam834501cc);
    if (iVar5 != 0) {
      uVar8 = 1;
    }
    break;
  case 10:
    iVar5 = func_0x82b29b20(uRam8344a8ac);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = (**(code **)(*piRam83574a10 + 0x38))();
    if (iVar5 == 0) {
      return 0;
    }
    (**(code **)(*piRam83574a14 + 0x84))(piRam83574a14,*(undefined4 *)(iVar3 + 0x330));
    func_0x82b4d460(piRam83574a14);
    func_0x82b4c5c0(piRam83574a10);
    func_0x82b29aa8(uRam8344a8ac,0xf);
    func_0x82b29aa8(uRam8344a8ac,6);
    *(undefined4 *)(iVar3 + 0x338) = 0xb;
    *(undefined4 *)(iVar3 + 0x33c) = 0;
  default:
    uVar8 = 1;
  }
  return uVar8;
}

