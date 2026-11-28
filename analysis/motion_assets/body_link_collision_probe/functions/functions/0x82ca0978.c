// rea decompile_all
// name: FUN_82ca0978
// address: 0x82ca0978
// body: available
// range: 0x82ca0978-0x82ca0d43 inclusive
// range: 0x82ca0d6c-0x82ca0e73 inclusive
// range: 0x82ca0e9c-0x82ca1067 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ca0978(void)

{
  int iVar1;
  undefined4 uVar2;
  bool bVar3;
  float fVar4;
  undefined4 uVar5;
  int *piVar7;
  int iVar8;
  char cVar10;
  int iVar9;
  ulonglong uVar6;
  undefined1 *puVar11;
  int iVar12;
  ulonglong *puVar13;
  int *piVar14;
  longlong lVar15;
  int *piVar16;
  undefined8 uVar17;
  double dVar18;
  undefined1 auStack_128 [24];
  ulonglong local_110;
  int local_108 [2];
  undefined1 auStack_100 [80];
  undefined1 auStack_b0 [176];
  
  piVar7 = (int *)FUN_82efc8f0();
  if (piVar7[0xb74] == 0) {
    return;
  }
  if (piVar7[0x154c] != 0) {
    return;
  }
  piVar7[0x313] = 0;
  if ((piVar7[0x1b68] == -1) || (piVar7[0x19c] == -1)) {
    func_0x828d5820(DAT_83574a08,piVar7[0x199]);
  }
  else {
    func_0x828d5820(DAT_83574a08,piVar7[0x199]);
  }
  iVar8 = func_0x82b3fa48(piVar7[0x199]);
  if (iVar8 != 0) {
    func_0x82b3f2f8(DAT_8344ac48,piVar7);
  }
  uVar17 = func_0x82b989e0(piVar7,1);
  func_0x82b5eef8(piVar7[0x1e3]);
  func_0x82b57168(uVar17,piVar7);
  iVar8 = func_0x82b3fa48(piVar7[0x199]);
  if (iVar8 != 0) {
    lVar15 = 0;
    iVar9 = 0;
    iVar12 = 0x98;
    iVar8 = 0xac;
    do {
      uVar5 = DAT_8344ac48;
      iVar1 = piVar7[0x1e3];
      if (*(int *)(iVar1 + iVar8) != 0) {
        dVar18 = (double)*(float *)(iVar1 + iVar12);
        uVar2 = *(undefined4 *)(iVar1 + iVar9 + 0x3c);
        func_0x82b55c60(iVar1,lVar15);
        func_0x82b3f1b8(dVar18,uVar5,piVar7,lVar15,uVar2);
      }
      iVar8 = iVar8 + 4;
      lVar15 = lVar15 + 1;
      iVar12 = iVar12 + 8;
      iVar9 = iVar9 + 0x1c;
    } while (iVar8 < 0xb8);
  }
  dVar18 = 1.0;
  if (piVar7[0x3b6] != 0) {
    func_0x82c33500(0x3ff0000000000000);
  }
  if (piVar7[0x3b5] != 0) {
    func_0x82c33f50(dVar18);
  }
  iVar8 = func_0x82b3fa48(piVar7[0x199]);
  uVar5 = DAT_8344ac48;
  if (iVar8 != 0) {
    func_0x82b3ff78(DAT_8344ac48,0,piVar7);
    func_0x82b3ff78(uVar5,1,piVar7);
  }
  piVar7[0x1ca6] = 0;
  (**(code **)(*piVar7 + 0x18))(piVar7);
  if (piVar7[0x3b8] != 0) {
    func_0x82b69338(dVar18);
  }
  if (piVar7[0x3ba] != 0) {
    func_0x82d4f460();
  }
  func_0x82b608a0(piVar7,1);
  iVar8 = func_0x82b3fa48(piVar7[0x199]);
  uVar5 = DAT_8344ac48;
  if (iVar8 != 0) {
    func_0x82b3ff78(DAT_8344ac48,3,piVar7);
    iVar8 = func_0x82b3f2f0(uVar5);
    if ((iVar8 != -1) && (piVar7[0x199] == iVar8)) {
      func_0x82b3ffe0(uVar5,piVar7);
    }
  }
  piVar7[0x32e] = (int)(float)((double)(float)piVar7[0xf73] + dVar18);
  func_0x82b61498(piVar7);
  func_0x82c64bf0(piVar7);
  func_0x82c605c0(piVar7);
  (**(code **)(*piVar7 + 400))(piVar7);
  bVar3 = false;
  if (piVar7[0x106d] == 0x10) {
    puVar11 = (undefined1 *)(piVar7[0x1bb9] + 0x330);
  }
  else {
    FUN_82efcac0(auStack_b0,(ulonglong)(uint)piVar7[piVar7[0x106d] + 0x1bbb] + 0x330,0x50);
    puVar11 = auStack_b0;
  }
  FUN_82efcac0(auStack_100,puVar11,0x50);
  iVar8 = piVar7[0x1055];
  piVar14 = piVar7 + 0x1055;
  if (iVar8 != 0) {
    FUN_82efcac0(auStack_128,piVar7 + 0x1067,0x18);
    cVar10 = func_0x82b97cc0(auStack_100,*(undefined8 *)(piVar7 + 0x1059),
                             *(undefined8 *)(piVar7 + 0x105b),*(undefined8 *)(piVar7 + 0x105d),
                             *(undefined8 *)(piVar7 + 0x105f),*(undefined8 *)(piVar7 + 0x1061),
                             *(undefined8 *)(piVar7 + 0x1063),*(undefined8 *)(piVar7 + 0x1065));
    if ((cVar10 != '\0') || (piVar7[0x106e] != 0)) {
LAB_82ca0cb8:
      iVar8 = 0;
      piVar16 = piVar7;
      if ((piVar7[0x1b0e] != 0) && (piVar7[0x1b18] != -1)) {
        iVar9 = (**(code **)(*piVar7 + 0xbc))(piVar7);
        if ((iVar9 < 0) || (9 < iVar9)) {
          piVar16 = (int *)0x0;
        }
        else {
          piVar16 = *(int **)((iVar9 + 0x5f) * 4 + DAT_83574a08);
        }
      }
      if (bVar3) {
        if (piVar16[0x106e] == 0) goto switchD_82ca0d40_caseD_19;
LAB_82ca0dc8:
        if (piVar7[0x106e] != 0) {
          if (bVar3) {
            local_108[0] = piVar16[0x1056];
          }
          else {
            local_108[0] = piVar7[0x1056];
          }
          local_110 = local_110 & 0xffffffff;
          puVar13 = &local_110;
          if (-1 < local_108[0]) {
            puVar13 = (ulonglong *)local_108;
          }
          iVar8 = *(int *)puVar13;
        }
      }
      else {
        switch(piVar7[0x1058]) {
        case 0x16:
        case 0x17:
        case 0x18:
          uVar6 = func_0x82ba4e48(piVar16);
          break;
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1d:
        case 0x1e:
        case 0x1f:
switchD_82ca0d40_caseD_19:
          uVar6 = (ulonglong)(uint)piVar16[0x1bb9];
          break;
        default:
          if (piVar7[0x106e] != 0) goto LAB_82ca0dc8;
          uVar6 = func_0x82ba4bd8(piVar7);
        }
        if ((uVar6 & 0xffffffff) == 0) goto LAB_82ca0dc8;
        iVar8 = func_0x82b99180(piVar7,uVar6,piVar7[0x1057],piVar7[0x1056],piVar7[0x1058]);
      }
      iVar9 = piVar7[0x1057];
      if ((((-1 < iVar9) && (iVar9 < 10)) &&
          (iVar9 = *(int *)((iVar9 + 0x5f) * 4 + DAT_83574a08), iVar9 != 0)) &&
         ((0 < iVar8 && (DAT_8333a484 != 0)))) {
        switch(piVar7[0x1058]) {
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1e:
        case 0x1f:
          local_110 = (ulonglong)iVar8;
          *piVar14 = 0;
          piVar7[0x1071] = 1;
          piVar7[0x1072] = (int)(float)(longlong)local_110;
          break;
        default:
          local_110 = (ulonglong)iVar8;
          func_0x82b97168((double)(longlong)local_110,iVar9);
          *piVar14 = 0;
          piVar7[0x106f] = 1;
          local_110 = (ulonglong)(iVar8 - piVar7[0x1056]);
          piVar7[0x1070] = (int)(float)(longlong)local_110;
        }
        if (DAT_83574a68 != 0) {
          iVar12 = piVar7[0x1056];
          if (-1 < piVar7[0x1056]) {
            iVar12 = iVar8;
          }
          iVar8 = *(int *)(iVar9 + 0x664);
          if ((iVar8 < 0) || (1 < iVar8)) {
            iVar8 = 0;
          }
          else {
            iVar8 = *(int *)((iVar8 + 1) * 4 + DAT_83574a68);
          }
          iVar9 = piVar7[0x199];
          if ((iVar9 < 0) || (1 < iVar9)) {
            iVar9 = 0;
          }
          else {
            iVar9 = *(int *)((iVar9 + 1) * 4 + DAT_83574a68);
          }
          if (iVar8 != 0) {
            *(int *)(iVar8 + 0x3b3c) = iVar12;
          }
          if (iVar9 != 0) {
            *(int *)(iVar9 + 0x3b40) = iVar12;
          }
        }
      }
      goto LAB_82ca103c;
    }
    if (iVar8 != 0) {
      func_0x822c1278(piVar7,auStack_100);
      iVar8 = func_0x82b95ed0();
      if (iVar8 != 0) {
        bVar3 = true;
        goto LAB_82ca0cb8;
      }
    }
  }
  if (piVar7[0x106f] == 0) {
    if ((piVar7[0x1071] == 0) ||
       (fVar4 = -(DAT_833c80f0 * DAT_8333a044 - (float)piVar7[0x1072]), piVar7[0x1072] = (int)fVar4,
       0.0 < fVar4)) goto LAB_82ca103c;
    piVar7[0x1072] = 0;
    piVar7[0x1071] = 0;
  }
  else {
    fVar4 = -(DAT_833c80f0 * DAT_8333a044 - (float)piVar7[0x1070]);
    piVar7[0x1070] = (int)fVar4;
    if (0.0 < fVar4) goto LAB_82ca103c;
    piVar7[0x1070] = 0;
    piVar7[0x106f] = 0;
  }
  piVar7[0x1073] = 0;
  if (*piVar14 == 0) {
    func_0x82b9a640(piVar14);
  }
LAB_82ca103c:
  iVar8 = func_0x82b3fa48(piVar7[0x199]);
  if (iVar8 != 0) {
    func_0x82b3ff78(DAT_8344ac48,0,piVar7);
  }
  return;
}

