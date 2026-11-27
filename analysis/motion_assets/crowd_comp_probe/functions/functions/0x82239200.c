// rea decompile_all
// name: FUN_82239200
// address: 0x82239200
// body: available
// range: 0x82239200-0x822395cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 26390b7d8dd9a22cea7402cc93b1ef1b020d398c544655c0aa0e814b02c704ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_comp_probe/seeds.tsv (sha256 12fedae8044153aade6f35872d2f828df4cb6543bfaf9b7a06df61013e78bb86: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82239200(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined8 in_r0;
  ulonglong uVar3;
  int *piVar5;
  int iVar6;
  undefined8 uVar4;
  int iVar7;
  int iVar8;
  longlong *plVar9;
  longlong lVar10;
  int iVar11;
  int *piVar12;
  int iVar13;
  float *pfVar14;
  longlong lVar15;
  double dVar16;
  double dVar17;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs52 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs59 [16];
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined1 auVar18 [16];
  undefined4 uVar19;
  undefined4 uVar20;
  undefined4 uVar21;
  undefined4 uVar22;
  undefined4 uVar23;
  undefined4 uVar24;
  undefined4 uVar25;
  undefined4 uVar26;
  undefined4 uVar27;
  undefined4 uVar28;
  undefined4 uVar29;
  undefined4 uVar30;
  undefined4 uVar31;
  undefined4 uVar32;
  undefined4 uVar33;
  undefined4 uVar34;
  undefined4 local_330;
  undefined4 uStack_32c;
  undefined4 local_328;
  undefined8 local_300;
  undefined8 local_2f8;
  undefined8 local_2f0;
  undefined8 local_2e8;
  undefined4 local_2b0;
  undefined4 local_2ac;
  undefined4 local_2a8;
  
  uVar3 = ZEXT48(&stack0x00000000);
  FUN_82efc8e4();
  piVar5 = (int *)FUN_82efd69c();
  if ((param_2 & 0xffffffff) != 0) {
    *piVar5 = (int)param_2;
    lVar10 = uVar3 - 0x2b0;
    iVar1 = *(int *)((int)param_2 + 0xbc);
    lVar15 = 0x1d;
    do {
      *(undefined8 *)((int)lVar10 + 0x18) = 0;
      lVar10 = lVar10 + 0x10;
      *(undefined8 *)lVar10 = 0;
      lVar15 = lVar15 + -1;
    } while (lVar15 != 0);
    piVar12 = piVar5 + 0x330;
    lVar10 = 0xf;
    do {
      iVar6 = func_0x82238cd0(piVar12);
      lVar10 = lVar10 + -1;
      piVar12 = (int *)(iVar6 + 0xd0);
    } while (lVar10 != 0);
    auVar18 = vectorSplatImmediateSignedWord128(0);
    lVar10 = -0x7dffecf0;
    auVar18 = vectorUnpackD3D128(auVar18,4);
    lVar15 = uVar3 - 0x2a0;
    pfVar14 = (float *)(piVar5 + 9);
    dVar17 = 0.0;
    dVar16 = 1.0;
    uVar19 = auVar18._12_4_;
    uVar22 = auVar18._8_4_;
    uVar20 = uVar19;
    uVar21 = uVar19;
    uVar23 = uVar19;
    uVar24 = uVar19;
    uVar25 = uVar19;
    uVar26 = uVar22;
    uVar27 = uVar19;
    uVar28 = uVar19;
    uVar29 = uVar19;
    uVar30 = uVar22;
    uVar31 = uVar19;
    uVar32 = uVar19;
    uVar33 = uVar19;
    uVar34 = uVar19;
    do {
      func_0x827a0568(lVar15,lVar10);
      pfVar14[-3] = (float)dVar17;
      pfVar14[-4] = (float)dVar17;
      lVar10 = lVar10 + 0x24;
      pfVar14[-5] = (float)dVar17;
      pfVar14[-2] = (float)dVar16;
      lVar15 = lVar15 + 0x10;
      pfVar14[1] = (float)dVar17;
      *pfVar14 = (float)dVar17;
      pfVar14[-1] = (float)dVar17;
      pfVar14[2] = (float)dVar16;
      puVar2 = (undefined4 *)((uint)(pfVar14 + 3) & 0xfffffff0);
      *puVar2 = uVar31;
      puVar2[1] = uVar32;
      puVar2[2] = uVar33;
      puVar2[3] = uVar34;
      puVar2 = (undefined4 *)((uint)(pfVar14 + 7) & 0xfffffff0);
      *puVar2 = uVar27;
      puVar2[1] = uVar28;
      puVar2[2] = uVar29;
      puVar2[3] = uVar30;
      puVar2 = (undefined4 *)((uint)(pfVar14 + 0xb) & 0xfffffff0);
      *puVar2 = uVar23;
      puVar2[1] = uVar24;
      puVar2[2] = uVar25;
      puVar2[3] = uVar26;
      puVar2 = (undefined4 *)((uint)(pfVar14 + 0xf) & 0xfffffff0);
      *puVar2 = uVar19;
      puVar2[1] = uVar20;
      puVar2[2] = uVar21;
      puVar2[3] = uVar22;
      pfVar14[0x13] = 0.0;
      pfVar14[0x14] = -NAN;
      pfVar14[0x15] = -NAN;
      pfVar14[0x16] = -NAN;
      pfVar14 = pfVar14 + 0x1c;
    } while ((int)lVar10 < -0x7dffe8dc);
    iVar6 = 0;
    if (0 < iVar1) {
      iVar13 = 0;
LAB_82239334:
      if (((-1 < iVar6) && (iVar6 < *(int *)(*piVar5 + 0xbc))) &&
         (plVar9 = (longlong *)(*(int *)(*piVar5 + 0xb8) + iVar13), plVar9 != (longlong *)0x0)) {
        iVar11 = 0;
        lVar10 = uVar3 - 0x2a0;
        do {
          if ((*plVar9 == *(longlong *)lVar10) && (plVar9[1] == ((longlong *)lVar10)[1])) {
            piVar5[iVar11 * 0x1c + 0x1d] = iVar6;
            iVar7 = *piVar5;
            if ((iVar11 * 9 & 0x3fffffffU) == 0x1f7ffb38) {
              iVar7 = -1;
            }
            else {
              uVar4 = func_0x82754e18();
              iVar7 = func_0x82754e90(iVar7,uVar4);
            }
            piVar5[iVar11 * 0x1c + 0x1e] = iVar7;
            if (-1 < iVar7) {
              iVar8 = 0;
              piVar12 = piVar5 + 0x361;
              goto LAB_822393f4;
            }
            piVar5[iVar11 * 0x1c + 0x1d] = -1;
            break;
          }
          iVar11 = iVar11 + 1;
          lVar10 = lVar10 + 0x10;
        } while (iVar11 < 0x1d);
        goto LAB_822395a8;
      }
    }
  }
LAB_822395b8:
  FUN_82efd934();
  return;
  while( true ) {
    iVar8 = iVar8 + 1;
    piVar12 = piVar12 + 0x34;
    if (0xe < iVar8) break;
LAB_822393f4:
    if (iVar7 == *piVar12) goto LAB_82239414;
  }
  iVar8 = -1;
LAB_82239414:
  piVar5[iVar11 * 0x1c + 0x1f] = iVar8;
  if (iVar8 < 0) {
    iVar7 = FUN_82239070(piVar5);
    piVar5[iVar11 * 0x1c + 0x1f] = iVar7;
  }
  piVar5[iVar11 * 0x1c + 0x1c] = (&DAT_82001330)[iVar11 * 9];
  (**(code **)(*(int *)*piVar5 + 4))((int *)*piVar5,piVar5[iVar11 * 0x1c + 0x1d]);
  lVar15 = uVar3 - 800;
  iVar7 = piVar5[iVar11 * 0x1c + 0x1c];
  lVar10 = uVar3 - 0x310;
  altv207_13(in_vs32,in_vs35);
  altv207_13(in_vs35,in_vs58);
  altv207_13(in_vs35,in_vs59);
  in_vs59 = altv207_13(in_vs35,in_vs52);
  iVar8 = (int)in_r0;
  puVar2 = (undefined4 *)(iVar8 + (int)lVar15 & 0xfffffff0);
  *puVar2 = in_register_000103e0;
  puVar2[1] = in_register_000103e4;
  puVar2[2] = in_register_000103e8;
  puVar2[3] = in_vr62;
  puVar2 = (undefined4 *)(iVar8 + (int)lVar10 & 0xfffffff0);
  *puVar2 = in_register_000103d0;
  puVar2[1] = in_register_000103d4;
  puVar2[2] = in_register_000103d8;
  puVar2[3] = in_vr61;
  puVar2 = (undefined4 *)((int)&local_300 + iVar8 & 0xfffffff0);
  *puVar2 = in_register_000103c0;
  puVar2[1] = in_register_000103c4;
  puVar2[2] = in_register_000103c8;
  puVar2[3] = in_vr60;
  puVar2 = (undefined4 *)((int)&local_2f0 + iVar8 & 0xfffffff0);
  *puVar2 = in_register_000103b0;
  puVar2[1] = in_register_000103b4;
  puVar2[2] = in_register_000103b8;
  puVar2[3] = in_vr59;
  if (iVar7 == 10) {
    iVar7 = piVar5[iVar11 * 0x1c + 0x1d];
    piVar12 = (int *)*piVar5;
    local_300 = *(undefined8 *)(piVar5 + piVar5[iVar11 * 0x1c + 0x1f] * 0x34 + 0x338);
    local_2f8 = *(undefined8 *)(piVar5 + piVar5[iVar11 * 0x1c + 0x1f] * 0x34 + 0x33a);
    if ((iVar7 < 0) || (piVar12[0x2f] <= iVar7)) {
      iVar7 = 0;
    }
    else {
      iVar7 = iVar7 * 0x50 + piVar12[0x2e];
    }
    iVar8 = (**(code **)(*piVar12 + 4))(piVar12,*(undefined4 *)(iVar7 + 0x30));
    lVar10 = *(longlong *)(iVar8 + 0x30);
    uVar19 = auVar18._12_4_;
    uVar22 = auVar18._8_4_;
    lVar15 = uVar3 - 0x2b0;
    local_330 = (undefined4)((ulonglong)lVar10 >> 0x20);
    local_328 = (undefined4)((ulonglong)*(undefined8 *)(iVar8 + 0x38) >> 0x20);
    iVar7 = (int)in_r0;
    puVar2 = (undefined4 *)((int)&local_2b0 + iVar7 & 0xfffffff0);
    *puVar2 = uVar19;
    puVar2[1] = uVar19;
    puVar2[2] = uVar19;
    puVar2[3] = uVar22;
    local_2a8 = local_328;
    uStack_32c = (undefined4)lVar10;
    local_2b0 = local_330;
    local_2ac = uStack_32c;
    altv207_13(in_vs32,in_vs38);
    puVar2 = (undefined4 *)(iVar7 + iVar8 & 0xfffffff0);
    *puVar2 = uVar19;
    puVar2[1] = uVar19;
    puVar2[2] = uVar19;
    puVar2[3] = uVar19;
    puVar2 = (undefined4 *)(iVar8 + 0x10U & 0xfffffff0);
    *puVar2 = uVar19;
    puVar2[1] = uVar19;
    puVar2[2] = uVar19;
    puVar2[3] = uVar22;
    puVar2 = (undefined4 *)(iVar8 + 0x20U & 0xfffffff0);
    *puVar2 = uVar19;
    puVar2[1] = uVar19;
    puVar2[2] = uVar19;
    puVar2[3] = uVar22;
    puVar2 = (undefined4 *)(iVar7 + iVar8 + 0x30 & 0xfffffff0);
    *puVar2 = in_register_00010360;
    puVar2[1] = in_register_00010364;
    puVar2[2] = in_register_00010368;
    puVar2[3] = in_vr54;
  }
  func_0x8279ed50(uVar3 - 800,piVar5 + iVar11 * 0x1c + 8,lVar10,lVar15);
  *(undefined8 *)(piVar5 + iVar11 * 0x1c + 4) = local_2f0;
  *(undefined8 *)(piVar5 + iVar11 * 0x1c + 6) = local_2e8;
LAB_822395a8:
  iVar6 = iVar6 + 1;
  iVar13 = iVar13 + 0x50;
  if (iVar1 <= iVar6) goto LAB_822395b8;
  goto LAB_82239334;
}

