// rea decompile_all
// name: FUN_82b77580
// address: 0x82b77580
// body: available
// range: 0x82b77580-0x82b778d7 inclusive
// range: 0x82b77900-0x82b77adb inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b77580(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  float fVar6;
  float fVar7;
  uint uVar8;
  int iVar9;
  int in_r0;
  int iVar11;
  int iVar12;
  undefined4 uVar13;
  undefined8 uVar10;
  int iVar14;
  int iVar15;
  int iVar16;
  undefined4 *puVar17;
  uint *puVar18;
  undefined1 *puVar19;
  longlong lVar20;
  int *piVar21;
  longlong lVar22;
  double dVar23;
  double dVar24;
  undefined8 uVar25;
  undefined1 auVar26 [16];
  undefined4 uStack_134;
  int local_130 [76];
  
  iVar11 = FUN_82efc8e0();
  puVar17 = &uStack_134;
  lVar22 = 0x14;
  do {
    puVar17[1] = 0;
    puVar17 = puVar17 + 2;
    *puVar17 = 0;
    lVar22 = lVar22 + -1;
  } while (lVar22 != 0);
  puVar18 = (uint *)(iVar11 + 0x31be8);
  uVar8 = *puVar18;
  if (0 < (int)uVar8) {
    lVar22 = -1;
    if (uVar8 < 0x199999a) {
      lVar20 = ((ulonglong)uVar8 + ((ulonglong)uVar8 & 0x3fffffff) * 4 & 0x7ffffff) << 5;
    }
    else {
      lVar20 = -1;
    }
    iVar12 = func_0x8279d3b0();
    if (iVar12 == 0) {
      uVar13 = func_0x8279dd90((lVar20 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar13 = func_0x8279cf88(lVar20);
    }
    uVar8 = *puVar18;
    *(undefined4 *)(iVar11 + 0x36190) = uVar13;
    if ((ulonglong)uVar8 < 0x199999a) {
      lVar22 = ((ulonglong)uVar8 + ((ulonglong)uVar8 & 0x3fffffff) * 4 & 0x7ffffff) << 5;
    }
    iVar12 = func_0x8279d3b0();
    if (iVar12 == 0) {
      uVar13 = func_0x8279dd90((lVar22 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar13 = func_0x8279cf88(lVar22);
    }
    *(undefined4 *)(iVar11 + 0x36194) = uVar13;
  }
  iVar12 = 0;
  uVar25 = 0;
  if (0 < (int)*puVar18) {
    auVar26 = vectorSplatImmediateSignedWord128(0);
    iVar15 = 0;
    auVar26 = vectorUnpackD3D128(auVar26,4);
    uVar13 = auVar26._12_4_;
    uVar4 = auVar26._8_4_;
    do {
      iVar12 = iVar12 + 1;
      puVar19 = (undefined1 *)(iVar15 + *(int *)(iVar11 + 0x36190));
      *(undefined4 *)(puVar19 + 0xc) = 0;
      *(undefined4 *)(puVar19 + 0x14) = 0;
      *puVar19 = 0;
      *(undefined4 *)(puVar19 + 0x30) = 0;
      puVar19[1] = 0;
      *(undefined4 *)(puVar19 + 0x34) = 0;
      puVar19[2] = 0;
      *(undefined4 *)(puVar19 + 0x38) = 0;
      *(undefined2 *)(puVar19 + 6) = 0xffff;
      *(undefined4 *)(puVar19 + 0x40) = 0;
      *(undefined4 *)(puVar19 + 0x10) = 0xffffffff;
      *(undefined4 *)(puVar19 + 0x44) = 0;
      *(undefined4 *)(puVar19 + 0x48) = 0;
      *(undefined4 *)(puVar19 + 0x18) = 0xffffffff;
      *(undefined4 *)(puVar19 + 0x1c) = 0xffffffff;
      puVar19[3] = 0;
      puVar19[4] = 0;
      *(undefined2 *)(puVar19 + 8) = 0;
      *(undefined2 *)(puVar19 + 10) = 0;
      *(undefined4 *)(puVar19 + 0x20) = 0xffffffff;
      puVar19[0x90] = 0xff;
      puVar19[0x91] = 0xff;
      puVar19[0x92] = 0xff;
      puVar19[0x93] = 0xff;
      puVar17 = (undefined4 *)((uint)(puVar19 + in_r0 + 0x50) & 0xfffffff0);
      *puVar17 = uVar13;
      puVar17[1] = uVar13;
      puVar17[2] = uVar13;
      puVar17[3] = uVar13;
      puVar17 = (undefined4 *)((uint)(puVar19 + 0x60) & 0xfffffff0);
      *puVar17 = uVar13;
      puVar17[1] = uVar13;
      puVar17[2] = uVar13;
      puVar17[3] = uVar4;
      puVar17 = (undefined4 *)((uint)(puVar19 + 0x70) & 0xfffffff0);
      *puVar17 = uVar13;
      puVar17[1] = uVar13;
      puVar17[2] = uVar13;
      puVar17[3] = uVar4;
      puVar17 = (undefined4 *)((uint)(puVar19 + 0x80) & 0xfffffff0);
      *puVar17 = uVar13;
      puVar17[1] = uVar13;
      puVar17[2] = uVar13;
      puVar17[3] = uVar4;
      *(undefined2 *)(puVar19 + 0x94) = 0xffff;
      *(undefined2 *)(puVar19 + 0x96) = 0xffff;
      puVar19[5] = 0;
      *(undefined4 *)(puVar19 + 0x24) = 0;
      puVar19 = (undefined1 *)(iVar15 + *(int *)(iVar11 + 0x36194));
      *(undefined4 *)(puVar19 + 0xc) = 0;
      *puVar19 = 0;
      *(undefined4 *)(puVar19 + 0x14) = 0;
      puVar19[1] = 0;
      *(undefined4 *)(puVar19 + 0x30) = 0;
      puVar19[2] = 0;
      *(undefined4 *)(puVar19 + 0x34) = 0;
      *(undefined2 *)(puVar19 + 6) = 0xffff;
      *(undefined4 *)(puVar19 + 0x38) = 0;
      *(undefined4 *)(puVar19 + 0x40) = 0;
      *(undefined4 *)(puVar19 + 0x10) = 0xffffffff;
      *(undefined4 *)(puVar19 + 0x44) = 0;
      *(undefined4 *)(puVar19 + 0x18) = 0xffffffff;
      *(undefined4 *)(puVar19 + 0x48) = 0;
      *(undefined4 *)(puVar19 + 0x1c) = 0xffffffff;
      puVar19[3] = 0;
      iVar15 = iVar15 + 0xa0;
      puVar19[4] = 0;
      *(undefined2 *)(puVar19 + 8) = 0;
      *(undefined2 *)(puVar19 + 10) = 0;
      *(undefined4 *)(puVar19 + 0x20) = 0xffffffff;
      puVar19[0x90] = 0xff;
      puVar19[0x91] = 0xff;
      puVar19[0x92] = 0xff;
      puVar19[0x93] = 0xff;
      puVar17 = (undefined4 *)((uint)(puVar19 + in_r0 + 0x50) & 0xfffffff0);
      *puVar17 = uVar13;
      puVar17[1] = uVar13;
      puVar17[2] = uVar13;
      puVar17[3] = uVar13;
      puVar17 = (undefined4 *)((uint)(puVar19 + 0x60) & 0xfffffff0);
      *puVar17 = uVar13;
      puVar17[1] = uVar13;
      puVar17[2] = uVar13;
      puVar17[3] = uVar4;
      puVar17 = (undefined4 *)((uint)(puVar19 + 0x70) & 0xfffffff0);
      *puVar17 = uVar13;
      puVar17[1] = uVar13;
      puVar17[2] = uVar13;
      puVar17[3] = uVar4;
      puVar17 = (undefined4 *)((uint)(puVar19 + 0x80) & 0xfffffff0);
      *puVar17 = uVar13;
      puVar17[1] = uVar13;
      puVar17[2] = uVar13;
      puVar17[3] = uVar4;
      *(undefined2 *)(puVar19 + 0x94) = 0xffff;
      *(undefined2 *)(puVar19 + 0x96) = 0xffff;
      puVar19[5] = 0;
      *(undefined4 *)(puVar19 + 0x24) = 0;
    } while (iVar12 < (int)*puVar18);
  }
  iVar15 = 0;
  puVar19 = *(undefined1 **)(iVar11 + 0x36190);
  iVar12 = *(int *)(iVar11 + 0x36194);
  if (0 < (int)*puVar18) {
    dVar23 = 3.1415927410125732;
    dVar24 = 1.0;
    piVar21 = (int *)(iVar11 + 0x31bf0);
    puVar17 = (undefined4 *)(iVar11 + 0x33bdc);
    do {
      *piVar21 = (int)puVar19;
      piVar21[1] = iVar12;
      iVar14 = puVar17[-3];
      *puVar19 = (char)iVar14;
      iVar16 = puVar17[-2];
      puVar19 = puVar19 + 0xa0;
      iVar12 = iVar12 + 0xa0;
      *(char *)(*piVar21 + 1) = (char)iVar16;
      uVar13 = *puVar17;
      *(char *)(*piVar21 + 2) = (char)uVar13;
      if ((DAT_835748f4 < 0x14) || (0x1d < DAT_835748f4)) {
        func_0x82b6fe98(iVar11,piVar21 + -1,puVar17 + -3,iVar14,uVar13);
      }
      else {
        switch(iVar14) {
        case 0:
          uVar10 = 6;
          break;
        case 1:
          uVar10 = 7;
          break;
        default:
          uVar10 = 9;
          break;
        case 4:
        case 5:
          uVar10 = 5;
          break;
        case 6:
        case 7:
        case 8:
          uVar10 = 4;
          break;
        case 9:
          uVar10 = 8;
        }
        func_0x82d56500(piVar21 + -1,uVar10,puVar17 + -3);
      }
      iVar9 = *piVar21;
      uVar4 = puVar17[3];
      uVar5 = puVar17[1];
      *(undefined4 *)(iVar9 + 0x34) = puVar17[2];
      *(undefined4 *)(iVar9 + 0x38) = uVar4;
      *(float *)(iVar9 + 0x3c) = (float)dVar24;
      *(undefined4 *)(iVar9 + 0x30) = uVar5;
      fVar6 = (float)puVar17[6];
      fVar7 = (float)puVar17[7];
      *(undefined4 *)(iVar9 + 0x40) = puVar17[5];
      *(float *)(iVar9 + 0x44) = -fVar6;
      *(float *)(iVar9 + 0x48) = (float)((double)fVar7 + dVar23);
      *(float *)(iVar9 + 0x4c) = (float)dVar24;
      func_0x8279ec00(iVar9 + 0x50,iVar9 + 0x40);
      iVar16 = iVar14 * 2 + iVar16;
      uVar1 = *(undefined1 *)((int)puVar17 + 0x25);
      uVar2 = *(undefined1 *)((int)puVar17 + 0x26);
      uVar3 = *(undefined1 *)((int)puVar17 + 0x27);
      *(undefined1 *)(*piVar21 + 0x90) = *(undefined1 *)(puVar17 + 9);
      iVar9 = local_130[iVar16];
      local_130[iVar16] = iVar9 + 1;
      *(undefined1 *)(*piVar21 + 0x91) = uVar1;
      *(undefined1 *)(*piVar21 + 0x92) = uVar2;
      *(undefined1 *)(*piVar21 + 0x93) = uVar3;
      *(short *)(*piVar21 + 0x94) = (short)puVar17[10];
      *(int *)(*piVar21 + 0x20) = iVar9;
      *(short *)(*piVar21 + 6) = (short)puVar17[0xc];
      *(short *)(*piVar21 + 0x96) = (short)puVar17[0xd];
      if ((*(int *)(iVar11 + 0x120) != 0) &&
         (uVar10 = FUN_82d600c0(*(int *)(iVar11 + 0x120),*(undefined4 *)(iVar11 + 0x164),iVar14,
                                uVar13), (int)uVar10 != -1)) {
        iVar14 = func_0x82d5efe8(*(undefined4 *)(iVar11 + 0x1620),uVar10);
        piVar21[7] = iVar14;
      }
      *(undefined4 *)(*piVar21 + 0x18) = *(undefined4 *)(*piVar21 + 0x10);
      *(undefined4 *)(*piVar21 + 0x14) = *(undefined4 *)(*piVar21 + 0xc);
      *(undefined4 *)(*piVar21 + 0x10) = 0;
      func_0x82d55ef0(piVar21 + -1,0x25);
      func_0x82d56248(uVar25,piVar21 + -1,0,1);
      iVar14 = *piVar21;
      iVar16 = iVar15 / 0xd + (iVar15 >> 0x1f);
      puVar17 = puVar17 + 0x14;
      piVar21 = piVar21 + 0x11;
      iVar16 = iVar15 + (iVar16 - (iVar16 >> 0x1f)) * -0xd;
      iVar15 = iVar15 + 1;
      *(float *)(iVar14 + 0xc) = (float)(longlong)(iVar16 * 0xf);
    } while (iVar15 < (int)*puVar18);
  }
  return;
}

