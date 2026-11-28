// rea decompile_all
// name: FUN_82e18db0
// address: 0x82e18db0
// body: available
// range: 0x82e18db0-0x82e191af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e030205ca8bf05b3b2165026527ca4e3b532f6658af01391f3d8a50c7f3bae43
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure8_probe/seeds.tsv (sha256 ecec94384809c0c0f12adef07d90d593157025b786fcda21cf4906b7a349bbf5: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82e18db0(undefined8 param_1,ulonglong param_2,longlong param_3,undefined8 param_4,
                      ulonglong param_5)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  float *pfVar7;
  undefined4 *puVar8;
  int in_r0;
  ulonglong uVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  ulonglong uVar12;
  int *piVar13;
  longlong lVar14;
  int *piVar16;
  longlong lVar15;
  int iVar17;
  int iVar18;
  int *piVar19;
  undefined4 *puVar20;
  longlong lVar21;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar22 [16];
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
  undefined1 local_100 [8];
  undefined8 local_f8;
  undefined1 local_f0 [8];
  undefined8 local_e8;
  undefined8 local_e0;
  undefined4 local_d8;
  undefined4 uStack_d4;
  undefined8 local_c8;
  undefined8 local_98;
  
  uVar11 = ZEXT48(&stack0x00000000);
  uVar9 = FUN_82efc8e8();
  piVar13 = (int *)param_3;
  iVar2 = *piVar13;
  iVar6 = (int)uVar9;
  if ((param_5 & 0xffffffff) == 0) {
    param_5 = (ulonglong)*(uint *)(iVar6 + 0x38);
  }
  if (((((int)param_2 < 0) || (4 < (int)param_2)) || (iVar2 < 0)) || (2 < iVar2)) {
    piVar19 = (int *)0x0;
  }
  else {
    piVar19 = *(int **)(*(int *)((int)((param_2 & 0xffffffff) << 2) + iVar6) + iVar2 * 4);
  }
  uVar10 = uVar9;
  if (((param_5 & 0xffffffff) != 0) && (piVar19 != (int *)0x0)) {
    uVar3 = *(uint *)(iVar6 + 0x34);
    uVar10 = (ulonglong)uVar3;
    if ((uVar10 != 0) && (iVar4 = *(int *)(uVar3 + 0xbc4), iVar4 != 0)) {
      iVar5 = *(int *)(iVar4 + 0x28);
      iVar18 = *(int *)(iVar4 + 0x30);
      if ((iVar5 != 0) && (iVar17 = 0, 0 < iVar18)) {
        piVar16 = (int *)(iVar5 + 4);
        while (*piVar16 <= piVar13[1]) {
          if (piVar13[1] == *piVar16) {
            if (iVar17 < 0) {
              return uVar10;
            }
            if (iVar18 <= iVar17) {
              return uVar10;
            }
            iVar17 = iVar17 * 0x40;
            iVar18 = *(int *)(iVar17 + iVar5) * 0x30 + *(int *)(uVar3 + 0xbb4) + 0xced0;
            altv207_13(in_vs32,in_vs40);
            puVar20 = (undefined4 *)(iVar17 + iVar5);
            auVar22 = altv207_13(in_vs43,in_vs40);
            local_e8 = CONCAT44((*(float *)(iVar18 + 0x28) + *(float *)(iVar18 + 0x2c)) * 0.5,
                                0x3f800000);
            altv207_13(in_vs32,auVar22);
            uVar1 = *(undefined4 *)(*(int *)(iVar4 + 0x2c) + iVar17 + 0x1c);
            pfVar7 = (float *)((uint)(local_100 + in_r0) & 0xfffffff0);
            *pfVar7 = in_register_000103f0 * in_register_000103d0;
            pfVar7[1] = in_register_000103f4 * in_register_000103d4;
            pfVar7[2] = in_register_000103f8 * in_register_000103d8;
            pfVar7[3] = in_vr63 * in_vr61;
            altv207_13(in_vs32,in_vs39);
            pfVar7 = (float *)((uint)(local_100 + in_r0) & 0xfffffff0);
            *pfVar7 = in_register_000103b0 + in_register_000103e0;
            pfVar7[1] = in_register_000103b4 + in_register_000103e4;
            pfVar7[2] = in_register_000103b8 + in_register_000103e8;
            pfVar7[3] = in_vr59 + in_vr62;
            local_f8 = CONCAT44(local_f8._0_4_,uVar1);
            altv207_13(in_vs32,in_vs35);
            puVar8 = (undefined4 *)((int)&local_e0 + in_r0 & 0xfffffff0);
            *puVar8 = in_register_00010390;
            puVar8[1] = in_register_00010394;
            puVar8[2] = in_register_00010398;
            puVar8[3] = in_vr57;
            *(undefined8 *)(puVar20 + 4) = local_e0;
            *(ulonglong *)(puVar20 + 6) = CONCAT44(local_d8,uStack_d4);
            if (puVar20 == (undefined4 *)0x0) {
              return uVar11 - 0x100;
            }
            uVar10 = FUN_82e18ca0(uVar9,puVar20,param_4,param_5,uVar11 - 0x100,0x10);
            if ((uVar10 & 0xffffffff) == 0) {
              return uVar10;
            }
            puVar8 = (undefined4 *)uVar10;
            uVar10 = func_0x82e16f48(uVar9,param_2,piVar13[1],puVar8[1],param_5,iVar2);
            if ((int)uVar10 != 0) {
              if (piVar19[2] != 0) {
                return uVar10;
              }
              uVar11 = func_0x82e184c0(uVar9);
              *(int *)((int)((param_2 + 5 & 0xffffffff) << 2) + iVar6) = iVar2;
              return uVar11;
            }
            uVar10 = func_0x827f04f8(*(undefined4 *)(*(int *)(iVar6 + 0x34) + 0xbb4),*puVar20);
            uVar12 = func_0x827f04f8(*(undefined4 *)((int)param_5 + 0xbb4),*puVar8);
            if ((uVar10 & 0xffffffff) == 0) {
              return uVar12;
            }
            if ((uVar12 & 0xffffffff) == 0) {
              return uVar12;
            }
            func_0x82e176b0(uVar9,param_2);
            lVar15 = uVar11 - 0xa8;
            lVar14 = param_3 + 8;
            lVar21 = 6;
            do {
              lVar14 = lVar14 + 8;
              lVar15 = lVar15 + 8;
              *(undefined8 *)lVar15 = *(undefined8 *)lVar14;
              lVar21 = lVar21 + -1;
            } while (lVar21 != 0);
            lVar15 = uVar11 - 0xd8;
            lVar14 = param_3 + 0x38;
            lVar21 = 6;
            do {
              lVar14 = lVar14 + 8;
              lVar15 = lVar15 + 8;
              *(undefined8 *)lVar15 = *(undefined8 *)lVar14;
              lVar21 = lVar21 + -1;
            } while (lVar21 != 0);
            local_e8 = *(undefined8 *)(puVar20 + 6);
            altv207_13(in_vs32,in_vs40);
            altv207_13(in_vs32,in_vs43);
            altv207_13(in_vs32,in_vs38);
            pfVar7 = (float *)((int)&local_e0 + in_r0 & 0xfffffff0);
            *pfVar7 = in_register_00010360 + in_register_00010380;
            pfVar7[1] = in_register_00010364 + in_register_00010384;
            pfVar7[2] = in_register_00010368 + in_register_00010388;
            pfVar7[3] = in_vr54 + in_vr56;
            auVar22 = altv207_13(in_vs32,in_vs35);
            puVar20 = (undefined4 *)((uint)(local_f0 + in_r0) & 0xfffffff0);
            *puVar20 = in_register_00010340;
            puVar20[1] = in_register_00010344;
            puVar20[2] = in_register_00010348;
            puVar20[3] = in_vr52;
            local_f8 = *(undefined8 *)(puVar8 + 6);
            altv207_13(in_vs32,in_vs36);
            pfVar7 = (float *)((int)&local_e0 + in_r0 & 0xfffffff0);
            *pfVar7 = in_register_00010330 + in_register_00010370;
            pfVar7[1] = in_register_00010334 + in_register_00010374;
            pfVar7[2] = in_register_00010338 + in_register_00010378;
            pfVar7[3] = in_vr51 + in_vr55;
            uStack_d4 = local_f8._4_4_;
            altv207_13(in_vs32,auVar22);
            puVar20 = (undefined4 *)((uint)(local_100 + in_r0) & 0xfffffff0);
            *puVar20 = in_register_00010310;
            puVar20[1] = in_register_00010314;
            puVar20[2] = in_register_00010318;
            puVar20[3] = in_vr49;
            local_c8 = local_f8;
            local_98 = local_e8;
            (**(code **)*piVar19)(piVar19,uVar10,uVar12,uVar11 - 0xa0,uVar11 - 0xd0,param_3 + 0x70);
            (**(code **)(*piVar19 + 0xc))(piVar19);
            uVar11 = (param_2 + 0xb & 0x1fffffff) << 3;
            *(int *)((int)((param_2 + 0x11 & 0xffffffff) << 2) + iVar6) = (int)param_5;
            *(int *)((int)uVar11 + iVar6) = piVar13[1];
            *(undefined4 *)((int)((param_2 & 0xffffffff) << 3) + iVar6 + 0x5c) = puVar8[1];
            *(int *)((int)((param_2 + 5 & 0xffffffff) << 2) + iVar6) = iVar2;
            return uVar11;
          }
          iVar17 = iVar17 + 1;
          piVar16 = piVar16 + 0x10;
          if (iVar18 <= iVar17) {
            return uVar10;
          }
        }
      }
    }
  }
  return uVar10;
}

