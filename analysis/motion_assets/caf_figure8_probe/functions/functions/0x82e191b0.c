// rea decompile_all
// name: FUN_82e191b0
// address: 0x82e191b0
// body: available
// range: 0x82e191b0-0x82e195db inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e030205ca8bf05b3b2165026527ca4e3b532f6658af01391f3d8a50c7f3bae43
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure8_probe/seeds.tsv (sha256 ecec94384809c0c0f12adef07d90d593157025b786fcda21cf4906b7a349bbf5: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e191b0(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  float *pfVar8;
  int in_r0;
  int iVar11;
  int iVar12;
  undefined4 *puVar13;
  ulonglong uVar9;
  ulonglong uVar10;
  int *piVar14;
  longlong lVar15;
  undefined8 *puVar16;
  int *piVar17;
  undefined4 *puVar18;
  int iVar19;
  longlong lVar20;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs51 [16];
  undefined4 in_register_00010310;
  undefined4 in_register_00010314;
  undefined4 in_register_00010318;
  undefined4 in_vr49;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  undefined4 in_register_00010340;
  undefined4 in_register_00010344;
  undefined4 in_register_00010348;
  undefined4 in_vr52;
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 local_120 [8];
  undefined8 local_118;
  undefined1 local_110 [8];
  undefined8 local_108;
  undefined8 local_100;
  undefined4 local_f8;
  undefined4 uStack_f4;
  undefined1 local_f0 [8];
  undefined8 local_e8;
  undefined8 uStack_c8;
  undefined1 local_c0 [8];
  undefined8 local_b8;
  
  iVar11 = FUN_82efc8d8();
  if ((((param_3 & 0xffffffff) != 0) && (iVar12 = (int)param_2, -1 < iVar12)) && (iVar12 < 5)) {
    piVar14 = (int *)param_3;
    iVar2 = *piVar14;
    iVar3 = piVar14[1];
    iVar4 = piVar14[2];
    if ((param_4 & 0xffffffff) == 0) {
      param_4 = (ulonglong)*(uint *)(iVar11 + 0x38);
    }
    if (iVar4 == -1) {
      FUN_82e18db0(iVar11,param_2,param_3,0,param_4);
    }
    else if (((iVar12 < 5) && (-1 < iVar2)) &&
            ((iVar2 < 3 &&
             (piVar14 = *(int **)(*(int *)((int)((param_2 & 0xffffffff) << 2) + iVar11) + iVar2 * 4)
             , piVar14 != (int *)0x0)))) {
      iVar12 = func_0x82e16f48(iVar11,param_2,iVar3,iVar4,param_4,iVar2);
      if (iVar12 == 0) {
        iVar12 = *(int *)(iVar11 + 0x34);
        if ((iVar12 != 0) && (iVar5 = *(int *)(iVar12 + 0xbc4), iVar5 != 0)) {
          iVar6 = *(int *)(iVar5 + 0x28);
          iVar7 = *(int *)(iVar5 + 0x30);
          if ((iVar6 != 0) && (iVar19 = 0, 0 < iVar7)) {
            piVar17 = (int *)(iVar6 + 4);
            while (*piVar17 <= iVar3) {
              if (iVar3 == *piVar17) {
                if ((-1 < iVar19) && (iVar19 < iVar7)) {
                  iVar19 = iVar19 * 0x40;
                  iVar12 = *(int *)(iVar19 + iVar6) * 0x30 + *(int *)(iVar12 + 0xbb4) + 0xced0;
                  altv207_13(in_vs32,in_vs40);
                  puVar18 = (undefined4 *)(iVar19 + iVar6);
                  altv207_13(in_vs43,in_vs40);
                  local_108 = CONCAT44((*(float *)(iVar12 + 0x28) + *(float *)(iVar12 + 0x2c)) * 0.5
                                       ,0x3f800000);
                  altv207_13(in_vs32,in_vs35);
                  uVar1 = *(undefined4 *)(*(int *)(iVar5 + 0x2c) + iVar19 + 0x1c);
                  pfVar8 = (float *)((uint)(local_120 + in_r0) & 0xfffffff0);
                  *pfVar8 = in_register_000103f0 * in_register_000103d0;
                  pfVar8[1] = in_register_000103f4 * in_register_000103d4;
                  pfVar8[2] = in_register_000103f8 * in_register_000103d8;
                  pfVar8[3] = in_vr63 * in_vr61;
                  altv207_13(in_vs32,in_vs39);
                  pfVar8 = (float *)((uint)(local_120 + in_r0) & 0xfffffff0);
                  *pfVar8 = in_register_000103b0 + in_register_000103e0;
                  pfVar8[1] = in_register_000103b4 + in_register_000103e4;
                  pfVar8[2] = in_register_000103b8 + in_register_000103e8;
                  pfVar8[3] = in_vr59 + in_vr62;
                  local_118 = CONCAT44((int)((ulonglong)local_118 >> 0x20),uVar1);
                  altv207_13(in_vs32,in_vs36);
                  puVar13 = (undefined4 *)((int)&local_100 + in_r0 & 0xfffffff0);
                  *puVar13 = in_register_00010390;
                  puVar13[1] = in_register_00010394;
                  puVar13[2] = in_register_00010398;
                  puVar13[3] = in_vr57;
                  *(undefined8 *)(puVar18 + 4) = local_100;
                  *(ulonglong *)(puVar18 + 6) = CONCAT44(local_f8,uStack_f4);
                  goto LAB_82e19304;
                }
                break;
              }
              iVar19 = iVar19 + 1;
              piVar17 = piVar17 + 0x10;
              if (iVar7 <= iVar19) break;
            }
          }
        }
        puVar18 = (undefined4 *)0x0;
LAB_82e19304:
        puVar13 = (undefined4 *)FUN_82e18120(iVar11,1,iVar4,param_4);
        if ((puVar18 != (undefined4 *)0x0) && (puVar13 != (undefined4 *)0x0)) {
          uVar9 = func_0x827f04f8(*(undefined4 *)(*(int *)(iVar11 + 0x34) + 0xbb4),*puVar18);
          uVar10 = func_0x827f04f8(*(undefined4 *)((int)param_4 + 0xbb4),*puVar13);
          if (((uVar9 & 0xffffffff) != 0) && ((uVar10 & 0xffffffff) != 0)) {
            func_0x82e176b0(iVar11,param_2);
            puVar16 = &uStack_c8;
            lVar15 = param_3 + 8;
            lVar20 = 6;
            do {
              lVar15 = lVar15 + 8;
              puVar16 = puVar16 + 1;
              *puVar16 = *(undefined8 *)lVar15;
              lVar20 = lVar20 + -1;
            } while (lVar20 != 0);
            puVar16 = (undefined8 *)&local_f8;
            lVar15 = param_3 + 0x38;
            lVar20 = 6;
            do {
              lVar15 = lVar15 + 8;
              puVar16 = puVar16 + 1;
              *puVar16 = *(undefined8 *)lVar15;
              lVar20 = lVar20 + -1;
            } while (lVar20 != 0);
            local_108 = *(undefined8 *)(puVar18 + 6);
            altv207_13(in_vs32,in_vs42);
            altv207_13(in_vs32,in_vs43);
            altv207_13(in_vs32,in_vs38);
            pfVar8 = (float *)((int)&local_100 + in_r0 & 0xfffffff0);
            *pfVar8 = in_register_00010360 + in_register_00010380;
            pfVar8[1] = in_register_00010364 + in_register_00010384;
            pfVar8[2] = in_register_00010368 + in_register_00010388;
            pfVar8[3] = in_vr54 + in_vr56;
            altv207_13(in_vs32,in_vs35);
            puVar18 = (undefined4 *)((uint)(local_110 + in_r0) & 0xfffffff0);
            *puVar18 = in_register_00010340;
            puVar18[1] = in_register_00010344;
            puVar18[2] = in_register_00010348;
            puVar18[3] = in_vr52;
            local_118 = *(undefined8 *)(puVar13 + 6);
            altv207_13(in_vs32,in_vs51);
            pfVar8 = (float *)((int)&local_100 + in_r0 & 0xfffffff0);
            *pfVar8 = in_register_00010330 + in_register_00010370;
            pfVar8[1] = in_register_00010334 + in_register_00010374;
            pfVar8[2] = in_register_00010338 + in_register_00010378;
            pfVar8[3] = in_vr51 + in_vr55;
            uStack_f4 = local_118._4_4_;
            altv207_13(in_vs32,in_vs43);
            puVar13 = (undefined4 *)((uint)(local_120 + in_r0) & 0xfffffff0);
            *puVar13 = in_register_00010310;
            puVar13[1] = in_register_00010314;
            puVar13[2] = in_register_00010318;
            puVar13[3] = in_vr49;
            local_e8 = local_118;
            local_b8 = local_108;
            (**(code **)*piVar14)(piVar14,uVar9,uVar10,local_c0,local_f0,param_3 + 0x70);
            (**(code **)(*piVar14 + 0xc))(piVar14);
            *(int *)((int)((param_2 + 0x11 & 0xffffffff) << 2) + iVar11) = (int)param_4;
            *(int *)((int)((param_2 + 0xb & 0xffffffff) << 3) + iVar11) = iVar3;
            *(int *)((int)((param_2 & 0xffffffff) << 3) + iVar11 + 0x5c) = iVar4;
            *(int *)((int)((param_2 + 5 & 0xffffffff) << 2) + iVar11) = iVar2;
          }
        }
      }
      else if (piVar14[2] == 0) {
        func_0x82e184c0(iVar11);
        *(int *)((int)((param_2 + 5 & 0xffffffff) << 2) + iVar11) = iVar2;
      }
    }
  }
  return;
}

