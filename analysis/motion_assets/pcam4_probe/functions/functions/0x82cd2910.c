// rea decompile_all
// name: FUN_82cd2910
// address: 0x82cd2910
// body: available
// range: 0x82cd2910-0x82cd2d0f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f17ed084479d905892c20e2ccf421ca34ca8184ad59b4ac513f7d3b7085740f0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam4_probe/seeds.tsv (sha256 e6d2337e54b889657ccf4f53c3cd48b4f1cc0a7614952a5ac33df61b30c3fbd3: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cd2910(undefined8 param_1,float *param_2,undefined8 *param_3)

{
  bool bVar1;
  float fVar2;
  int iVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  longlong lVar6;
  float *pfVar7;
  float *pfVar8;
  int *piVar9;
  double dVar10;
  double dVar11;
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
  double dVar22;
  double dVar23;
  double dVar24;
  float local_f0 [4];
  undefined8 local_e0;
  undefined8 local_d8;
  undefined8 local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined8 local_b8;
  
  FUN_82efc8f8();
  iVar3 = FUN_82efd198();
  dVar10 = 0.0;
  pfVar7 = local_f0;
  local_f0[0] = 0.0;
  pfVar8 = (float *)(iVar3 + 0x88);
  local_f0[1] = 0.0;
  lVar6 = 2;
  param_2[0] = 0.0;
  param_2[1] = 0.0;
  param_2[2] = 0.0;
  param_2[3] = 1.0;
  *param_3 = 0;
  param_3[1] = 0x3f800000;
  local_d8 = 0x3f800000;
  dVar15 = 0.0;
  local_b8 = 0x3f800000;
  dVar17 = 0.0;
  local_c8 = 0x3f800000;
  local_e0 = 0;
  dVar14 = 0.0;
  local_c0 = 0;
  dVar19 = 0.0;
  local_d0 = 0;
  dVar18 = 0.0;
  dVar16 = 0.0;
  dVar20 = 0.0;
  dVar22 = 90.0;
  dVar24 = 0.01745329238474369;
  do {
    fVar2 = *(float *)(((int)pfVar8[-2] + 0x25) * 4 + iVar3);
    if ((DAT_8333a600 != 0) && (*(int *)(DAT_83574a08 + 0x2fc) != 0)) {
      fVar2 = *(float *)(iVar3 + 0x70) * fVar2;
    }
    uVar4 = (ulonglong)(uint)pfVar8[-2];
    uVar5 = uVar4 - 1;
    dVar23 = (double)*(float *)((int)((uVar4 + 0x3e & 0xffffffff) << 2) + iVar3);
    dVar13 = (double)*(float *)((int)((uVar4 + 0x2f & 0xffffffff) << 2) + iVar3);
    dVar21 = (double)*(float *)((int)((uVar4 + 0x34 & 0xffffffff) << 2) + iVar3);
    dVar12 = (double)*(float *)((int)((uVar4 + 0x39 & 0xffffffff) << 2) + iVar3);
    fVar2 = *(float *)((int)((uVar4 + 0x2a & 0xffffffff) << 2) + iVar3) * *(float *)(iVar3 + 0x90) *
            fVar2;
    dVar11 = (double)fVar2;
    *pfVar7 = fVar2;
    if ((uVar5 & 0xffffffff) < 4) {
      bVar1 = (int)uVar5 != 0;
      if (uVar4 == 2 && bVar1) {
        if (((double)*pfVar8 < dVar23) && (dVar18 < dVar11)) {
          func_0x827a47f8((double)(float)((double)(float)((double)*pfVar8 * dVar12) * dVar24));
          dVar18 = (double)FUN_82efdb78();
          dVar15 = (double)(float)dVar18;
          dVar18 = (double)func_0x827a47f8((double)(float)((double)*pfVar7 * dVar24));
          dVar15 = (double)(float)(dVar18 * dVar15);
          dVar18 = (double)FUN_82efdb78((double)(float)((double)((float)(dVar22 / dVar23) * *pfVar8)
                                                       * dVar24));
          dVar15 = -(double)(float)((double)(*(float *)(((int)pfVar8[-2] + 0x43) * 4 + iVar3) *
                                            (float)dVar18) * dVar15 - dVar15);
          dVar18 = dVar11;
        }
      }
      else if (uVar5 == 2 && bVar1) {
        if ((double)*pfVar8 < dVar23) {
          if (dVar20 < dVar11) {
            func_0x827a47f8((double)(float)((double)(float)((double)*pfVar8 * dVar13) * dVar24));
            dVar20 = (double)FUN_82efdb78();
            dVar19 = (double)(float)dVar20;
            dVar20 = (double)func_0x827a47f8((double)(float)((double)*pfVar7 * dVar24));
            dVar19 = (double)(float)(dVar20 * dVar19);
            dVar20 = (double)FUN_82efdb78((double)(float)((double)((float)(dVar22 / dVar23) *
                                                                  *pfVar8) * dVar24));
            dVar19 = -(double)(float)((double)(*(float *)(((int)pfVar8[-2] + 0x43) * 4 + iVar3) *
                                              (float)dVar20) * dVar19 - dVar19);
            dVar20 = dVar11;
          }
          dVar11 = (double)*pfVar7;
          if (dVar16 < dVar11) {
            func_0x827a47f8((double)(float)((double)(float)((double)*pfVar8 * dVar21) * dVar24));
            dVar16 = (double)FUN_82efdb78();
            dVar14 = (double)(float)dVar16;
            dVar16 = (double)func_0x827a47f8((double)(float)(dVar11 * dVar24));
            dVar14 = (double)(float)(dVar16 * dVar14);
            dVar16 = (double)FUN_82efdb78((double)(float)((double)((float)(dVar22 / dVar23) *
                                                                  *pfVar8) * dVar24));
            dVar14 = -(double)(float)((double)(*(float *)(((int)pfVar8[-2] + 0x43) * 4 + iVar3) *
                                              (float)dVar16) * dVar14 - dVar14);
            dVar16 = dVar11;
          }
        }
      }
      else if (bVar1) {
        if (((double)*pfVar8 < dVar23) && (dVar10 < dVar11)) {
          func_0x827a47f8((double)(float)((double)(float)((double)*pfVar8 * dVar12) * dVar24));
          dVar10 = (double)FUN_82efdb78();
          dVar17 = (double)(float)dVar10;
          dVar10 = (double)FUN_82efdb78((double)(float)((double)((float)(dVar22 / dVar23) * *pfVar8)
                                                       * dVar24));
          dVar17 = (double)(-(float)((double)(*(float *)(((int)pfVar8[-2] + 0x43) * 4 + iVar3) *
                                             (float)dVar10) * dVar17 - dVar17) * *pfVar7);
          dVar10 = dVar11;
        }
      }
      else if (((double)*pfVar8 < dVar23) && (dVar20 < dVar11)) {
        func_0x827a47f8((double)(float)((double)(float)((double)*pfVar8 * dVar13) * dVar24));
        dVar20 = (double)FUN_82efdb78();
        dVar19 = (double)(float)dVar20;
        dVar20 = (double)func_0x827a47f8((double)(float)((double)*pfVar7 * dVar24));
        dVar19 = (double)(float)(dVar20 * dVar19);
        dVar20 = (double)FUN_82efdb78((double)(float)((double)((float)(dVar22 / dVar23) * *pfVar8) *
                                                     dVar24));
        dVar19 = -(double)(float)((double)(*(float *)(((int)pfVar8[-2] + 0x43) * 4 + iVar3) *
                                          (float)dVar20) * dVar19 - dVar19);
        dVar20 = dVar11;
      }
    }
    lVar6 = lVar6 + -1;
    pfVar8 = pfVar8 + 1;
    pfVar7 = pfVar7 + 1;
  } while (lVar6 != 0);
  lVar6 = 0;
  piVar9 = (int *)(iVar3 + 0x80);
  *param_2 = (float)dVar19;
  param_2[1] = (float)dVar14;
  param_2[2] = (float)dVar15;
  *(undefined4 *)param_3 = local_c0._0_4_;
  *(undefined4 *)((int)param_3 + 4) = local_c0._4_4_;
  *(float *)(param_3 + 1) = (float)dVar17;
  do {
    if (*(float *)((*piVar9 + 0x3e) * 4 + iVar3) <= (float)piVar9[2]) {
      func_0x82cd0018(iVar3,lVar6);
    }
    lVar6 = lVar6 + 1;
    piVar9 = piVar9 + 1;
  } while ((int)lVar6 < 2);
  FUN_82efd1e4();
  return;
}

