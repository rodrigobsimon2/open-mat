// rea decompile_all
// name: FUN_82b728f8
// address: 0x82b728f8
// body: available
// range: 0x82b728f8-0x82b72f3f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b728f8(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  float fVar4;
  float fVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  bool bVar11;
  int in_r0;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  int iVar15;
  int *piVar16;
  int *piVar17;
  int iVar19;
  longlong lVar18;
  undefined4 *puVar21;
  undefined1 *puVar22;
  ulonglong uVar20;
  int iVar23;
  int *piVar24;
  int *piVar25;
  longlong lVar26;
  uint uVar27;
  longlong lVar28;
  undefined8 in_f29;
  double dVar29;
  undefined8 in_f30;
  double dVar30;
  undefined8 in_f31;
  undefined8 uVar31;
  undefined1 auVar32 [16];
  undefined4 uStack_144;
  int local_140 [40];
  undefined8 local_a0;
  undefined8 local_98;
  undefined8 local_90;
  
  iVar12 = FUN_82efc8d8();
  local_a0 = in_f29;
  local_98 = in_f30;
  local_90 = in_f31;
  puVar21 = &uStack_144;
  lVar28 = 0x14;
  do {
    puVar21[1] = 1;
    puVar21 = puVar21 + 2;
    *puVar21 = 0;
    lVar28 = lVar28 + -1;
  } while (lVar28 != 0);
  bVar11 = false;
  if (((*(int *)(iVar12 + 0x1a8) != 0) && (*(int **)(iVar12 + 0x1b8) != (int *)0x0)) &&
     (0 < **(int **)(iVar12 + 0x1b8))) {
    bVar11 = true;
  }
  uVar27 = *(uint *)(iVar12 + 0x1664);
  if (0 < (int)uVar27) {
    lVar28 = -1;
    if (uVar27 < 0x199999a) {
      lVar26 = ((ulonglong)uVar27 + ((ulonglong)uVar27 & 0x3fffffff) * 4 & 0x7ffffff) << 5;
    }
    else {
      lVar26 = -1;
    }
    iVar13 = func_0x8279d3b0();
    if (iVar13 == 0) {
      uVar14 = func_0x8279dd90((lVar26 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar14 = func_0x8279cf88(lVar26);
    }
    uVar27 = *(uint *)(iVar12 + 0x1664);
    *(undefined4 *)(iVar12 + 0x31be0) = uVar14;
    if ((ulonglong)uVar27 < 0x199999a) {
      lVar28 = ((ulonglong)uVar27 + ((ulonglong)uVar27 & 0x3fffffff) * 4 & 0x7ffffff) << 5;
    }
    iVar13 = func_0x8279d3b0();
    if (iVar13 == 0) {
      uVar14 = func_0x8279dd90((lVar28 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar14 = func_0x8279cf88(lVar28);
    }
    *(undefined4 *)(iVar12 + 0x31be4) = uVar14;
  }
  iVar13 = 0;
  uVar31 = 0;
  if (0 < *(int *)(iVar12 + 0x1664)) {
    auVar32 = vectorSplatImmediateSignedWord128(0);
    iVar23 = 0;
    auVar32 = vectorUnpackD3D128(auVar32,4);
    uVar14 = auVar32._12_4_;
    uVar10 = auVar32._8_4_;
    do {
      iVar13 = iVar13 + 1;
      puVar22 = (undefined1 *)(iVar23 + *(int *)(iVar12 + 0x31be0));
      *(undefined4 *)(puVar22 + 0xc) = 0;
      *(undefined4 *)(puVar22 + 0x14) = 0;
      *puVar22 = 0;
      *(undefined4 *)(puVar22 + 0x30) = 0;
      puVar22[1] = 0;
      *(undefined4 *)(puVar22 + 0x34) = 0;
      puVar22[2] = 0;
      *(undefined4 *)(puVar22 + 0x38) = 0;
      *(undefined2 *)(puVar22 + 6) = 0xffff;
      *(undefined4 *)(puVar22 + 0x40) = 0;
      *(undefined4 *)(puVar22 + 0x10) = 0xffffffff;
      *(undefined4 *)(puVar22 + 0x44) = 0;
      *(undefined4 *)(puVar22 + 0x48) = 0;
      *(undefined4 *)(puVar22 + 0x18) = 0xffffffff;
      *(undefined4 *)(puVar22 + 0x1c) = 0xffffffff;
      puVar22[3] = 0;
      puVar22[4] = 0;
      *(undefined2 *)(puVar22 + 8) = 0;
      *(undefined2 *)(puVar22 + 10) = 0;
      *(undefined4 *)(puVar22 + 0x20) = 0xffffffff;
      puVar22[0x90] = 0xff;
      puVar22[0x91] = 0xff;
      puVar22[0x92] = 0xff;
      puVar22[0x93] = 0xff;
      puVar21 = (undefined4 *)((uint)(puVar22 + in_r0 + 0x50) & 0xfffffff0);
      *puVar21 = uVar14;
      puVar21[1] = uVar14;
      puVar21[2] = uVar14;
      puVar21[3] = uVar14;
      puVar21 = (undefined4 *)((uint)(puVar22 + 0x60) & 0xfffffff0);
      *puVar21 = uVar14;
      puVar21[1] = uVar14;
      puVar21[2] = uVar14;
      puVar21[3] = uVar10;
      puVar21 = (undefined4 *)((uint)(puVar22 + 0x70) & 0xfffffff0);
      *puVar21 = uVar14;
      puVar21[1] = uVar14;
      puVar21[2] = uVar14;
      puVar21[3] = uVar10;
      puVar21 = (undefined4 *)((uint)(puVar22 + 0x80) & 0xfffffff0);
      *puVar21 = uVar14;
      puVar21[1] = uVar14;
      puVar21[2] = uVar14;
      puVar21[3] = uVar10;
      *(undefined2 *)(puVar22 + 0x94) = 0xffff;
      *(undefined2 *)(puVar22 + 0x96) = 0xffff;
      puVar22[5] = 0;
      *(undefined4 *)(puVar22 + 0x24) = 0;
      puVar22 = (undefined1 *)(*(int *)(iVar12 + 0x31be4) + iVar23);
      *(undefined4 *)(puVar22 + 0xc) = 0;
      *puVar22 = 0;
      *(undefined4 *)(puVar22 + 0x14) = 0;
      puVar22[1] = 0;
      *(undefined4 *)(puVar22 + 0x30) = 0;
      puVar22[2] = 0;
      *(undefined4 *)(puVar22 + 0x34) = 0;
      *(undefined2 *)(puVar22 + 6) = 0xffff;
      *(undefined4 *)(puVar22 + 0x38) = 0;
      *(undefined4 *)(puVar22 + 0x40) = 0;
      *(undefined4 *)(puVar22 + 0x10) = 0xffffffff;
      *(undefined4 *)(puVar22 + 0x44) = 0;
      *(undefined4 *)(puVar22 + 0x18) = 0xffffffff;
      *(undefined4 *)(puVar22 + 0x48) = 0;
      *(undefined4 *)(puVar22 + 0x1c) = 0xffffffff;
      puVar22[3] = 0;
      iVar23 = iVar23 + 0xa0;
      puVar22[4] = 0;
      *(undefined2 *)(puVar22 + 8) = 0;
      *(undefined2 *)(puVar22 + 10) = 0;
      *(undefined4 *)(puVar22 + 0x20) = 0xffffffff;
      puVar22[0x90] = 0xff;
      puVar22[0x91] = 0xff;
      puVar22[0x92] = 0xff;
      puVar22[0x93] = 0xff;
      puVar21 = (undefined4 *)((uint)(puVar22 + in_r0 + 0x50) & 0xfffffff0);
      *puVar21 = uVar14;
      puVar21[1] = uVar14;
      puVar21[2] = uVar14;
      puVar21[3] = uVar14;
      puVar21 = (undefined4 *)((uint)(puVar22 + 0x60) & 0xfffffff0);
      *puVar21 = uVar14;
      puVar21[1] = uVar14;
      puVar21[2] = uVar14;
      puVar21[3] = uVar10;
      puVar21 = (undefined4 *)((uint)(puVar22 + 0x70) & 0xfffffff0);
      *puVar21 = uVar14;
      puVar21[1] = uVar14;
      puVar21[2] = uVar14;
      puVar21[3] = uVar10;
      puVar21 = (undefined4 *)((uint)(puVar22 + 0x80) & 0xfffffff0);
      *puVar21 = uVar14;
      puVar21[1] = uVar14;
      puVar21[2] = uVar14;
      puVar21[3] = uVar10;
      *(undefined2 *)(puVar22 + 0x94) = 0xffff;
      *(undefined2 *)(puVar22 + 0x96) = 0xffff;
      puVar22[5] = 0;
      *(undefined4 *)(puVar22 + 0x24) = 0;
    } while (iVar13 < *(int *)(iVar12 + 0x1664));
  }
  iVar13 = *(int *)(iVar12 + 0x31be0);
  lVar28 = 0;
  iVar23 = *(int *)(iVar12 + 0x31be4);
  if (0 < *(int *)(iVar12 + 0x1664)) {
    dVar29 = 3.1415927410125732;
    dVar30 = 1.0;
    piVar25 = (int *)(iVar12 + 0x12fb0);
    piVar24 = (int *)(iVar12 + 0x1670);
    piVar16 = (int *)(iVar12 + 0x30470);
    do {
      piVar24[-1] = iVar13;
      *piVar24 = iVar23;
      iVar13 = iVar13 + 0xa0;
      iVar23 = iVar23 + 0xa0;
      lVar26 = 0;
      uVar27 = (uint)lVar28;
      if (0 < (int)uVar27) {
        iVar15 = *piVar25;
        piVar17 = (int *)(iVar12 + 0x30470);
LAB_82b72c1c:
        pcVar6 = *(char **)(*piVar17 * 0x30 + iVar12 + 0x166c);
        if (iVar15 < 0) {
LAB_82b72c68:
          lVar26 = lVar26 + 1;
          piVar17 = piVar17 + 1;
          if ((int)uVar27 <= (int)lVar26) goto LAB_82b72cd4;
          goto LAB_82b72c1c;
        }
        iVar19 = (int)*pcVar6;
        if ((iVar15 != iVar19) || ((int)pcVar6[1] <= piVar25[1])) {
          if (iVar15 < iVar19) {
            if ((int)lVar26 < (int)uVar27) {
              lVar18 = lVar28 - lVar26;
              piVar17 = piVar16;
              do {
                *piVar17 = piVar17[-1];
                piVar17 = piVar17 + -1;
                lVar18 = lVar18 + -1;
              } while (lVar18 != 0);
            }
            goto LAB_82b72cc8;
          }
          goto LAB_82b72c68;
        }
        if ((int)lVar26 < (int)uVar27) {
          lVar18 = lVar28 - lVar26;
          piVar17 = piVar16;
          do {
            *piVar17 = piVar17[-1];
            piVar17 = piVar17 + -1;
            lVar18 = lVar18 + -1;
          } while (lVar18 != 0);
        }
LAB_82b72cc8:
        *(uint *)((int)((lVar26 + 0xc11cU & 0xffffffff) << 2) + iVar12) = uVar27;
      }
LAB_82b72cd4:
      if ((uint)lVar26 == uVar27) {
        *(uint *)((int)((lVar26 + 0xc11cU & 0xffffffff) << 2) + iVar12) = uVar27;
      }
      iVar7 = *piVar25;
      *(char *)piVar24[-1] = (char)iVar7;
      *(char *)(piVar24[-1] + 1) = (char)piVar25[1];
      iVar8 = piVar25[3];
      *(char *)(piVar24[-1] + 2) = (char)iVar8;
      iVar15 = piVar25[6];
      iVar9 = piVar24[-1];
      iVar19 = piVar25[5];
      *(int *)(iVar9 + 0x30) = piVar25[4];
      *(int *)(iVar9 + 0x34) = iVar19;
      *(int *)(iVar9 + 0x38) = iVar15;
      *(float *)(iVar9 + 0x3c) = (float)dVar30;
      fVar4 = (float)piVar25[9];
      fVar5 = (float)piVar25[10];
      *(int *)(iVar9 + 0x40) = piVar25[8];
      *(float *)(iVar9 + 0x44) = -fVar4;
      *(float *)(iVar9 + 0x48) = (float)((double)fVar5 + dVar29);
      *(float *)(iVar9 + 0x4c) = (float)dVar30;
      func_0x8279ec00(iVar9 + 0x50,iVar9 + 0x40);
      uVar1 = *(undefined1 *)((int)piVar25 + 0x31);
      uVar2 = *(undefined1 *)((int)piVar25 + 0x32);
      uVar3 = *(undefined1 *)((int)piVar25 + 0x33);
      *(undefined1 *)(piVar24[-1] + 0x90) = *(undefined1 *)(piVar25 + 0xc);
      *(undefined1 *)(piVar24[-1] + 0x91) = uVar1;
      *(undefined1 *)(piVar24[-1] + 0x92) = uVar2;
      *(undefined1 *)(piVar24[-1] + 0x93) = uVar3;
      *(short *)(piVar24[-1] + 0x94) = (short)piVar25[0xd];
      *(short *)(piVar24[-1] + 6) = (short)piVar25[0xf];
      *(short *)(piVar24[-1] + 0x96) = (short)piVar25[0x10];
      if ((-1 < iVar7) && (*(int *)(iVar12 + 0x120) != 0)) {
        lVar26 = FUN_82d600c0(*(int *)(iVar12 + 0x120),*(undefined4 *)(iVar12 + 0x160),iVar7,iVar8);
        piVar25[0xe] = (int)lVar26;
        if (bVar11) {
          lVar26 = (longlong)*(char *)(*(int *)(iVar12 + 0x1b8) + uVar27 + 0xbbc);
        }
        iVar15 = func_0x82d5ee38(*(undefined4 *)(iVar12 + 0x1620),lVar26);
        piVar24[7] = iVar15;
      }
      *(undefined4 *)(piVar24[-1] + 0x18) = *(undefined4 *)(piVar24[-1] + 0x10);
      *(undefined4 *)(piVar24[-1] + 0x14) = *(undefined4 *)(piVar24[-1] + 0xc);
      *(undefined4 *)(piVar24[-1] + 0x10) = 0;
      func_0x82d54eb8(piVar24 + -2);
      func_0x82d55100(uVar31,piVar24 + -2,0,1);
      piVar17 = piVar24 + -1;
      piVar16 = piVar16 + 1;
      piVar25 = piVar25 + 0x14;
      piVar24 = piVar24 + 0xc;
      uVar20 = lVar28 + ((longlong)((int)uVar27 / 0x1e + ((int)uVar27 >> 0x1f)) +
                        (ulonglong)(uVar27 >> 0x1f)) * -0x1e;
      lVar28 = lVar28 + 1;
      *(float *)(*piVar17 + 0xc) =
           (float)(longlong)((int)uVar20 + (int)((uVar20 & 0xffffffff) << 2));
    } while ((int)lVar28 < *(int *)(iVar12 + 0x1664));
  }
  iVar13 = 0;
  do {
    iVar23 = 0;
    if (0 < *(int *)(iVar12 + 0x1664)) {
      piVar16 = (int *)(iVar12 + 0x30470);
      do {
        pcVar6 = *(char **)(*piVar16 * 0x30 + iVar12 + 0x166c);
        if (pcVar6[2] == iVar13) {
          iVar19 = *pcVar6 * 2 + (int)pcVar6[1];
          iVar15 = local_140[iVar19];
          local_140[iVar19] = iVar15 + 1;
          *(int *)(pcVar6 + 0x20) = iVar15;
        }
        iVar23 = iVar23 + 1;
        piVar16 = piVar16 + 1;
      } while (iVar23 < *(int *)(iVar12 + 0x1664));
    }
    iVar13 = iVar13 + 1;
  } while (iVar13 < 4);
  return;
}

