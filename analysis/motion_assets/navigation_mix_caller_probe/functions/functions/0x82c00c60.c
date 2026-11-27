// rea decompile_all
// name: FUN_82c00c60
// address: 0x82c00c60
// body: available
// range: 0x82c00c60-0x82c015a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b665e2492bc3102890e22d4231c89e4f4126628f7f3fbb8439a143fc73e1a9a4
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_caller_probe/seeds.tsv (sha256 b07477f9797e3211e489b578c8ac17c81cf23af459cc4be88b107afdafe39485: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c00c60(void)

{
  char *pcVar1;
  bool bVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  char cVar11;
  int iVar6;
  undefined2 uVar9;
  short sVar10;
  undefined4 *puVar7;
  undefined4 uVar8;
  uint uVar12;
  undefined8 *puVar13;
  longlong lVar14;
  double dVar15;
  double dVar16;
  undefined8 uStack_60;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  
  piVar3 = (int *)FUN_82efc900();
  iVar4 = piVar3[4];
  uStack_58 = *(undefined4 *)(iVar4 + 0x24);
  dVar16 = (double)*(float *)(iVar4 + 0x30);
  uStack_54 = *(undefined4 *)(iVar4 + 0x28);
  uStack_50 = *(undefined4 *)(iVar4 + 0x2c);
  if (piVar3[7] < 6) {
    iVar5 = 0;
    iVar4 = (**(code **)(*(int *)*piVar3 + 0xbc))();
    dVar16 = 0.0;
    if (((iVar4 < 0) || (9 < iVar4)) ||
       (iVar4 = *(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08), iVar4 == 0)) {
LAB_82c00d64:
      iVar4 = func_0x82235bc8(&uStack_58,0x20,0);
      if (iVar4 == 0) {
        return 0;
      }
    }
    else {
      iVar5 = func_0x82c1e0b8(0,*(undefined4 *)(iVar4 + 0x6ee4),0x40);
      if (iVar5 == 0) {
        func_0x82b98d40(iVar4,10);
        cVar11 = func_0x82904660();
        if (((cVar11 == '\0') || (dVar15 = (double)func_0x82b98d58(iVar4,10), dVar15 <= dVar16)) ||
           (iVar5 = func_0x82c1e0b8(dVar16,*(undefined4 *)(iVar4 + 0x6f14),0x40), iVar5 == 0))
        goto LAB_82c00d64;
      }
    }
    iVar4 = func_0x82235bc8(&uStack_58,0xde,0);
    if (iVar4 == 0) {
      iVar4 = func_0x82235bc8(&uStack_58,0xf4,0);
    }
    pcVar1 = *(char **)(piVar3[4] + 0xce0);
    piVar3[0x58] = (int)(float)dVar16;
    if (((iVar4 == 0) && (iVar4 = func_0x82235cb0(&uStack_58,2,0), iVar4 == 0)) &&
       ((iVar4 = func_0x82235cb0(&uStack_58,0xdf,0), iVar4 == 0 &&
        (iVar4 = func_0x82235cb0(&uStack_58,0x5d,0), iVar4 == 0)))) {
      iVar4 = func_0x82235cb0(&uStack_58,0x49,0);
    }
    iVar6 = func_0x82efa278(piVar3[0xb]);
    if ((iVar6 == 0) || (iVar6 = func_0x82235cb0(&uStack_58,0xeb,0), iVar6 == 0)) {
      if (iVar4 == 0) {
        return 0;
      }
      uStack_60 = (ulonglong)(int)(uint)*(ushort *)(iVar4 + 2);
      piVar3[0x5b] = (int)(float)uStack_60;
      if (piVar3[7] == 0) {
        piVar3[0x5b] = (int)((float)uStack_60 + 20.0);
      }
    }
    else {
      uStack_60 = (ulonglong)(int)(uint)*(ushort *)(iVar6 + 2);
      piVar3[0x5b] = (int)(float)uStack_60;
    }
    if (pcVar1 == (char *)0x0) {
      if (iVar5 == 0) {
        iVar4 = func_0x82235bc8(&uStack_58,0x20,0);
        iVar5 = func_0x82235bc8(&uStack_58,0x21,0);
        if ((iVar4 == 0) || (iVar5 == 0)) {
          piVar3[0x59] = (int)(((float)piVar3[0x5b] + (float)piVar3[0x58]) * 0.5);
        }
        else {
          uStack_60 = (ulonglong)(int)((uint)*(ushort *)(iVar5 + 2) + (uint)*(ushort *)(iVar4 + 2));
          piVar3[0x59] = (int)((float)uStack_60 * 0.5);
        }
      }
      else {
        uStack_60 = (ulonglong)(int)(uint)*(ushort *)(iVar5 + 2);
        piVar3[0x59] = (int)(float)uStack_60;
      }
      piVar3[100] = 0;
      goto LAB_82c011f4;
    }
    if (dVar16 <= (double)*(float *)(piVar3[4] + 0xb88)) {
      piVar3[0x59] = (int)*(float *)(piVar3[4] + 0xb88);
    }
    else {
      uStack_60 = (ulonglong)(int)(uint)*(ushort *)(pcVar1 + 2);
      piVar3[0x59] = (int)(float)uStack_60;
    }
    if (*pcVar1 == -0x73) {
      piVar3[100] = *(int *)(pcVar1 + 8);
      goto LAB_82c011f4;
    }
    piVar3[100] = *(int *)(pcVar1 + 4);
    if (iRam8333a14c != 0) {
      iVar4 = (**(code **)(*(int *)*piVar3 + 0xbc))();
      if ((iVar4 < 0) || (9 < iVar4)) {
        iVar4 = 0;
      }
      else {
        iVar4 = *(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08);
      }
      uVar9 = func_0x82c5d490(*piVar3);
      iVar5 = func_0x82b95c00(uVar9);
      if ((((iVar5 != 0) && (iVar4 != 0)) && (*(int *)(iVar4 + 0x3d18) != 0)) &&
         ((iVar4 = func_0x822c2840(*piVar3), iVar4 == 0 || (*(short *)(iVar4 + 10) != 0x26a)))) {
        piVar3[100] = 0x73c;
      }
    }
    if (((((((int *)*piVar3)[0xe65] != 0) &&
          (iVar4 = (**(code **)(*(int *)*piVar3 + 0xbc))(), -1 < iVar4)) &&
         ((iVar4 < 10 && (*(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08) != 0)))) &&
        ((((sVar10 = func_0x82c5d490(), sVar10 == 4 || (sVar10 == 0xb)) || (sVar10 == 0xc)) ||
         ((sVar10 == 0xd || (sVar10 == 0xe)))))) &&
       (puVar7 = (undefined4 *)
                 func_0x82b9c7e8(*piVar3,(ulonglong)*(uint *)(*piVar3 + 0x6ee4) + 0x330),
       puVar7 != (undefined4 *)0x0)) {
      puVar13 = &uStack_60;
      uStack_60 = uStack_60 & 0xffffffffffffff;
      lVar14 = 7;
      do {
        puVar13 = (undefined8 *)((int)puVar13 + 1);
        *(undefined1 *)puVar13 = 0;
        lVar14 = lVar14 + -1;
      } while (lVar14 != 0);
      func_0x82ef13d8(uRam8357776c,*puVar7,&uStack_60,0);
      if (((uStack_60._0_1_ == 'A') && (uStack_60._1_1_ == '0')) && (uStack_60._2_1_ == '2')) {
        if (piVar3[0xb] == 9) {
          iVar4 = 0x5a0;
        }
        else {
          if (piVar3[0xb] != 10) goto LAB_82c010cc;
          iVar4 = 0x5a1;
        }
        piVar3[100] = iVar4;
      }
    }
LAB_82c010cc:
    iVar4 = (**(code **)(*(int *)*piVar3 + 0xbc))();
    if ((((-1 < iVar4) && (iVar4 < 10)) &&
        (iVar4 = *(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08), iVar4 != 0)) &&
       (*(int *)(*(int *)(iVar4 + 0x68c) + 0x9c8) == 1)) {
      if (piVar3[0xb] == 9) {
        piVar3[100] = 9000;
      }
      else if (piVar3[0xb] == 10) {
        piVar3[100] = 0x2329;
      }
    }
LAB_82c011f4:
    iVar4 = func_0x82b9c870(*piVar3,(ulonglong)(uint)piVar3[4] + 0x330);
    if (iVar4 == 0) {
      return 1;
    }
    if ((*(uint *)(iVar4 + 0x78) & 0xf) == 0) {
      return 1;
    }
    iVar4 = (**(code **)(*(int *)*piVar3 + 0xbc))();
    if (iVar4 < 0) {
      return 1;
    }
    if (9 < iVar4) {
      return 1;
    }
    iVar4 = *(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08);
    if (iVar4 == 0) {
      return 1;
    }
    iVar4 = *(int *)(iVar4 + 0x3d0c);
    if (iVar4 < 3) {
      return 1;
    }
    if ((4 < iVar4) && (iVar4 != 6)) {
      return 1;
    }
    if (iRam8344fb94 == 0) {
      return 1;
    }
    iVar4 = func_0x82bfebd0(iRam8344fb94,piVar3[100]);
    if (iVar4 < 0) {
      return 1;
    }
    piVar3[100] = iVar4;
    return 1;
  }
  bVar2 = false;
  dVar15 = 10000.0;
  if (piVar3[7] < 9) {
    iVar4 = func_0x82235c28(dVar16,0x40c3880000000000,&uStack_58);
    if ((((iVar4 == 0) && (iVar4 = func_0x82235c28(dVar16,dVar15,&uStack_58), iVar4 == 0)) &&
        (iVar4 = func_0x82235c28(dVar16,dVar15,&uStack_58), iVar4 == 0)) &&
       (iVar4 = func_0x82235c28(dVar16,dVar15,&uStack_58), iVar4 == 0)) {
LAB_82c01400:
      bVar2 = true;
    }
    else {
      uStack_60 = (ulonglong)(int)(uint)*(ushort *)(iVar4 + 2);
      dVar15 = (double)uStack_60;
    }
  }
  else {
    iVar4 = func_0x82235c28(dVar16,0x40c3880000000000,&uStack_58);
    if (iVar4 != 0) {
      uStack_60 = (ulonglong)(int)(uint)*(ushort *)(iVar4 + 2);
      dVar16 = (double)uStack_60;
    }
    iVar4 = func_0x82235c28(dVar16,dVar15,&uStack_58);
    if (((iVar4 == 0) && (iVar4 = func_0x82235c28(dVar16,dVar15,&uStack_58), iVar4 == 0)) &&
       (iVar4 = func_0x82235c28(dVar16,dVar15,&uStack_58), iVar4 == 0)) goto LAB_82c01400;
    uStack_60 = (ulonglong)(int)(uint)*(ushort *)(iVar4 + 2);
    dVar15 = (double)uStack_60;
  }
  iVar4 = func_0x82235c28(dVar16,dVar15,&uStack_58);
  if (iVar4 == 0) {
    return 0;
  }
  piVar3[0x58] = 0;
  uStack_60 = (ulonglong)(int)(uint)*(ushort *)(iVar4 + 2);
  piVar3[0x59] = (int)(float)uStack_60;
  iVar5 = func_0x82235c28(dVar16,dVar15,&uStack_58);
  if (iVar5 == 0) {
    piVar3[0x5a] = piVar3[0x59];
  }
  else {
    piVar3[9] = 1;
    uStack_60 = (ulonglong)(int)(uint)*(ushort *)(iVar5 + 2);
    piVar3[0x5a] = (int)(float)uStack_60;
    piVar3[0x66] = *(int *)(iVar5 + 8);
    piVar3[0x67] = *(int *)(iVar5 + 0xc);
  }
  if (piVar3[9] == 0) {
    if (bVar2) {
      return 0;
    }
    piVar3[0x5b] = (int)(float)dVar15;
  }
  else {
    piVar3[0x5b] = (int)((float)piVar3[0x5a] + 4.0);
  }
  uVar12 = *(uint *)(iVar4 + 4);
  if (uVar12 == 0) {
    lVar14 = (**(code **)(*(int *)*piVar3 + 0x17c))();
    uVar12 = (uint)(lVar14 != 0);
  }
  else {
    if (uVar12 != 1) {
      if (uVar12 < 3) {
        piVar3[8] = 1;
        piVar3[10] = -1;
      }
      goto LAB_82c01548;
    }
    uVar8 = (**(code **)(*(int *)*piVar3 + 0x17c))();
    uVar12 = (uint)LZCOUNT(uVar8) >> 5;
  }
  piVar3[10] = uVar12;
  piVar3[8] = 0;
LAB_82c01548:
  if ((piVar3[8] == 0) || (iVar5 = (**(code **)(*(int *)*piVar3 + 0x17c))(), iVar5 == 0)) {
    piVar3[100] = *(int *)(iVar4 + 8);
    iVar4 = *(int *)(iVar4 + 0xc);
  }
  else {
    piVar3[100] = *(int *)(iVar4 + 0xc);
    iVar4 = *(int *)(iVar4 + 8);
  }
  piVar3[0x65] = iVar4;
  return 1;
}

