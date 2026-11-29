// rea decompile_all
// name: FUN_82cd6790
// address: 0x82cd6790
// body: available
// range: 0x82cd6790-0x82cd74fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 05e25553b8b43150543726caf0ad07ddfe69ddd207c18ff24953deb16bc4c379
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cd74f8 to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam3_probe/seeds.tsv (sha256 855fb90135dc17222334cee403b6159c06193e713ff63df2f2c303a0a60adbef: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82cd68f4) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82cd6790(void)

{
  short sVar1;
  undefined4 *puVar2;
  float *pfVar3;
  undefined8 in_r0;
  int iVar4;
  int *piVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined8 *puVar12;
  undefined8 uVar13;
  longlong lVar14;
  undefined8 uVar15;
  int iVar16;
  float *pfVar17;
  int *piVar18;
  uint *puVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 auVar27 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 auVar28 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar29 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar30 [16];
  undefined1 auVar31 [16];
  float fVar32;
  float fVar33;
  float fVar34;
  float fVar35;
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
  float in_register_00010260;
  float in_register_00010264;
  float in_register_00010268;
  float in_vr38;
  float in_register_00010270;
  float in_register_00010274;
  float in_register_00010278;
  float in_vr39;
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
  undefined4 in_register_000102c0;
  undefined4 in_register_000102c4;
  undefined4 in_register_000102c8;
  undefined4 in_vr44;
  float in_register_000102d0;
  float in_register_000102d4;
  float in_register_000102d8;
  float in_vr45;
  float in_register_000102e0;
  float in_register_000102e4;
  float in_register_000102e8;
  float in_vr46;
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  float in_vr47;
  undefined1 in_vr48 [16];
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
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_vr53;
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103d0;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  uint local_130 [2];
  undefined8 local_128;
  int local_120 [4];
  int local_110 [2];
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined1 auStack_e0 [224];
  
  FUN_82efc8e4();
  iVar4 = FUN_82efd1a4();
  iVar11 = 0;
  iVar9 = 0;
  auVar30 = altv207_13(in_vs32,in_vs41);
  pfVar17 = (float *)((int)&local_f0 + (int)in_r0 & 0xfffffff0);
  *pfVar17 = in_register_000103f0;
  pfVar17[1] = in_register_000103f4;
  pfVar17[2] = in_register_000103f8;
  pfVar17[3] = in_vr63;
  piVar5 = (int *)func_0x82ecfa28();
  if (((*(int *)(iVar4 + 0x318) != 0) && (*(int *)(iVar4 + 0x25c) == 0)) &&
     (*(int *)(iVar4 + 0x45c) == 0)) goto LAB_82cd74e4;
  iVar10 = 0;
  iVar16 = DAT_83574a08;
  do {
    if (((-1 < iVar10) && (iVar10 < 10)) &&
       ((piVar18 = *(int **)((iVar10 + 0x5f) * 4 + iVar16), piVar18 != (int *)0x0 &&
        ((piVar18[0xbbe] != 0 &&
         (iVar6 = (**(code **)(*piVar18 + 0xb8))(piVar18), iVar16 = DAT_83574a08, iVar6 == 0)))))) {
      iVar16 = piVar18[0x199];
      iVar6 = func_0x82ecfa48();
      if (iVar6 == 0) {
        if (piVar18[0x1b18] == -1) {
          local_130[iVar16] = 1;
        }
        puVar19 = local_130 + iVar16;
        *(uint *)((iVar16 + 0x24f) * 4 + iVar4) = local_130[iVar16];
      }
      else {
        puVar19 = local_130 + iVar16;
        uVar7 = (**(code **)(*piVar5 + 0x80))(piVar5,iVar16);
        *puVar19 = uVar7;
      }
      lVar14 = (ulonglong)*puVar19 - 1;
      iVar16 = (int)lVar14 - ((*puVar19 - 2) + (uint)(lVar14 == 0));
      if (iVar10 == 1) {
        iVar16 = 0;
      }
      pfVar17 = (float *)(iVar4 + 0x50c);
      iVar6 = 0;
      do {
        if (iVar16 == 0) {
          uVar8 = (**(code **)(*piVar18 + 8))(piVar18,piVar18[(int)pfVar17[-2] + 0x164]);
          *(undefined4 *)((int)local_110 + iVar6) = uVar8;
        }
        else if (iVar16 == 1) {
          uVar8 = (**(code **)(*piVar18 + 8))(piVar18,piVar18[(int)*pfVar17 + 0x164]);
          *(undefined4 *)((int)local_120 + iVar6) = uVar8;
        }
        iVar6 = iVar6 + 4;
        pfVar17 = pfVar17 + 1;
      } while (iVar6 < 8);
      iVar11 = iVar11 + 1;
      iVar16 = func_0x82ecfa48();
      if (iVar16 == 0) {
        sVar1 = *(short *)(piVar18 + 0x1591);
        if (((sVar1 == 0x260) || (sVar1 == 0x25e)) || (sVar1 == 0x25d)) {
          iVar9 = 1;
        }
        *(int *)(iVar4 + 0x938) = iVar9;
      }
      else {
        iVar9 = (**(code **)(*piVar5 + 0x7c))(piVar5);
      }
      iVar6 = (int)in_r0;
      iVar16 = DAT_83574a08;
      if (iVar11 == 2) goto LAB_82cd6a20;
    }
    iVar6 = (int)in_r0;
    iVar10 = iVar10 + 1;
  } while (iVar10 < 10);
  if (iVar11 != 2) goto LAB_82cd74e4;
LAB_82cd6a20:
  dVar22 = 1.0;
  dVar24 = 0.0;
  local_128 = CONCAT44(local_128._0_4_,0x3f800000);
  if (*(int *)(iVar4 + 0x43c) == 0) {
    fVar32 = *(float *)(iVar4 + 0x4e8);
    fVar33 = *(float *)(iVar4 + 0x4f0);
  }
  else {
    if (*(int *)(iVar4 + 0x4b8) == 0) {
      fVar32 = *(float *)(iVar4 + 0x4e8);
    }
    else {
      fVar32 = *(float *)(iVar4 + 0x478);
    }
    if (*(int *)(iVar4 + 0x4bc) == 0) {
      fVar33 = *(float *)(iVar4 + 0x4f0);
    }
    else {
      fVar33 = *(float *)(iVar4 + 0x47c);
    }
  }
  dVar23 = (double)fVar32;
  dVar26 = (double)fVar33;
  uVar7 = *(uint *)(iVar4 + 0x448);
  iVar11 = (int)(uVar7 << 0xc | uVar7 >> 0x14) >> 0x18;
  if ((iVar11 == 4) && ((*(uint *)(iVar4 + 0x44c) & 0xff000000) == 0x4000000)) {
LAB_82cd6b90:
    iVar11 = local_120[0];
    iVar10 = local_110[0];
  }
  else {
    if ((iVar11 < 0) || (9 < iVar11)) {
      piVar5 = (int *)0x0;
    }
    else {
      piVar5 = *(int **)((iVar11 + 0x5f) * 4 + iVar16);
    }
    iVar11 = *(int *)(iVar4 + 0x44c) >> 0x18;
    if (((longlong)iVar11 < 0) || (9 < iVar11)) {
      piVar18 = (int *)0x0;
    }
    else {
      piVar18 = *(int **)((int)(((longlong)iVar11 + 0x5fU & 0xffffffff) << 2) + iVar16);
    }
    if ((piVar5 == (int *)0x0) || (piVar18 == (int *)0x0)) goto LAB_82cd6b90;
    iVar11 = piVar18[((*(int *)(iVar4 + 0x44c) << 8) >> 0x18) + 0x164];
    iVar10 = (**(code **)(*piVar5 + 8))
                       (piVar5,piVar5[((int)(uVar7 << 0x14 | uVar7 >> 0xc) >> 0x18) + 0x164]);
    iVar11 = (**(code **)(*piVar18 + 8))(piVar18,iVar11);
    iVar16 = DAT_83574a08;
  }
  if (iVar9 == 0) {
    in_vs38 = altv207_13(auVar30,in_vs57);
    auVar30 = altv207_13(in_vs32,in_vs61);
    uVar13 = *(undefined8 *)(local_120[1] + 0x38);
    local_108 = *(undefined8 *)(local_110[1] + 0x38);
    in_vs35 = altv207_13(in_vs32,in_vs38);
    altv207_13(in_vs32,in_vs40);
    pfVar17 = (float *)((int)&local_100 + iVar6 & 0xfffffff0);
    *pfVar17 = in_register_00010250 - in_register_00010270;
    pfVar17[1] = in_register_00010254 - in_register_00010274;
    pfVar17[2] = in_register_00010258 - in_register_00010278;
    pfVar17[3] = in_vr37 - in_vr39;
    pfVar17 = (float *)((int)local_120 + iVar6 & 0xfffffff0);
    *pfVar17 = in_register_00010230 - in_register_00010260;
    pfVar17[1] = in_register_00010234 - in_register_00010264;
    pfVar17[2] = in_register_00010238 - in_register_00010268;
    pfVar17[3] = in_vr35 - in_vr38;
    local_120[2] = (int)((ulonglong)uVar13 >> 0x20);
    local_120[3] = local_108._4_4_;
    altv207_13(in_vs32,in_vs61);
    pfVar17 = (float *)((int)local_110 + iVar6 & 0xfffffff0);
    *pfVar17 = in_register_000103f0;
    pfVar17[1] = in_register_000103f4;
    pfVar17[2] = in_register_000103f8;
    pfVar17[3] = in_vr63;
    altv207_13(in_vs32,in_vs60);
    pfVar17 = (float *)((int)&local_100 + iVar6 & 0xfffffff0);
    *pfVar17 = in_register_000103f0 + in_register_00010210;
    pfVar17[1] = in_register_000103f4 + in_register_00010214;
    pfVar17[2] = in_register_000103f8 + in_register_00010218;
    pfVar17[3] = in_vr63 + in_vr33;
    local_f8 = CONCAT44(local_f8._0_4_,local_108._4_4_);
    auVar30 = altv207_13(in_vs32,auVar30);
    pfVar17 = (float *)((int)&local_100 + iVar6 & 0xfffffff0);
    *pfVar17 = in_register_000103f0;
    pfVar17[1] = in_register_000103f4;
    pfVar17[2] = in_register_000103f8;
    pfVar17[3] = in_vr63;
    puVar12 = (undefined8 *)
              func_0x82cd38c8(auStack_e0,iVar4,&local_100,local_100,&local_100,local_120);
    local_f8._0_4_ = (float)((ulonglong)puVar12[1] >> 0x20);
    dVar24 = (double)local_f8._0_4_;
    local_100._0_4_ = (float)((ulonglong)*puVar12 >> 0x20);
    local_f8 = puVar12[1];
    dVar24 = (double)FUN_82efda48((double)local_100._0_4_,dVar24);
    dVar21 = (double)(float)dVar24;
    FUN_82efdb78(dVar21);
    dVar20 = 10.0;
    dVar24 = (double)FUN_82efdc58(dVar21);
    uVar7 = *(uint *)(iVar4 + 0x444);
    iVar9 = (int)(uVar7 << 0x10 | uVar7 >> 0x10) >> 0x1a;
    local_128 = CONCAT44((float)((double)(float)dVar24 * dVar20 + (double)*(float *)(iVar11 + 0x38))
                         ,local_128._4_4_);
    if ((iVar9 != 4) || ((*(uint *)(iVar4 + 0x448) & 0xfc000000) != 0x10000000)) {
      if ((iVar9 < 0) || (9 < iVar9)) {
        piVar5 = (int *)0x0;
      }
      else {
        piVar5 = *(int **)((iVar9 + 0x5f) * 4 + DAT_83574a08);
      }
      iVar9 = *(int *)(iVar4 + 0x448) >> 0x1a;
      if (((longlong)iVar9 < 0) || (9 < iVar9)) {
        piVar18 = (int *)0x0;
      }
      else {
        piVar18 = *(int **)((int)(((longlong)iVar9 + 0x5fU & 0xffffffff) << 2) + DAT_83574a08);
      }
      if ((piVar5 != (int *)0x0) && (piVar18 != (int *)0x0)) {
        iVar9 = piVar5[((int)(uVar7 << 0x16 | uVar7 >> 10) >> 0x1a) + 0x164];
        (**(code **)(*piVar18 + 8))
                  (piVar18,piVar18[((*(int *)(iVar4 + 0x448) << 6) >> 0x1a) + 0x164]);
        iVar9 = (**(code **)(*piVar5 + 8))(piVar5,iVar9);
        local_128 = *(undefined8 *)(iVar9 + 0x38);
        altv207_13(in_vs61,in_vs57);
        altv300_21(in_vs32,in_vs42);
        altv207_13(in_vs32,in_vs38);
        pfVar17 = (float *)((int)&local_100 + iVar6 & 0xfffffff0);
        *pfVar17 = in_register_000103b0 + in_register_000103e0;
        pfVar17[1] = in_register_000103b4 + in_register_000103e4;
        pfVar17[2] = in_register_000103b8 + in_register_000103e8;
        pfVar17[3] = in_vr59 + in_vr62;
        altv207_13(in_vs32,in_vs40);
        pfVar17 = (float *)((int)&local_100 + iVar6 & 0xfffffff0);
        *pfVar17 = in_register_00010390 * in_register_000103d0;
        pfVar17[1] = in_register_00010394 * in_register_000103d0;
        pfVar17[2] = in_register_00010398 * in_register_000103d0;
        pfVar17[3] = in_vr57 * in_register_000103d0;
        local_f8 = local_128;
      }
    }
  }
  else {
    iVar9 = (*(int *)(iVar4 + 0x444) << 0x10) >> 0x1a;
    local_128 = CONCAT44((*(float *)(iVar11 + 0x38) + *(float *)(iVar10 + 0x38)) * 0.5,
                         local_128._4_4_);
    if ((iVar9 != 4) || ((*(uint *)(iVar4 + 0x448) & 0xfc000000) != 0x10000000)) {
      if ((iVar9 < 0) || (9 < iVar9)) {
        piVar5 = (int *)0x0;
      }
      else {
        piVar5 = *(int **)((iVar9 + 0x5f) * 4 + iVar16);
      }
      iVar10 = *(int *)(iVar4 + 0x448) >> 0x1a;
      if ((iVar10 < 0) || (9 < iVar10)) {
        piVar18 = (int *)0x0;
      }
      else {
        piVar18 = *(int **)((iVar10 + 0x5f) * 4 + iVar16);
      }
      if ((piVar5 != (int *)0x0) && (piVar18 != (int *)0x0)) {
        if (iVar9 == iVar10) {
          (**(code **)(*piVar5 + 0xc))(&local_100,piVar5);
        }
        iVar9 = piVar5[((*(int *)(iVar4 + 0x444) << 0x16) >> 0x1a) + 0x164];
        (**(code **)(*piVar18 + 8))
                  (piVar18,piVar18[((*(int *)(iVar4 + 0x448) << 6) >> 0x1a) + 0x164]);
        iVar9 = (**(code **)(*piVar5 + 8))(piVar5,iVar9);
        local_128 = *(undefined8 *)(iVar9 + 0x38);
        in_vs62 = altv207_13(auVar30,in_vs57);
        altv300_21(in_vs32,in_vs60);
        altv207_13(in_vs32,in_vs38);
        pfVar17 = (float *)((int)&local_100 + iVar6 & 0xfffffff0);
        *pfVar17 = in_register_000103c0 + in_register_000103e0;
        pfVar17[1] = in_register_000103c4 + in_register_000103e4;
        pfVar17[2] = in_register_000103c8 + in_register_000103e8;
        pfVar17[3] = in_vr60 + in_vr62;
        in_vs57 = altv207_13(in_vs32,in_vs36);
        pfVar17 = (float *)((int)&local_100 + iVar6 & 0xfffffff0);
        *pfVar17 = in_register_00010390 * in_register_000103d0;
        pfVar17[1] = in_register_00010394 * in_register_000103d0;
        pfVar17[2] = in_register_00010398 * in_register_000103d0;
        pfVar17[3] = in_vr57 * in_register_000103d0;
      }
    }
    uVar13 = *(undefined8 *)(iVar11 + 0x38);
    altv207_13(in_vs32,in_vs59);
    local_f8._4_4_ = (undefined4)uVar13;
    altv207_13(in_vs36,in_vs57);
    altv207_13(in_vs32,in_vs37);
    in_register_00010330 = in_register_00010350 - in_register_00010360;
    in_register_00010334 = in_register_00010354 - in_register_00010364;
    in_register_00010338 = in_register_00010358 - in_register_00010368;
    in_vr51 = in_vr53 - in_vr54;
    local_108 = *(undefined8 *)(local_110[1] + 0x38);
    pfVar17 = (float *)((int)local_120 + iVar6 & 0xfffffff0);
    *pfVar17 = in_register_00010330;
    pfVar17[1] = in_register_00010334;
    pfVar17[2] = in_register_00010338;
    pfVar17[3] = in_vr51;
    local_120[3] = local_f8._4_4_;
    altv207_13(in_vs32,auVar30);
    auVar30 = vectorSplatImmediateSignedWord128(1);
    in_vr48 = vectorSplatImmediateSignedWord128(0);
    altv207_13(in_vs32,in_vs41);
    in_register_00010320 = in_register_00010340 - in_register_00010370;
    in_register_00010324 = in_register_00010344 - in_register_00010374;
    in_register_00010328 = in_register_00010348 - in_register_00010378;
    in_vr50 = in_vr52 - in_vr55;
    auVar31 = vectorConvertFromSignedFixedPoint128(auVar30,1);
    pfVar17 = (float *)((int)&local_100 + iVar6 & 0xfffffff0);
    *pfVar17 = in_register_00010320;
    pfVar17[1] = in_register_00010324;
    pfVar17[2] = in_register_00010328;
    pfVar17[3] = in_vr50;
    altv207_13(in_vs32,in_vs40);
    in_register_000102e0 = in_register_000103f0 + in_register_000102f0;
    in_register_000102e4 = in_register_000103f4 + in_register_000102f4;
    in_register_000102e8 = in_register_000103f8 + in_register_000102f8;
    in_vr46 = in_vr63 + in_vr47;
    pfVar17 = (float *)(iVar6 + (int)&local_100 & 0xfffffff0);
    *pfVar17 = in_register_000102e0;
    pfVar17[1] = in_register_000102e4;
    pfVar17[2] = in_register_000102e8;
    pfVar17[3] = in_vr46;
    pfVar17 = (float *)(iVar6 + (int)local_110 & 0xfffffff0);
    *pfVar17 = in_register_000103f0;
    pfVar17[1] = in_register_000103f4;
    pfVar17[2] = in_register_000103f8;
    pfVar17[3] = in_vr63;
    auVar30 = altv207_13(in_vs32,in_vs42);
    in_register_000102d0 =
         in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4 +
         in_register_000103f8 * in_register_000103f8;
    auVar28 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
    in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,auVar28,in_vs32);
    in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
    pfVar17 = (float *)(iVar6 + (int)&local_100 & 0xfffffff0);
    *pfVar17 = in_register_000102d0 * auVar31._0_4_;
    pfVar17[1] = in_register_000102d0 * auVar31._4_4_;
    pfVar17[2] = in_register_000102d0 * auVar31._8_4_;
    pfVar17[3] = in_register_000102d0 * auVar31._12_4_;
    local_f8 = CONCAT44((int)((ulonglong)uVar13 >> 0x20),(float)dVar24);
    altv207_13(in_vs32,in_vs62);
    puVar2 = (undefined4 *)((int)&local_100 + iVar6 & 0xfffffff0);
    *puVar2 = in_register_000102c0;
    puVar2[1] = in_register_000102c4;
    puVar2[2] = in_register_000102c8;
    puVar2[3] = in_vr44;
    in_register_000102d4 = in_register_000102d0;
    in_register_000102d8 = in_register_000102d0;
    in_vr45 = in_register_000102d0;
    puVar12 = (undefined8 *)
              func_0x82cd38c8(auStack_e0,iVar4,&local_100,&local_100,local_110,&local_100,&local_100
                              ,&local_100);
    local_f8._0_4_ = (float)((ulonglong)puVar12[1] >> 0x20);
    dVar20 = (double)local_f8._0_4_;
    local_100._0_4_ = (float)((ulonglong)*puVar12 >> 0x20);
    local_f8 = puVar12[1];
    dVar20 = (double)FUN_82efda48((double)local_100._0_4_,dVar20);
    dVar25 = (double)(float)dVar20;
    dVar20 = (double)FUN_82efdb78(dVar25);
    dVar21 = (double)(float)dVar20;
    dVar20 = (double)FUN_82efdc58(dVar25);
    uVar13 = *(undefined8 *)(iVar4 + 0x288);
    uVar15 = *(undefined8 *)(iVar4 + 0x280);
    altv207_13(in_vs32,in_vs35);
    altv207_13(in_vs32,auVar28);
    local_f8._4_4_ = (undefined4)uVar13;
    pfVar17 = (float *)((int)local_110 + iVar6 & 0xfffffff0);
    *pfVar17 = in_register_000102b0 - in_register_000102a0;
    pfVar17[1] = in_register_000102b4 - in_register_000102a4;
    pfVar17[2] = in_register_000102b8 - in_register_000102a8;
    pfVar17[3] = in_vr43 - in_vr42;
    local_108 = CONCAT44(local_108._0_4_,local_f8._4_4_);
    altv207_13(in_vs32,in_vs39);
    puVar2 = (undefined4 *)((int)&local_100 + iVar6 & 0xfffffff0);
    *puVar2 = in_register_00010280;
    puVar2[1] = in_register_00010284;
    puVar2[2] = in_register_00010288;
    puVar2[3] = in_vr40;
    local_100._0_4_ = (float)((ulonglong)uVar15 >> 0x20);
    local_f8._0_4_ = (float)((ulonglong)uVar13 >> 0x20);
    local_f8 = uVar13;
    if ((double)(float)((double)local_f8._0_4_ * dVar21 - (double)(local_100._0_4_ * (float)dVar20))
        < dVar24) {
      dVar21 = (double)((float)(dVar25 + 1.5707963705062866) + 1.5707964);
    }
    else {
      dVar21 = (double)((float)(dVar25 - 1.5707963705062866) + 1.5707964);
    }
  }
  func_0x82cd61e8(dVar23,dVar26,iVar4);
  if ((*(int *)(iVar4 + 0x374) == 0) || (*(int *)(iVar4 + 0x45c) != 0)) {
    puVar12 = (undefined8 *)
              func_0x82cd2868((double)*(float *)(iVar4 + 0x4e0),
                              (double)(*(float *)(iVar4 + 0x4e4) * DAT_833c80f0 * DAT_8333a044),
                              auStack_e0,iVar4 + 0x300,local_130);
    uVar13 = *puVar12;
    local_f8 = puVar12[1];
    *(undefined8 *)(iVar4 + 0x308) = local_f8;
    *(undefined8 *)(iVar4 + 0x300) = uVar13;
    FUN_82efdb78(dVar21);
    dVar22 = (double)FUN_82efdc58(dVar21);
    local_e8 = CONCAT44(-((float)dVar22 * *(float *)(iVar4 + 0x680) - *(float *)(iVar4 + 0x308)),
                        local_e8._4_4_);
    iVar9 = func_0x82cd2868((double)*(float *)(iVar4 + 0x4f4),
                            (double)(*(float *)(iVar4 + 0x4f8) * DAT_833c80f0 * DAT_8333a044),
                            auStack_e0,iVar4 + 0x280,&local_f0);
    local_e8 = *(undefined8 *)(iVar9 + 8);
    dVar26 = (double)*(float *)(iVar4 + 0x4ec);
    *(undefined8 *)(iVar4 + 0x280) = local_f0;
    *(undefined8 *)(iVar4 + 0x288) = local_e8;
    dVar24 = (double)(DAT_833c80f0 * DAT_8333a044);
    dVar22 = (double)func_0x827a47f8((double)(float)(dVar23 * 0.01745329238474369 -
                                                    (double)*(float *)(iVar4 + 0x1ac)));
    *(float *)(iVar4 + 0x1ac) =
         (float)((double)(float)(dVar22 * dVar24) * dVar26 + (double)*(float *)(iVar4 + 0x1ac));
  }
  else {
    auVar28 = vectorSplatImmediateSignedWord128(0);
    fVar33 = *(float *)(iVar4 + 0x308);
    vectorUnpackD3D128(auVar28,4);
    altv207_13(in_vs32,in_vs35);
    altv207_13(in_vs32,auVar30);
    fVar32 = (float)(longlong)(short)*(undefined4 *)(iVar4 + 0x930) / (DAT_833c80f0 * DAT_8333a044);
    dVar24 = (double)fVar32;
    local_108 = CONCAT44(fVar32,(float)dVar22);
    pfVar17 = (float *)((int)local_110 + iVar6 & 0xfffffff0);
    fVar32 = pfVar17[1];
    fVar34 = pfVar17[2];
    fVar35 = pfVar17[3];
    auVar28 = vectorReciprocalEstimateFloatingPoint(in_vs45);
    auVar31 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,auVar28,in_vs41);
    uVar8 = *(undefined4 *)(iVar4 + 0x30c);
    local_f8 = CONCAT44(local_f8._0_4_,(float)dVar22);
    auVar31 = vectorMultiplyAddFloatingPoint(auVar28,auVar31,auVar28);
    auVar29 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,auVar31,in_vs41);
    auVar27 = vectorCompareEqualToFloatingPoint(auVar31,auVar31);
    auVar31 = vectorMultiplyAddFloatingPoint(auVar31,auVar29,auVar31);
    auVar29 = vectorConditionalSelect(auVar28,auVar31,auVar27);
    pfVar3 = (float *)((int)&local_f0 + iVar6 & 0xfffffff0);
    *pfVar3 = in_register_00010350 * *pfVar17 + in_register_00010330;
    pfVar3[1] = in_register_00010354 * fVar32 + in_register_00010334;
    pfVar3[2] = in_register_00010358 * fVar34 + in_register_00010338;
    pfVar3[3] = in_vr53 * fVar35 + in_vr51;
    local_e8 = CONCAT44(local_128._0_4_ - fVar33,uVar8);
    altv207_13(auVar31,auVar28);
    pfVar17 = (float *)(iVar6 + iVar4 + 0x300 & 0xfffffff0);
    *pfVar17 = in_register_00010320;
    pfVar17[1] = in_register_00010324;
    pfVar17[2] = in_register_00010328;
    pfVar17[3] = in_vr50;
    FUN_82efdb78(dVar21,&local_f0);
    dVar22 = (double)FUN_82efdc58(dVar21);
    altv207_13(auVar31,auVar30);
    pfVar17 = (float *)((int)&local_f0 + iVar6 & 0xfffffff0);
    fVar33 = pfVar17[1];
    fVar32 = pfVar17[2];
    fVar34 = pfVar17[3];
    auVar30 = vectorReciprocalEstimateFloatingPoint(auVar29);
    uVar8 = *(undefined4 *)(iVar4 + 0x28c);
    local_f8 = CONCAT44(-((float)dVar22 * *(float *)(iVar4 + 0x680) - *(float *)(iVar4 + 0x308)) -
                        *(float *)(iVar4 + 0x288),local_f8._4_4_);
    altv207_13(auVar30,auVar27);
    auVar28 = vectorNegativeMultiplySubtractFloatingPoint(auVar29,auVar30,in_vs41);
    auVar28 = vectorMultiplyAddFloatingPoint(auVar30,auVar28,auVar30);
    auVar27 = vectorNegativeMultiplySubtractFloatingPoint(auVar29,auVar28,in_vs41);
    auVar31 = vectorCompareEqualToFloatingPoint(auVar28,auVar28);
    auVar28 = vectorMultiplyAddFloatingPoint(auVar28,auVar27,auVar28);
    vectorConditionalSelect(auVar30,auVar28,auVar31);
    pfVar3 = (float *)((int)&local_f0 + iVar6 & 0xfffffff0);
    *pfVar3 = in_vr48._0_4_ * *pfVar17 + in_register_000102e0;
    pfVar3[1] = in_vr48._4_4_ * fVar33 + in_register_000102e4;
    pfVar3[2] = in_vr48._8_4_ * fVar32 + in_register_000102e8;
    pfVar3[3] = in_vr48._12_4_ * fVar34 + in_vr46;
    local_e8 = CONCAT44((float)dVar24,uVar8);
    altv207_13(auVar28,in_vs38);
    pfVar17 = (float *)(iVar6 + iVar4 + 0x280 & 0xfffffff0);
    *pfVar17 = in_register_000102d0;
    pfVar17[1] = in_register_000102d4;
    pfVar17[2] = in_register_000102d8;
    pfVar17[3] = in_vr45;
    dVar22 = (double)func_0x827a47f8((double)(float)(dVar23 * 0.01745329238474369 -
                                                    (double)*(float *)(iVar4 + 0x1ac)));
    *(float *)(iVar4 + 0x1ac) = (float)(dVar22 / dVar24) + *(float *)(iVar4 + 0x1ac);
  }
LAB_82cd74e4:
  FUN_82efd1f0();
  FUN_82efc934();
  return;
}

