// rea decompile_all
// name: FUN_82cd61e8
// address: 0x82cd61e8
// body: available
// range: 0x82cd61e8-0x82cd678b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f17ed084479d905892c20e2ccf421ca34ca8184ad59b4ac513f7d3b7085740f0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam4_probe/seeds.tsv (sha256 e6d2337e54b889657ccf4f53c3cd48b4f1cc0a7614952a5ac33df61b30c3fbd3: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cd61e8(undefined8 param_1,double param_2)

{
  float fVar1;
  int *piVar2;
  int iVar3;
  int iVar5;
  undefined8 uVar4;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  double dVar10;
  double dVar11;
  double extraout_f1;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  float local_140;
  float local_13c;
  float local_138;
  float local_134;
  undefined8 local_130;
  undefined8 local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined8 local_110;
  undefined8 local_108;
  undefined8 local_f8;
  float local_f0;
  float local_ec [3];
  float local_e0;
  float local_dc;
  float local_d0;
  float local_cc;
  float local_c0;
  float local_bc;
  float local_b0;
  float local_ac;
  
  FUN_82efc8fc();
  iVar5 = FUN_82efd198();
  if (DAT_8333a83c != 0) {
    *(float *)(iVar5 + 0x680) = (float)param_2;
    *(undefined4 *)(iVar5 + 0x67c) = 0;
    *(undefined4 *)(iVar5 + 0x678) = 0;
    FUN_82efd1e4();
    return;
  }
  dVar17 = 0.0;
  if ((((DAT_8333a840 == 0) && ((extraout_f1 == 0.0 || (*(float *)(iVar5 + 0x46c) == 0.0)))) ||
      (*(int *)(iVar5 + 0x254) == 0)) || (*(int *)(iVar5 + 0x374) != 0)) {
    *(undefined4 *)(iVar5 + 0x67c) = 0;
    *(undefined4 *)(iVar5 + 0x678) = 0;
    *(float *)(iVar5 + 0x680) = (float)param_2;
    FUN_82efd1e4();
    return;
  }
  local_f0 = 0.0;
  iVar3 = *(int *)(iVar5 + 800) * 0x10;
  dVar10 = 3.4028234663852886e+38;
  dVar18 = 1.1754943508222875e-38;
  dVar14 = (double)*(uint *)(iVar5 + 0x328);
  dVar16 = (double)*(uint *)(iVar5 + 0x324);
  dVar13 = extraout_f1;
  dVar12 = dVar10;
  FUN_82efca20(local_ec,0,0x4c);
  local_140 = (float)dVar17;
  FUN_82efca20(&local_13c,0,0x4c);
  iVar7 = 0;
  iVar8 = 0x17c;
  dVar21 = 1.0;
  dVar15 = 20.0;
  do {
    if (((-1 < iVar7) && (iVar7 < 10)) &&
       (piVar2 = *(int **)(iVar8 + DAT_83574a08), piVar2 != (int *)0x0)) {
      local_13c = (float)dVar17;
      local_140 = (float)((double)(float)piVar2[0xde] * dVar15);
      local_134 = (float)dVar21;
      local_138 = (float)dVar17;
      uVar4 = (**(code **)(*piVar2 + 8))(piVar2,piVar2[0x16b]);
      func_0x82286450(uVar4,&local_140,&local_140);
      iVar6 = (**(code **)(*piVar2 + 8))(piVar2,piVar2[0x176]);
      local_130 = *(undefined8 *)(iVar6 + 0x30);
      local_128 = *(undefined8 *)(iVar6 + 0x38);
      iVar6 = (**(code **)(*piVar2 + 8))(piVar2,piVar2[0x177]);
      local_120 = *(undefined8 *)(iVar6 + 0x30);
      local_118 = *(undefined8 *)(iVar6 + 0x38);
      iVar6 = (**(code **)(*piVar2 + 8))(piVar2,piVar2[0x170]);
      local_110 = *(undefined8 *)(iVar6 + 0x30);
      local_108 = *(undefined8 *)(iVar6 + 0x38);
      iVar6 = (**(code **)(*piVar2 + 8))(piVar2,piVar2[0x171]);
      local_f8 = *(undefined8 *)(iVar6 + 0x38);
      func_0x82745ea0(iVar5,&local_f0,&local_140,5,*(undefined4 *)(iVar5 + 0x324),
                      *(undefined4 *)(iVar5 + 0x328));
      dVar11 = (double)local_f0;
      if (dVar11 < dVar12) {
        dVar12 = dVar11;
      }
      if ((double)local_ec[0] < dVar10) {
        dVar10 = (double)local_ec[0];
      }
      if (dVar18 < dVar11) {
        dVar18 = dVar11;
      }
      dVar11 = (double)local_e0;
      if (dVar11 < dVar12) {
        dVar12 = dVar11;
      }
      if ((double)local_dc < dVar10) {
        dVar10 = (double)local_dc;
      }
      if (dVar18 < dVar11) {
        dVar18 = dVar11;
      }
      dVar11 = (double)local_d0;
      if (dVar11 < dVar12) {
        dVar12 = dVar11;
      }
      if ((double)local_cc < dVar10) {
        dVar10 = (double)local_cc;
      }
      if (dVar18 < dVar11) {
        dVar18 = dVar11;
      }
      dVar11 = (double)local_c0;
      if (dVar11 < dVar12) {
        dVar12 = dVar11;
      }
      if ((double)local_bc < dVar10) {
        dVar10 = (double)local_bc;
      }
      if (dVar18 < dVar11) {
        dVar18 = dVar11;
      }
      dVar11 = (double)local_b0;
      if (dVar11 < dVar12) {
        dVar12 = dVar11;
      }
      if ((double)local_ac < dVar10) {
        dVar10 = (double)local_ac;
      }
      if (dVar18 < dVar11) {
        dVar18 = dVar11;
      }
    }
    iVar8 = iVar8 + 4;
    iVar7 = iVar7 + 1;
  } while (iVar8 < 0x184);
  dVar11 = (double)(float)((double)*(float *)(&DAT_8333a844 + iVar3) * dVar16);
  uVar9 = 0;
  dVar19 = -1.0;
  dVar20 = 0.008726646192371845;
  dVar21 = dVar17;
  if (dVar11 < dVar12) {
    if ((double)(float)(dVar11 + dVar15) < dVar12) {
      *(undefined4 *)(iVar5 + 0x684) = 0xbf800000;
    }
    else {
      dVar12 = (double)*(float *)(iVar5 + 0x684);
      if ((dVar17 <= dVar12) && (uVar9 = 1, dVar17 < dVar12)) {
        dVar21 = dVar12;
      }
    }
  }
  else {
    uVar9 = 1;
    dVar11 = (double)(float)(dVar11 - dVar12);
    dVar12 = (double)FUN_82efdb78((double)(float)(dVar13 * 0.008726646192371845));
    fVar1 = (float)(dVar11 / (double)(float)((double)(float)((double)(float)dVar12 / dVar14) *
                                            dVar16));
    dVar12 = (double)fVar1;
    if (dVar17 < dVar12) {
      dVar21 = dVar12;
    }
    *(float *)(iVar5 + 0x684) = fVar1;
  }
  dVar12 = (double)(float)((double)*(float *)(&DAT_8333a848 + iVar3) * dVar14);
  if (dVar12 < dVar10) {
    if ((double)(float)(dVar12 + dVar15) < dVar10) {
      *(float *)(iVar5 + 0x688) = (float)dVar19;
    }
    else {
      dVar10 = (double)*(float *)(iVar5 + 0x688);
      if ((dVar17 <= dVar10) && (uVar9 = uVar9 | 2, dVar21 < dVar10)) {
        dVar21 = dVar10;
      }
    }
  }
  else {
    uVar9 = uVar9 | 2;
    dVar11 = (double)(float)(dVar12 - dVar10);
    dVar12 = (double)FUN_82efdb78((double)(float)(dVar13 * dVar20));
    dVar10 = (double)(float)(dVar11 / (double)(float)dVar12);
    if (dVar21 < dVar10) {
      dVar21 = dVar10;
    }
    *(float *)(iVar5 + 0x688) = (float)(dVar11 / (double)(float)dVar12);
  }
  dVar10 = (double)(float)((double)*(float *)(&DAT_8333a84c + iVar3) * dVar16);
  if (dVar18 < dVar10) {
    if (dVar18 < (double)(float)(dVar10 - dVar15)) {
      *(float *)(iVar5 + 0x68c) = (float)dVar19;
    }
    else {
      dVar13 = (double)*(float *)(iVar5 + 0x68c);
      if ((dVar17 <= dVar13) && (uVar9 = uVar9 | 4, dVar21 < dVar13)) {
        dVar21 = dVar13;
      }
    }
  }
  else {
    uVar9 = uVar9 | 4;
    dVar18 = (double)(float)(dVar18 - dVar10);
    dVar13 = (double)FUN_82efdb78((double)(float)(dVar13 * dVar20));
    fVar1 = (float)(dVar18 / (double)(float)((double)(float)((double)(float)dVar13 / dVar14) *
                                            dVar16));
    dVar13 = (double)fVar1;
    if (dVar21 < dVar13) {
      dVar21 = dVar13;
    }
    *(float *)(iVar5 + 0x68c) = fVar1;
  }
  if (uVar9 == 0) {
    uVar9 = 0xffffffff;
  }
  if (((uVar9 & 1) != 0) && (dVar17 < (double)*(float *)(&DAT_8333a864 + iVar3))) {
    dVar17 = (double)*(float *)(&DAT_8333a864 + iVar3);
  }
  if (((uVar9 & 2) != 0) && (dVar17 < (double)*(float *)(&DAT_8333a868 + iVar3))) {
    dVar17 = (double)*(float *)(&DAT_8333a868 + iVar3);
  }
  if (((uVar9 & 4) != 0) && (dVar17 < (double)*(float *)(&DAT_8333a86c + iVar3))) {
    dVar17 = (double)*(float *)(&DAT_8333a86c + iVar3);
  }
  dVar13 = (double)*(float *)(iVar5 + 0x67c);
  *(float *)(iVar5 + 0x678) = (float)dVar21;
  if (dVar21 <= dVar13) {
    if ((dVar13 <= dVar21) ||
       (*(float *)(iVar5 + 0x67c) = (float)(dVar13 - dVar17),
       dVar21 <= (double)(float)(dVar13 - dVar17))) goto LAB_82cd6770;
  }
  else {
    *(float *)(iVar5 + 0x67c) = (float)(dVar13 + dVar17);
    if ((double)(float)(dVar13 + dVar17) <= dVar21) goto LAB_82cd6770;
  }
  *(float *)(iVar5 + 0x67c) = (float)dVar21;
LAB_82cd6770:
  *(float *)(iVar5 + 0x680) = (float)((double)*(float *)(iVar5 + 0x67c) + param_2);
  FUN_82efd1e4();
  return;
}

