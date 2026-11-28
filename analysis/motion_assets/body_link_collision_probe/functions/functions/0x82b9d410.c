// rea decompile_all
// name: FUN_82b9d410
// address: 0x82b9d410
// body: available
// range: 0x82b9d410-0x82b9e05f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82b9d410(undefined8 param_1,ulonglong param_2,int param_3)

{
  float fVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  short sVar4;
  ushort uVar5;
  int *piVar6;
  float fVar7;
  float *pfVar8;
  undefined4 *puVar9;
  bool bVar10;
  int iVar11;
  undefined4 uVar12;
  int in_r0;
  ulonglong uVar13;
  ulonglong uVar14;
  int iVar18;
  int iVar19;
  int iVar20;
  undefined8 uVar15;
  longlong lVar16;
  undefined8 uVar17;
  int iVar21;
  ulonglong uVar22;
  ulonglong uVar23;
  ulonglong uVar24;
  longlong lVar25;
  longlong lVar26;
  ulonglong uVar27;
  int iVar28;
  undefined4 uVar29;
  int iVar30;
  int iVar31;
  ulonglong uVar32;
  code *pcVar33;
  double dVar34;
  double dVar35;
  double dVar36;
  double dVar37;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar38 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar39 [16];
  undefined1 in_vs52 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
  undefined1 auVar40 [16];
  undefined1 auVar41 [16];
  float in_register_00010210;
  float in_register_00010214;
  float in_register_00010218;
  float in_vr33;
  float in_register_00010230;
  float in_register_00010234;
  float in_register_00010238;
  float in_vr35;
  float in_register_00010250;
  float in_register_00010254;
  float in_register_00010258;
  float in_vr37;
  float in_register_00010270;
  undefined4 in_register_00010280;
  undefined4 in_register_00010284;
  undefined4 in_register_00010288;
  undefined4 in_vr40;
  float in_register_000102a0;
  float in_register_000102a4;
  float in_register_000102a8;
  float in_vr42;
  float in_register_000102b0;
  float in_register_000102b4;
  float in_register_000102b8;
  float in_vr43;
  float in_register_000102c0;
  float in_register_000102c4;
  float in_register_000102c8;
  float in_vr44;
  float in_register_000102e0;
  float in_register_000102e4;
  float in_register_000102e8;
  float in_vr46;
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  float in_vr47;
  undefined4 in_register_00010300;
  undefined4 in_register_00010304;
  undefined4 in_register_00010308;
  undefined4 in_vr48;
  float in_register_00010310;
  float in_register_00010320;
  float in_register_00010324;
  float in_register_00010328;
  float in_vr50;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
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
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  float local_130 [2];
  undefined8 local_128;
  longlong local_120;
  undefined8 local_118;
  longlong local_110;
  undefined8 local_108;
  undefined8 local_f8;
  float local_f0;
  longlong local_e0;
  undefined8 local_d8;
  
  uVar13 = ZEXT48(&stack0x00000000);
  FUN_82efc8e4();
  uVar14 = FUN_82efd1b8();
  if (DAT_8333a0ec != 0) {
    iVar31 = (int)param_2;
    iVar11 = (int)uVar14;
    iVar28 = iVar31 * 0x60 + iVar11;
    dVar34 = 1.0;
    dVar36 = (double)*(float *)(iVar28 + 0x3f8c);
    dVar35 = (double)(float)((double)(1.0 - *(float *)(iVar28 + 0x3f90)) * dVar36);
    if ((*(int *)(iVar28 + 0x3f74) != -1) && (dVar37 = 0.0, 0.0 < dVar35)) {
      iVar21 = *(int *)(iVar11 + 0xbf4);
      if (iVar31 == 1) {
        iVar31 = *(int *)(iVar21 + 0x1ac);
        iVar30 = *(int *)(iVar21 + 0x1a4);
        uVar29 = *(undefined4 *)(iVar21 + 0x19c);
      }
      else if (iVar31 == 2) {
        iVar31 = *(int *)(iVar21 + 0x180);
        iVar30 = *(int *)(iVar21 + 0x178);
        uVar29 = *(undefined4 *)(iVar21 + 0x170);
      }
      else if (iVar31 == 3) {
        iVar31 = *(int *)(iVar21 + 0x184);
        iVar30 = *(int *)(iVar21 + 0x17c);
        uVar29 = *(undefined4 *)(iVar21 + 0x174);
      }
      else {
        iVar31 = *(int *)(iVar21 + 0x1a8);
        iVar30 = *(int *)(iVar21 + 0x1a0);
        uVar29 = *(undefined4 *)(iVar21 + 0x198);
      }
      iVar18 = func_0x82b97d40(*(undefined4 *)(iVar11 + 0xbf4),uVar14,iVar31);
      iVar19 = func_0x82b97d40(*(undefined4 *)(iVar11 + 0xbf4),uVar14,iVar30);
      iVar20 = func_0x82b97d40(*(undefined4 *)(iVar11 + 0xbf4),uVar14,uVar29);
      iVar21 = *(int *)(iVar11 + 0x7244);
      if (((*(char *)(iVar18 * 2 + iVar21) == '\0') && (*(char *)(iVar19 * 2 + iVar21) == '\0')) &&
         (*(char *)(iVar20 * 2 + iVar21) == '\0')) {
        if (param_3 == 0) {
          FUN_82efd204();
          return;
        }
      }
      else if (param_3 != 0) goto LAB_82b9e050;
      if (dVar37 < dVar36) {
        iVar21 = *(int *)(iVar28 + 0x3f78);
        if ((iVar21 < 0) || (9 < iVar21)) {
          uVar32 = 0;
        }
        else {
          uVar32 = (ulonglong)*(uint *)((iVar21 + 0x5f) * 4 + DAT_83574a08);
        }
        local_f0 = (float)(dVar36 * dVar35);
        if ((uVar14 == 0xffffffffffffa9c2) ||
           ((*(short *)(iVar11 + 0x5640) != 6 && (*(short *)(iVar11 + 0x5640) != 7)))) {
          bVar10 = false;
        }
        else {
          bVar10 = true;
        }
        local_d8 = CONCAT44((float)dVar37,(float)dVar34);
        if (uVar32 != 0) {
          iVar21 = (int)uVar32;
          if (*(int *)(iVar28 + 0x3f74) == 0) {
            if ((bVar10) || (*(int *)(iVar28 + 0x3f70) == 0x10)) {
              iVar18 = *(int *)(*(int *)(iVar11 + 0x6ee4) +
                                (int)((param_2 + (param_2 & 0x7fffffff) * 2 & 0xffffffff) << 3) +
                               0x2d8);
              iVar19 = func_0x82b97d40(*(undefined4 *)(iVar11 + 0xbf4),uVar14,iVar31);
              uVar2 = *(undefined2 *)(*(int *)(*(int *)(iVar11 + 0xbb0) + 0x140) + iVar19 * 2);
              uVar3 = *(undefined2 *)(*(int *)(*(int *)(iVar21 + 0xbb0) + 0x140) + iVar18 * 2);
              uVar15 = func_0x8228dea8(*(undefined4 *)(iVar21 + 0xbf4),uVar32,iVar18);
              iVar18 = (**(code **)(**(int **)(iVar21 + 0x6eac) + 8))
                                 (*(int **)(iVar21 + 0x6eac),uVar3);
              local_f8 = *(undefined8 *)(iVar18 + 0x38);
              iVar18 = (**(code **)(**(int **)(iVar11 + 0x6eac) + 8))
                                 (*(int **)(iVar11 + 0x6eac),uVar2);
              local_118 = *(longlong *)(iVar18 + 0x38);
              lVar26 = uVar13 - 0x110;
              iVar18 = *(int *)(iVar21 + 0x590);
              piVar6 = *(int **)(iVar21 + 0x6eac);
              local_108._4_4_ = (undefined4)local_118;
              altv207_13(in_vs32,in_vs41);
              iVar19 = *(int *)(*(int *)(iVar21 + 0xbb0) + 0x140);
              altv207_13(in_vs32,in_vs38);
              lVar25 = uVar13 - 0x110;
              pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
              *pfVar8 = in_register_000103a0 - in_register_000103b0;
              pfVar8[1] = in_register_000103a4 - in_register_000103b4;
              pfVar8[2] = in_register_000103a8 - in_register_000103b8;
              pfVar8[3] = in_vr58 - in_vr59;
              sVar4 = *(short *)(iVar18 * 2 + iVar19);
              local_128._4_4_ = local_108._4_4_;
              iVar18 = *piVar6;
              altv207_13(in_vs32,in_vs52);
              lVar16 = uVar13 - 0x120;
              pfVar8 = (float *)(in_r0 + (int)lVar26 & 0xfffffff0);
              *pfVar8 = in_register_00010380;
              pfVar8[1] = in_register_00010384;
              pfVar8[2] = in_register_00010388;
              pfVar8[3] = in_vr56;
              uVar22 = (ulonglong)sVar4;
              pcVar33 = *(code **)(iVar18 + 8);
              *(undefined8 *)lVar16 = *(undefined8 *)lVar25;
              local_108 = local_118;
            }
            else {
              uVar15 = func_0x8228dea8(*(undefined4 *)(iVar21 + 0xbf4),uVar32,
                                       *(undefined4 *)(iVar28 + 0x3f7c));
              iVar18 = (**(code **)(**(int **)(iVar21 + 0xbf4) + 8))
                                 (*(int **)(iVar21 + 0xbf4),uVar15);
              local_f8 = *(undefined8 *)(iVar18 + 0x38);
              lVar16 = (**(code **)(**(int **)(iVar11 + 0xbf4) + 8))
                                 (*(int **)(iVar11 + 0xbf4),iVar31,*(undefined8 *)(iVar18 + 0x30),
                                  iVar18 + 0x30);
              local_118 = *(longlong *)((int)lVar16 + 0x38);
              lVar26 = uVar13 - 0x120;
              lVar25 = uVar13 - 0x120;
              piVar6 = *(int **)(iVar21 + 0xbf4);
              altv207_13(in_vs32,in_vs39);
              altv207_13(in_vs32,in_vs37);
              iVar18 = *piVar6;
              in_register_000103d0 = in_register_000103e0 - in_register_000103f0;
              in_register_000103d4 = in_register_000103e4 - in_register_000103f4;
              in_register_000103d8 = in_register_000103e8 - in_register_000103f8;
              pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
              *pfVar8 = in_register_000103d0;
              pfVar8[1] = in_register_000103d4;
              pfVar8[2] = in_register_000103d8;
              pfVar8[3] = in_vr62 - in_vr63;
              lVar16 = lVar16 + 0x30;
              local_128._4_4_ = local_118._4_4_;
              uVar22 = (ulonglong)(uint)piVar6[0x54];
              altv207_13(in_vs32,in_vs59);
              puVar9 = (undefined4 *)(in_r0 + (int)lVar25 & 0xfffffff0);
              *puVar9 = in_register_000103c0;
              puVar9[1] = in_register_000103c4;
              puVar9[2] = in_register_000103c8;
              puVar9[3] = in_vr60;
              pcVar33 = *(code **)(iVar18 + 8);
            }
            uVar17 = (*pcVar33)(piVar6,uVar22,lVar16,lVar25,lVar26);
            func_0x8279e918(uVar13 - 0xd0,uVar17);
            func_0x82254bb0(uVar13 - 0xd0,uVar13 - 0x120,uVar13 - 0x120);
            if ((*(int *)(iVar11 + 0x6c38) == 0) && (uVar32 != (uVar14 & 0xffffffff))) {
              local_118 = *(longlong *)(iVar28 + 0x3fa8);
            }
            else {
              *(longlong *)(iVar28 + 0x3fa0) = local_120;
              *(longlong *)(iVar28 + 0x3fa8) = local_118;
            }
            piVar6 = *(int **)(iVar21 + 0xbf4);
            uVar17 = (**(code **)(*piVar6 + 8))(piVar6,piVar6[0x54]);
            func_0x82254bb0(uVar17,uVar13 - 0x120,uVar13 - 0x120);
            iVar21 = (**(code **)(**(int **)(iVar21 + 0xbf4) + 8))(*(int **)(iVar21 + 0xbf4),uVar15)
            ;
            local_e0 = *(longlong *)(iVar21 + 0x30);
            local_d8 = *(longlong *)(iVar21 + 0x38);
            altv207_13(in_vs32,in_vs38);
            altv207_13(in_vs32,in_vs36);
            pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
            *pfVar8 = in_register_00010360 + in_register_00010370;
            pfVar8[1] = in_register_00010364 + in_register_00010374;
            pfVar8[2] = in_register_00010368 + in_register_00010378;
            pfVar8[3] = in_vr54 + in_vr55;
            local_128 = (ulonglong)local_128._0_4_ << 0x20;
            altv207_13(in_vs32,in_vs40);
            pfVar8 = (float *)((int)&local_110 + in_r0 & 0xfffffff0);
            *pfVar8 = in_register_00010340;
            pfVar8[1] = in_register_00010344;
            pfVar8[2] = in_register_00010348;
            pfVar8[3] = in_vr52;
          }
          else {
            if (*(int *)(iVar28 + 0x3f74) != 1) goto LAB_82b9e050;
            iVar18 = func_0x82bfe1c8(*(undefined4 *)(iVar21 + 0x7220),
                                     *(undefined4 *)(iVar28 + 0x3f7c),0);
            if (iVar18 != 0) {
              uVar15 = func_0x8228dea8(*(undefined4 *)(iVar21 + 0xbf4),uVar32,
                                       *(undefined4 *)(iVar18 + 4));
              uVar15 = (**(code **)(**(int **)(iVar21 + 0xbf4) + 8))
                                 (*(int **)(iVar21 + 0xbf4),uVar15);
              func_0x82286450(uVar15,uVar13 - 0x130,iVar18 + 0x10);
              if ((bVar10) || (*(int *)(iVar28 + 0x3f70) == 0x10)) {
                uVar2 = *(undefined2 *)
                         (*(int *)(*(int *)(iVar21 + 0xbb0) + 0x140) + *(int *)(iVar18 + 4) * 2);
                iVar19 = func_0x82b97d40(*(undefined4 *)(iVar11 + 0xbf4),uVar14,iVar31);
                uVar3 = *(undefined2 *)(*(int *)(*(int *)(iVar11 + 0xbb0) + 0x140) + iVar19 * 2);
                uVar15 = (**(code **)(**(int **)(iVar21 + 0x6eac) + 8))
                                   (*(int **)(iVar21 + 0x6eac),uVar2);
                func_0x82286450(uVar15,uVar13 - 0x100,iVar18 + 0x10);
                lVar16 = (**(code **)(**(int **)(iVar11 + 0x6eac) + 8))
                                   (*(int **)(iVar11 + 0x6eac),uVar3);
                lVar25 = *(longlong *)((int)lVar16 + 0x38);
                local_110 = *(longlong *)((int)lVar16 + 0x30);
                uVar24 = ZEXT48(*(int **)(iVar21 + 0x6eac));
                altv207_13(in_vs32,in_vs43);
                uVar22 = uVar13 - 0x120;
                pcVar33 = *(code **)(**(int **)(iVar21 + 0x6eac) + 8);
                uVar5 = *(ushort *)
                         (*(int *)(iVar21 + 0x590) * 2 + *(int *)(*(int *)(iVar21 + 0xbb0) + 0x140))
                ;
                uVar27 = (ulonglong)uVar5;
                altv207_13(in_vs32,in_vs39);
                lVar16 = lVar16 + 0x30;
                uVar23 = (ulonglong)(short)uVar5;
                pfVar8 = (float *)((int)&local_120 + in_r0 & 0xfffffff0);
                *pfVar8 = in_register_000102e0 - in_register_000102f0;
                pfVar8[1] = in_register_000102e4 - in_register_000102f4;
                pfVar8[2] = in_register_000102e8 - in_register_000102f8;
                pfVar8[3] = in_vr46 - in_vr47;
                in_vs44 = altv207_13(in_vs32,in_vs43);
                pfVar8 = (float *)((int)&local_110 + in_r0 & 0xfffffff0);
                *pfVar8 = in_register_000102c0;
                pfVar8[1] = in_register_000102c4;
                pfVar8[2] = in_register_000102c8;
                pfVar8[3] = in_vr44;
                *(longlong *)uVar22 = local_110;
                local_108 = lVar25;
              }
              else {
                local_f8 = local_128;
                iVar18 = (**(code **)(**(int **)(iVar11 + 0xbf4) + 8))
                                   (*(int **)(iVar11 + 0xbf4),iVar31);
                lVar16 = *(longlong *)(iVar18 + 0x30);
                local_108 = *(longlong *)(iVar18 + 0x38);
                piVar6 = *(int **)(iVar21 + 0xbf4);
                uVar24 = ZEXT48(piVar6);
                uVar27 = uVar13 - 0x100;
                lVar25 = uVar13 - 0x120;
                altv207_13(in_vs32,in_vs42);
                altv207_13(in_vs32,in_vs40);
                iVar18 = *piVar6;
                in_register_00010310 = in_register_00010320 - in_register_00010330;
                pfVar8 = (float *)(in_r0 + (int)lVar25 & 0xfffffff0);
                *pfVar8 = in_register_00010310;
                pfVar8[1] = in_register_00010324 - in_register_00010334;
                pfVar8[2] = in_register_00010328 - in_register_00010338;
                pfVar8[3] = in_vr50 - in_vr51;
                pcVar33 = *(code **)(iVar18 + 8);
                uVar23 = (ulonglong)(uint)piVar6[0x54];
                altv207_13(in_vs32,in_vs60);
                puVar9 = (undefined4 *)((int)&local_110 + in_r0 & 0xfffffff0);
                *puVar9 = in_register_00010300;
                puVar9[1] = in_register_00010304;
                puVar9[2] = in_register_00010308;
                puVar9[3] = in_vr48;
                uVar22 = uVar24;
                local_120 = lVar16;
                local_110 = lVar16;
              }
              local_118 = local_108;
              uVar15 = (*pcVar33)(uVar24,uVar23,uVar22,lVar25,lVar16,uVar27);
              func_0x8279e918(uVar13 - 0xd0,uVar15);
              func_0x82254bb0(uVar13 - 0xd0,uVar13 - 0x120,uVar13 - 0x120);
              if ((*(int *)(iVar11 + 0x6c38) == 0) && (uVar32 != (uVar14 & 0xffffffff))) {
                local_118 = *(longlong *)(iVar28 + 0x3fa8);
              }
              else {
                *(longlong *)(iVar28 + 0x3fa0) = local_120;
                *(longlong *)(iVar28 + 0x3fa8) = local_118;
              }
              piVar6 = *(int **)(iVar21 + 0xbf4);
              uVar15 = (**(code **)(*piVar6 + 8))(piVar6,piVar6[0x54]);
              func_0x82254bb0(uVar15,uVar13 - 0x120,uVar13 - 0x120);
              in_vs43 = altv207_13(in_vs32,in_vs40);
              in_vs42 = altv207_13(in_vs32,in_vs41);
              pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
              *pfVar8 = in_register_000102b0 + in_register_000102a0;
              pfVar8[1] = in_register_000102b4 + in_register_000102a4;
              pfVar8[2] = in_register_000102b8 + in_register_000102a8;
              pfVar8[3] = in_vr43 + in_vr42;
              local_128 = (ulonglong)local_128._0_4_ << 0x20;
              in_vs40 = altv207_13(in_vs32,in_vs38);
              puVar9 = (undefined4 *)((int)&local_110 + in_r0 & 0xfffffff0);
              *puVar9 = in_register_00010280;
              puVar9[1] = in_register_00010284;
              puVar9[2] = in_register_00010288;
              puVar9[3] = in_vr40;
              local_e0 = local_110;
              local_d8 = local_108;
            }
          }
          if (*(int *)(iVar28 + 0x3f88) != 0) {
            iVar21 = (int)((param_2 + 0xaa + (param_2 + 0xaa & 0x7fffffff) * 2 & 0xffffffff) << 5);
            if (*(int *)(iVar21 + iVar11) != 0) {
              uVar15 = *(undefined8 *)(iVar28 + 0x3fb8);
              altv207_13(in_vs32,in_vs38);
              in_vs39 = altv300_21(in_vs32,in_vs35);
              in_vs37 = altv207_13(in_vs32,in_vs39);
              pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
              *pfVar8 = in_register_00010250 - in_register_000103f0;
              pfVar8[1] = in_register_00010254 - in_register_000103f4;
              pfVar8[2] = in_register_00010258 - in_register_000103f8;
              pfVar8[3] = in_vr37 - in_vr63;
              in_vs35 = altv207_13(in_vs32,in_vs42);
              pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
              *pfVar8 = in_register_00010230 * in_register_00010270;
              pfVar8[1] = in_register_00010234 * in_register_00010270;
              pfVar8[2] = in_register_00010238 * in_register_00010270;
              pfVar8[3] = in_vr35 * in_register_00010270;
              altv207_13(in_vs32,in_vs40);
              pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
              *pfVar8 = in_register_000103f0 + in_register_00010210;
              pfVar8[1] = in_register_000103f4 + in_register_00010214;
              pfVar8[2] = in_register_000103f8 + in_register_00010218;
              pfVar8[3] = in_vr63 + in_vr33;
              local_128._0_4_ = (uint)((ulonglong)uVar15 >> 0x20);
              altv207_13(in_vs32,in_vs37);
              pfVar8 = (float *)((int)&local_e0 + in_r0 & 0xfffffff0);
              *pfVar8 = in_register_000103f0;
              pfVar8[1] = in_register_000103f4;
              pfVar8[2] = in_register_000103f8;
              pfVar8[3] = in_vr63;
            }
            *(undefined4 *)(iVar21 + iVar11) = 1;
            *(longlong *)(iVar28 + 0x3fb0) = local_e0;
            *(longlong *)(iVar28 + 0x3fb8) = local_d8;
          }
          piVar6 = *(int **)(iVar11 + 0xbf4);
          altv207_13(in_vs32,in_vs39);
          altv300_21(in_vs32,in_vs38);
          auVar40 = altv207_13(in_vs32,in_vs40);
          local_f8._4_4_ = (undefined4)*(undefined8 *)(piVar6[0x2d] + iVar31 * 0x40 + 0x38);
          pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
          *pfVar8 = in_register_000103e0 - in_register_000103f0;
          pfVar8[1] = in_register_000103e4 - in_register_000103f4;
          pfVar8[2] = in_register_000103e8 - in_register_000103f8;
          pfVar8[3] = in_vr62 - in_vr63;
          altv207_13(in_vs32,in_vs36);
          pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
          *pfVar8 = in_register_000103a0 * in_register_000103d0;
          pfVar8[1] = in_register_000103a4 * in_register_000103d0;
          pfVar8[2] = in_register_000103a8 * in_register_000103d0;
          pfVar8[3] = in_vr58 * in_register_000103d0;
          altv207_13(in_vs32,in_vs39);
          pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
          *pfVar8 = in_register_000103f0 + in_register_00010380;
          pfVar8[1] = in_register_000103f4 + in_register_00010384;
          pfVar8[2] = in_register_000103f8 + in_register_00010388;
          pfVar8[3] = in_vr63 + in_vr56;
          local_f8 = CONCAT44(local_128._0_4_,local_f8._4_4_);
          altv207_13(in_vs32,auVar40);
          pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
          *pfVar8 = in_register_00010360;
          pfVar8[1] = in_register_00010364;
          pfVar8[2] = in_register_00010368;
          pfVar8[3] = in_vr54;
          if ((iVar30 < 0) || (piVar6[0x2f] <= iVar30)) {
            iVar28 = 0;
          }
          else {
            iVar28 = piVar6[0x2e] + iVar30 * 0x50;
          }
          local_128 = *(undefined8 *)(iVar28 + 0x18);
          if ((iVar31 < 0) || (piVar6[0x2f] <= iVar31)) {
            iVar21 = 0;
          }
          else {
            iVar21 = piVar6[0x2e] + iVar31 * 0x50;
          }
          local_108 = *(undefined8 *)(iVar21 + 0x18);
          dVar34 = (double)(*(float *)(iVar21 + 0x10) + *(float *)(iVar28 + 0x10));
          iVar28 = (**(code **)(*piVar6 + 8))(piVar6,uVar29);
          uVar17 = *(undefined8 *)(iVar28 + 0x38);
          uVar15 = *(undefined8 *)(iVar28 + 0x30);
          auVar40 = vectorSplatImmediateSignedWord128(1);
          vectorSplatImmediateSignedWord128(0);
          auVar41 = vectorConvertFromSignedFixedPoint128(auVar40,1);
          altv207_13(in_vs32,in_vs39);
          fVar1 = (float)(dVar34 * 0.8999999761581421);
          altv207_13(in_vs32,in_vs40);
          pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
          *pfVar8 = in_register_00010340 - in_register_00010330;
          pfVar8[1] = in_register_00010344 - in_register_00010334;
          pfVar8[2] = in_register_00010348 - in_register_00010338;
          pfVar8[3] = in_vr52 - in_vr51;
          local_128._0_4_ = (uint)((ulonglong)uVar17 >> 0x20);
          altv207_13(in_vs32,in_vs36);
          fVar7 = in_register_000103d0 * in_register_000103d0 +
                  in_register_000103d4 * in_register_000103d4 +
                  in_register_000103d8 * in_register_000103d8;
          auVar40 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,in_vs43,in_vs32);
          auVar39 = vectorMultiplyAddFloatingPoint(in_vs45,auVar40,in_vs45);
          auVar38 = vectorConditionalSelect(auVar39,in_vs42,in_vs40);
          pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
          *pfVar8 = fVar7 * auVar41._0_4_;
          pfVar8[1] = fVar7 * auVar41._4_4_;
          pfVar8[2] = fVar7 * auVar41._8_4_;
          pfVar8[3] = fVar7 * auVar41._12_4_;
          local_130[0] = (float)((ulonglong)uVar15 >> 0x20);
          uVar12 = local_f8._4_4_;
          if (fVar1 < local_130[0]) {
            local_108 = *(undefined8 *)(iVar28 + 0x38);
            local_f0 = (local_130[0] - fVar1) * 0.3 + fVar1;
            altv207_13(in_vs32,in_vs42);
            auVar38 = vectorNegativeMultiplySubtractFloatingPoint(auVar38,in_vs43,in_vs32);
            altv300_21(auVar38,in_vs37);
            auVar38 = vectorMultiplyAddFloatingPoint(auVar39,auVar38,auVar39);
            vectorConditionalSelect(auVar38,in_vs42,auVar40);
            pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
            *pfVar8 = 1.0 / SQRT(fVar7);
            pfVar8[1] = 1.0 / SQRT(fVar7);
            pfVar8[2] = 1.0 / SQRT(fVar7);
            pfVar8[3] = 1.0 / SQRT(fVar7);
            altv207_13(auVar38,in_vs39);
            pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
            *pfVar8 = in_register_000102e0 * in_register_00010310;
            pfVar8[1] = in_register_000102e4 * in_register_00010310;
            pfVar8[2] = in_register_000102e8 * in_register_00010310;
            pfVar8[3] = in_vr46 * in_register_00010310;
            altv207_13(auVar38,in_vs35);
            pfVar8 = (float *)((int)local_130 + in_r0 & 0xfffffff0);
            *pfVar8 = in_register_000102f0 + in_register_000102c0;
            pfVar8[1] = in_register_000102f4 + in_register_000102c4;
            pfVar8[2] = in_register_000102f8 + in_register_000102c8;
            pfVar8[3] = in_vr47 + in_vr44;
            altv207_13(auVar38,in_vs38);
            pfVar8 = (float *)((int)&local_110 + in_r0 & 0xfffffff0);
            *pfVar8 = in_register_000102a0;
            pfVar8[1] = in_register_000102a4;
            pfVar8[2] = in_register_000102a8;
            pfVar8[3] = in_vr42;
            local_f8 = local_108;
            uVar12 = local_108._4_4_;
          }
          local_128 = CONCAT44(local_128._0_4_,uVar12);
          func_0x827566d8(*(undefined4 *)(iVar11 + 0xbf4),uVar29,iVar30,iVar31,uVar13 - 0x100,1,0,0)
          ;
          FUN_82efd204();
          return;
        }
      }
    }
    *(undefined4 *)
     ((int)((param_2 + 0xaa + (param_2 + 0xaa & 0x7fffffff) * 2 & 0xffffffff) << 5) + iVar11) = 0;
  }
LAB_82b9e050:
  FUN_82efd204();
  return;
}

