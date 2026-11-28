// rea decompile_all
// name: FUN_82d4f948
// address: 0x82d4f948
// body: available
// range: 0x82d4f948-0x82d4fc7f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 994a85c3fa77164c093267486bb7af61bb52cbfa66f84fcc97b6afa21728e0e1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure9_probe/seeds.tsv (sha256 d88fe49ddf4f7f0b98870f82aa8d96e80b86abbe1745e22b450116158502c622: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d4f948(undefined8 param_1,ulonglong param_2,undefined4 param_3)

{
  float *pfVar1;
  undefined8 in_r0;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined8 uVar6;
  uint uVar7;
  uint *puVar8;
  uint *puVar9;
  undefined4 *puVar10;
  uint *puVar11;
  float *pfVar12;
  longlong lVar13;
  ulonglong uVar14;
  longlong lVar15;
  ulonglong uVar16;
  double dVar17;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs41 [16];
  undefined1 auVar18 [16];
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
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
  undefined1 auStack_100 [64];
  uint local_c0 [48];
  
  iVar2 = FUN_82efc8fc();
  if (((*(int *)(iVar2 + 0xbc4) == 0) && ((param_2 & 0xffffffff) != 0)) &&
     (puVar9 = *(uint **)((int)param_2 + 0x244), puVar9 != (uint *)0x0)) {
    lVar13 = 0;
    iVar4 = 0;
    do {
      uVar3 = func_0x82754e18(*(undefined4 *)((int)&PTR_s_Ragdoll_Bip_83333f18 + iVar4));
      iVar5 = (int)in_r0;
      *(undefined4 *)((int)local_c0 + iVar4) = uVar3;
      iVar4 = iVar4 + 4;
    } while (iVar4 < 0x6c);
    uVar7 = *puVar9;
    uVar14 = (ulonglong)uVar7;
    lVar15 = ((ulonglong)uVar7 & 0x3ffffff) << 6;
    if (0x3ffffff < uVar14) {
      lVar15 = -1;
    }
    iVar4 = func_0x8279d3b0();
    if (iVar4 == 0) {
      iVar4 = func_0x8279dd90((lVar15 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar4 = func_0x8279cf88(lVar15);
    }
    if (iVar4 == 0) {
      iVar4 = 0;
    }
    else if (-1 < (longlong)(uVar14 - 1)) {
      puVar10 = (undefined4 *)(iVar4 + -0x14);
      uVar16 = uVar14;
      do {
        puVar10[0xd] = 0;
        puVar10[0xe] = 0;
        puVar10[0xf] = 0;
        puVar10 = puVar10 + 0x10;
        *puVar10 = 0x3f800000;
        uVar16 = uVar16 - 1;
      } while (uVar16 != 0);
    }
    if (0 < (int)uVar7) {
      puVar11 = (uint *)(iVar4 + 4);
      puVar9 = puVar9 + 5;
      do {
        uVar7 = 0;
        puVar8 = local_c0;
        puVar11[-1] = puVar9[-1];
        *puVar11 = *puVar9;
        puVar11[1] = puVar9[1];
        puVar11[2] = puVar9[2];
        *(undefined8 *)(puVar11 + 3) = *(undefined8 *)(puVar9 + 3);
        *(undefined8 *)(puVar11 + 5) = *(undefined8 *)(puVar9 + 5);
        *(undefined8 *)(puVar11 + 7) = *(undefined8 *)(puVar9 + 7);
        *(undefined8 *)(puVar11 + 9) = *(undefined8 *)(puVar9 + 9);
        *(undefined8 *)(puVar11 + 0xb) = *(undefined8 *)(puVar9 + 0xb);
        uVar6 = *(undefined8 *)(puVar9 + 0xd);
        puVar11[6] = 0x3f800000;
        *(undefined8 *)(puVar11 + 0xd) = uVar6;
        do {
          if (puVar11[-1] == *puVar8) goto LAB_82d4fad8;
          uVar7 = uVar7 + 1;
          puVar8 = puVar8 + 1;
        } while ((int)uVar7 < 0x1b);
        uVar7 = 0xffffffff;
LAB_82d4fad8:
        puVar11[-1] = uVar7;
        if (-1 < (int)uVar7) {
          lVar13 = lVar13 + 1;
          puVar11 = puVar11 + 0x10;
        }
        uVar14 = uVar14 - 1;
        puVar9 = puVar9 + 0x10;
      } while (uVar14 != 0);
      if (0 < (int)lVar13) {
        dVar17 = (double)(*(float *)(iVar2 + 0x120) * 0.01);
        func_0x8279e318(0xbff921fb60000000,auStack_100);
        if (0 < (int)lVar13) {
          pfVar12 = (float *)(iVar4 + 0x10);
          lVar15 = lVar13;
          do {
            auVar18 = altv207_13(in_vs32,in_vs41);
            altv207_13(in_vs32,in_vs39);
            lVar15 = lVar15 + -1;
            altv207_13(in_vs32,in_vs37);
            altv207_13(in_vs32,in_vs36);
            altv207_13(in_vs32,auVar18);
            pfVar1 = (float *)(iVar5 + (int)pfVar12 & 0xfffffff0);
            *pfVar1 = in_register_000103f0 * in_register_000103f0 +
                      in_register_000103f4 * in_register_000103d0 +
                      in_register_000103f8 * in_register_000103e0 + in_vr63 * in_register_000103c0;
            pfVar1[1] = in_register_000103f0 * in_register_000103f4 +
                        in_register_000103f4 * in_register_000103d4 +
                        in_register_000103f8 * in_register_000103e4 + in_vr63 * in_register_000103c4
            ;
            pfVar1[2] = in_register_000103f0 * in_register_000103f8 +
                        in_register_000103f4 * in_register_000103d8 +
                        in_register_000103f8 * in_register_000103e8 + in_vr63 * in_register_000103c8
            ;
            pfVar1[3] = in_register_000103f0 * in_vr63 + in_register_000103f4 * in_vr61 +
                        in_register_000103f8 * in_vr62 + in_vr63 * in_vr60;
            pfVar12[1] = (float)(dVar17 * (double)pfVar12[1]);
            *pfVar12 = (float)((double)*pfVar12 * dVar17);
            pfVar12[2] = (float)((double)pfVar12[2] * dVar17);
            pfVar12 = pfVar12 + 0x10;
          } while (lVar15 != 0);
        }
        iVar5 = func_0x8279d3b0();
        if (iVar5 == 0) {
          iVar5 = func_0x8279dd90(8,1);
        }
        else {
          iVar5 = func_0x8279cf88(0x80);
        }
        if (iVar5 == 0) {
          iVar5 = 0;
        }
        else {
          iVar5 = func_0x82e17370();
        }
        func_0x82e17420(iVar5);
        *(int *)(iVar5 + 0x34) = iVar2;
        *(undefined4 *)(iVar5 + 0x38) = param_3;
        *(int *)(iVar5 + 0x3c) = iVar2;
        *(undefined4 *)(iVar5 + 0x40) = param_3;
        func_0x82e18be0(iVar5,iVar4,lVar13);
        *(int *)(iVar2 + 0xbc4) = iVar5;
        return;
      }
    }
    if (iVar4 != 0) {
      func_0x8279dfd0(iVar4,2);
    }
  }
  return;
}

