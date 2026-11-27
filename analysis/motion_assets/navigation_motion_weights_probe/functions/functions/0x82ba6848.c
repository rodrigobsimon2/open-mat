// rea decompile_all
// name: FUN_82ba6848
// address: 0x82ba6848
// body: available
// range: 0x82ba6848-0x82ba7823 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 51c90e607454e6e1c2aa41673657ca07efe5c92eeb320b030becc2fc75ceb184
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_weights_probe/seeds.tsv (sha256 0d29c2fc7e4289891e26c675512f04299e241d195f247e1a57e9ab2560a363fa: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82ba6848(void)

{
  short sVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  bool bVar6;
  bool bVar7;
  byte bVar8;
  undefined8 in_r0;
  int *piVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  char cVar17;
  uint *puVar14;
  int iVar15;
  undefined8 uVar9;
  int *piVar16;
  undefined8 uVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  int iVar22;
  float *pfVar23;
  longlong lVar24;
  float *pfVar25;
  int *piVar26;
  bool bVar27;
  double extraout_f1;
  double dVar28;
  double dVar29;
  double dVar30;
  double dVar31;
  double dVar32;
  double dVar33;
  double dVar34;
  double dVar35;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 auVar36 [16];
  undefined1 auVar37 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs53 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs58 [16];
  undefined1 auVar38 [16];
  undefined4 in_register_00010200;
  undefined4 in_register_00010204;
  undefined4 in_register_00010208;
  undefined4 in_vr32;
  float in_register_00010230;
  float in_register_00010234;
  float in_register_00010238;
  float in_vr35;
  float in_register_00010250;
  float in_register_00010254;
  float in_register_00010258;
  float in_vr37;
  undefined4 in_register_00010260;
  undefined4 in_register_00010264;
  undefined4 in_register_00010268;
  undefined4 in_vr38;
  float in_register_00010270;
  float in_register_00010274;
  float in_register_00010278;
  float in_vr39;
  undefined4 in_register_00010280;
  undefined4 in_register_00010284;
  undefined4 in_register_00010288;
  undefined4 in_vr40;
  undefined1 in_vr41 [16];
  float in_register_000102b0;
  float in_register_000102b4;
  float in_register_000102b8;
  float in_vr43;
  float in_register_000102c0;
  float in_register_000102c4;
  float in_register_000102c8;
  float in_vr44;
  float fVar39;
  float fVar40;
  float fVar41;
  float fVar42;
  float fVar43;
  float fVar44;
  float fVar45;
  float fVar46;
  float fVar47;
  float fVar48;
  float fVar49;
  float fVar50;
  float fVar51;
  float fVar52;
  float fVar53;
  float fVar54;
  float fVar55;
  float fVar56;
  float fVar57;
  float fVar58;
  float fVar59;
  float fVar60;
  float fVar61;
  float fVar62;
  float fVar63;
  float fVar64;
  float fVar65;
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  float fVar66;
  float fVar67;
  float fVar68;
  float fVar69;
  float fVar70;
  float fVar71;
  float fVar72;
  float fVar73;
  float fVar74;
  float fVar75;
  float fVar76;
  undefined1 auVar77 [16];
  undefined1 auVar78 [16];
  float fVar79;
  float fVar80;
  float fVar81;
  undefined1 auVar82 [16];
  undefined1 local_320 [4];
  float fStack_31c;
  undefined8 local_318;
  float local_310;
  float fStack_30c;
  undefined8 local_308;
  undefined4 local_300;
  undefined4 local_2fc;
  float local_2f0 [2];
  undefined8 local_2e8;
  float local_2e0;
  undefined4 uStack_2dc;
  undefined8 local_2d8;
  int local_2d0 [4];
  float local_2c0 [2];
  undefined8 local_2b8;
  undefined8 local_2b0;
  undefined8 local_2a8;
  float local_2a0;
  float local_29c [3];
  undefined1 local_290 [8];
  undefined4 local_288;
  float fStack_284;
  float local_280;
  float local_27c;
  float local_278;
  float local_274;
  undefined1 auStack_270 [16];
  undefined1 auStack_260 [16];
  undefined1 auStack_250 [16];
  float local_240;
  undefined4 local_23c;
  undefined4 local_238;
  float local_230;
  float local_220;
  float local_21c;
  float local_218;
  float local_214;
  float local_210;
  float local_20c;
  float local_208;
  float local_204;
  float local_200;
  float local_1fc;
  float local_1f8;
  float local_1f4;
  float local_1f0;
  float local_1ec;
  float local_1e8;
  float local_1e4;
  float local_1e0;
  float local_1dc;
  float local_1d8;
  float local_1d4;
  float local_1d0 [12];
  undefined1 auStack_1a0 [16];
  undefined1 auStack_190 [16];
  undefined1 auStack_180 [16];
  undefined1 auStack_170 [16];
  undefined1 auStack_160 [352];
  
  FUN_82efc8e0();
  FUN_82efd1a4();
  piVar10 = (int *)FUN_82efd69c();
  piVar16 = piVar10;
  if (DAT_8333a12c == 0) goto LAB_82ba780c;
  dVar34 = 1.0;
  dVar30 = (double)(float)((double)(DAT_833c80f0 * DAT_8333a044) * extraout_f1);
  if (1.0 <= dVar30) {
    dVar30 = dVar34;
  }
  iVar11 = func_0x82ba0de0(piVar10);
  local_2d0[0] = 0;
  dVar35 = 0.0;
  local_2a0 = 0.0;
  func_0x82c9a8c0(piVar10,&stack0x00000000 + -0x2d0,&stack0x00000000 + -0x2a0);
  iVar22 = 1;
  if (((((local_2d0[0] != 0) && (199 < *(int *)(piVar10[0x154a] + 0x604))) &&
       (*(int *)(piVar10[0x154a] + 0x604) < 0xfe)) && (piVar10[0xf1f] != 1)) &&
     (((iVar12 = piVar10[0x158e], iVar12 == 0x43303500 || (iVar12 == 0x47303500)) ||
      (iVar12 == 0x49303500)))) {
    iVar22 = 0;
    local_2d0[0] = 0;
  }
  iVar12 = 0;
  if (dVar35 < (double)(float)piVar10[0x1727]) {
    FUN_82efcac0(&stack0x00000000 + -0x160,(ulonglong)(uint)piVar10[0x1bc5] + 0x330,0x50);
    func_0x822c1278(piVar10,&stack0x00000000 + -0x160);
    iVar12 = func_0x82b6dfa8();
    if ((iVar12 != 0) &&
       ((*(int *)(piVar10[0x1bc5] + 0x580) != 0 || (*(int *)(piVar10[0x1bc5] + 0x57c) != 0)))) {
      iVar12 = 0;
    }
  }
  bVar6 = false;
  bVar7 = false;
  bVar27 = false;
  if (dVar35 < (double)(float)piVar10[0x1728]) {
    iVar13 = func_0x822c1278(piVar10,(ulonglong)(uint)piVar10[0x1bb9] + 0x330);
    if ((iVar13 == 0) ||
       (((((sVar1 = *(short *)(iVar13 + 2), sVar1 != 6 && (sVar1 != 7)) && (sVar1 != 8)) &&
         ((sVar1 != 9 && (sVar1 != 0x10)))) && ((sVar1 != 0x11 && ((sVar1 != 7 && (sVar1 != 9)))))))
       ) {
      if ((piVar10[0x168a] == 2) && ((0x3b < piVar10[0x1689] && (piVar10[0x1689] < 0x42)))) {
        bVar6 = true;
      }
      iVar13 = piVar10[0x169a];
      if (iVar13 < 0x26) {
        if (iVar13 == 0x25) {
LAB_82ba6a7c:
          bVar6 = true;
        }
        else {
          if ((iVar13 < 0x10) || (0x12 < iVar13)) goto LAB_82ba6a84;
          bVar6 = true;
        }
LAB_82ba6a8c:
        iVar13 = func_0x82b95cf8();
        bVar27 = bVar6;
        if ((iVar13 != 0) && (piVar10[0x1778] == 0)) {
          bVar7 = true;
        }
      }
      else {
        if (iVar13 == 0x27) goto LAB_82ba6a7c;
LAB_82ba6a84:
        bVar27 = bVar6;
        if (bVar6) goto LAB_82ba6a8c;
      }
    }
    else {
      bVar27 = piVar10[0x168b] != 0;
    }
  }
  iVar13 = (int)in_r0;
  if (piVar10[0x1a20] == 0) {
    piVar26 = piVar10 + 0x1bbb;
    piVar16 = piVar10 + 0x15ad;
    lVar24 = 0x10;
    iVar15 = *(int *)(piVar10[0x1bb9] + 0xc14);
    do {
      cVar17 = func_0x82904660(piVar16);
      iVar13 = (int)in_r0;
      if (((cVar17 != '\0') && (dVar35 < (double)(float)piVar26[-0x49e])) &&
         (*(int *)(*piVar26 + 0xc14) != 0)) {
        iVar15 = *(int *)(*piVar26 + 0xc14);
      }
      lVar24 = lVar24 + -1;
      piVar26 = piVar26 + 1;
      piVar16 = piVar16 + 0x14;
    } while (lVar24 != 0);
    if ((((iVar15 == 2) || (bVar27)) ||
        ((puVar14 = (uint *)func_0x82ba0a80(&stack0x00000000 + -0x29c,piVar10),
         (*puVar14 & 0x80000000) == 0 || ((local_2d0[0] == 0 || (iVar11 == 0)))))) ||
       (bVar8 = 1, iVar12 != 0)) goto LAB_82ba6b6c;
  }
  else {
LAB_82ba6b6c:
    bVar8 = 0;
  }
  iVar11 = DAT_8333a12c;
  piVar10[0x1a22] = 0;
  bVar6 = (bool)(iVar11 != 0 & bVar8);
  if (DAT_8333a28c != 0) {
    piVar10[0x1a22] = iVar22;
  }
  iVar11 = piVar10[0xbb9];
  if ((iVar11 < 0) || (9 < iVar11)) {
    piVar16 = (int *)0x0;
  }
  else {
    piVar16 = *(int **)((iVar11 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar11 = (**(code **)(*piVar10 + 0xb8))(piVar10);
  if (iVar11 == 0) {
    if ((piVar16 == (int *)0x0) || (piVar16 == piVar10)) {
      if (piVar10[0x1a21] == 0) {
        bVar6 = false;
      }
      else {
        iVar11 = func_0x82b7b3a8(DAT_83574a08,piVar10[0xbbf]);
        *(undefined8 *)(piVar10 + 0x1a30) = *(undefined8 *)(iVar11 + 0x280);
        *(undefined8 *)(piVar10 + 0x1a32) = *(undefined8 *)(iVar11 + 0x288);
      }
    }
    else if ((piVar10[0x1b0e] == 0) || (piVar10[0x1b18] == -1)) {
      iVar11 = (**(code **)(*piVar16 + 8))(piVar16,piVar16[0x16b]);
      *(undefined8 *)(piVar10 + 0x1a30) = *(undefined8 *)(iVar11 + 0x30);
      *(undefined8 *)(piVar10 + 0x1a32) = *(undefined8 *)(iVar11 + 0x38);
    }
    else {
      piVar16 = (int *)piVar16[0x2fd];
      iVar11 = (**(code **)(*piVar16 + 8))(piVar16,piVar16[0x5b]);
      *(undefined8 *)(piVar10 + 0x1a30) = *(undefined8 *)(iVar11 + 0x30);
      *(undefined8 *)(piVar10 + 0x1a32) = *(undefined8 *)(iVar11 + 0x38);
    }
  }
  piVar16 = (int *)piVar10[0x2fd];
  iVar11 = piVar16[0x5b];
  iVar22 = piVar16[0x5a];
  if ((iVar11 != -1) && (iVar22 != -1)) {
    iVar12 = (**(code **)(*piVar16 + 4))(piVar16,iVar11);
    iVar15 = (**(code **)(*(int *)piVar10[0x2fd] + 8))((int *)piVar10[0x2fd],iVar11);
    uVar9 = (**(code **)(*(int *)piVar10[0x2fd] + 8))((int *)piVar10[0x2fd],iVar22);
    auVar78 = vectorSplatImmediateSignedWord128(0);
    uVar19 = *(undefined8 *)(iVar12 + 0x30);
    local_2d8 = *(undefined8 *)(iVar12 + 0x38);
    auVar77 = vectorUnpackD3D128(auVar78,4);
    dVar31 = 0.01745329238474369;
    local_2a0 = local_2a0 * 0.017453292;
    local_210 = (float)dVar35;
    fVar55 = auVar77._0_4_;
    fVar57 = auVar77._12_4_;
    local_20c = (float)dVar35;
    fVar67 = auVar77._8_4_;
    local_208 = (float)dVar35;
    local_204 = (float)dVar34;
    auVar78 = altv207_13(in_vs32,in_vs42);
    pfVar23 = (float *)((uint)(auStack_270 + iVar13) & 0xfffffff0);
    *pfVar23 = fVar55;
    pfVar23[1] = fVar57;
    pfVar23[2] = fVar57;
    pfVar23[3] = fVar57;
    pfVar23 = (float *)((uint)(auStack_260 + iVar13) & 0xfffffff0);
    *pfVar23 = fVar55;
    pfVar23[1] = fVar57;
    pfVar23[2] = fVar57;
    pfVar23[3] = fVar67;
    pfVar23 = (float *)((uint)(auStack_250 + iVar13) & 0xfffffff0);
    *pfVar23 = fVar55;
    pfVar23[1] = fVar57;
    pfVar23[2] = fVar57;
    pfVar23[3] = fVar67;
    pfVar23 = (float *)((int)&local_240 + iVar13 & 0xfffffff0);
    *pfVar23 = fVar55;
    pfVar23[1] = fVar57;
    pfVar23[2] = fVar57;
    pfVar23[3] = fVar67;
    puVar5 = (undefined4 *)((uint)(local_290 + iVar13) & 0xfffffff0);
    *puVar5 = in_register_000103b0;
    puVar5[1] = in_register_000103b4;
    puVar5[2] = in_register_000103b8;
    puVar5[3] = in_vr59;
    fVar66 = fVar57;
    fVar54 = fVar55;
    fVar56 = fVar57;
    fVar68 = fVar57;
    fVar52 = fVar67;
    fVar63 = fVar55;
    fVar65 = fVar57;
    fVar59 = fVar57;
    fVar53 = fVar67;
    fVar62 = fVar55;
    fVar64 = fVar57;
    fVar58 = fVar57;
    fVar51 = fVar57;
    func_0x8279e418(&stack0x00000000 + -0x270);
    local_308 = 0x3f91361ebf91361e;
    local_300 = 0x3e860a92;
    altv207_13(in_vs32,in_vs42);
    iVar11 = piVar10[0x1a22];
    local_2fc = 0xbe860a92;
    local_1d0[3] = -0.2617994;
    altv207_13(in_vs32,in_vs41);
    altv207_13(in_vs32,in_vs39);
    auVar38 = altv207_13(in_vs32,in_vs38);
    altv207_13(in_vs32,in_vs37);
    local_1d0[4] = 0.2617994;
    local_1d0[0] = 0.62831855;
    fVar74 = fVar62 * fVar62 + fVar64 * fVar54 + fVar58 * fVar63 + fVar51 * fVar55;
    fVar39 = fVar62 * fVar64 + fVar64 * fVar56 + fVar58 * fVar65 + fVar51 * fVar57;
    fVar47 = fVar62 * fVar58 + fVar64 * fVar68 + fVar58 * fVar59 + fVar51 * fVar66;
    fVar40 = fVar62 * fVar51 + fVar64 * fVar52 + fVar58 * fVar53 + fVar51 * fVar67;
    local_1d0[1] = -0.62831855;
    local_1d0[2] = 0.62831855;
    local_1d0[5] = -0.2617994;
    pfVar25 = local_1d0 + (uint)(piVar10[0xe57] == 3) * 6;
    local_1d0[6] = 0.7853982;
    local_1d0[7] = -0.7853982;
    local_1d0[8] = 0.7853982;
    local_1d0[9] = -0.2617994;
    local_1d0[10] = 0.2617994;
    local_1d0[0xb] = -0.2617994;
    pfVar23 = (float *)((uint)(local_290 + iVar13) & 0xfffffff0);
    *pfVar23 = fVar74;
    pfVar23[1] = fVar39;
    pfVar23[2] = fVar47;
    pfVar23[3] = fVar40;
    if (iVar11 != 0) {
      pfVar25 = &local_310;
    }
    local_318 = *(undefined8 *)(piVar10 + 0x1a32);
    uVar21 = *(undefined8 *)(piVar10 + 0x1a30);
    uVar20 = *(undefined8 *)(iVar15 + 0x30);
    uVar18 = *(undefined8 *)(iVar15 + 0x38);
    local_2b8._4_4_ = (undefined4)local_318;
    auVar37 = altv207_13(in_vs32,in_vs41);
    auVar36 = altv207_13(in_vs32,in_vs37);
    pfVar23 = (float *)((int)local_2f0 + iVar13 & 0xfffffff0);
    *pfVar23 = in_register_000102c0 - in_register_000102b0;
    pfVar23[1] = in_register_000102c4 - in_register_000102b4;
    pfVar23[2] = in_register_000102c8 - in_register_000102b8;
    pfVar23[3] = in_vr44 - in_vr43;
    local_2e8 = CONCAT44((int)((ulonglong)uVar18 >> 0x20),local_2b8._4_4_);
    auVar38 = altv207_13(in_vs32,auVar38);
    fVar72 = fVar63 * fVar63 + fVar65 * fVar65 + fVar59 * fVar59;
    pfVar23 = (float *)((int)local_2c0 + iVar13 & 0xfffffff0);
    *pfVar23 = fVar63;
    pfVar23[1] = fVar65;
    pfVar23[2] = fVar59;
    pfVar23[3] = fVar53;
    pfVar23 = (float *)((int)local_2c0 + iVar13 & 0xfffffff0);
    *pfVar23 = fVar72;
    pfVar23[1] = fVar72;
    pfVar23[2] = fVar72;
    pfVar23[3] = fVar72;
    local_2c0[0] = (float)((ulonglong)uVar21 >> 0x20);
    fVar41 = fVar39;
    fVar42 = fVar40;
    fVar43 = fVar40;
    fVar44 = fVar40;
    fVar45 = fVar40;
    fVar46 = fVar40;
    fVar48 = fVar47;
    fVar49 = fVar47;
    fVar50 = fVar47;
    fVar60 = fVar51;
    fVar61 = fVar53;
    fVar69 = fVar63;
    fVar70 = fVar65;
    fVar71 = fVar59;
    fVar75 = fVar39;
    fVar76 = fVar47;
    if ((double)local_2c0[0] <= dVar34) {
      altv207_13(in_vs32,auVar38);
      auVar78 = altv207_13(in_vs32,auVar78);
      altv207_13(auVar78,in_vs53);
      altv207_13(auVar78,in_vs57);
      pfVar23 = (float *)((uint)(auStack_270 + iVar13) & 0xfffffff0);
      *pfVar23 = fVar72;
      pfVar23[1] = fVar72;
      pfVar23[2] = fVar72;
      pfVar23[3] = fVar72;
      pfVar23 = (float *)((int)&local_240 + iVar13 & 0xfffffff0);
      *pfVar23 = fVar63;
      pfVar23[1] = fVar65;
      pfVar23[2] = fVar59;
      pfVar23[3] = fVar53;
      pfVar23 = (float *)((uint)(auStack_260 + iVar13) & 0xfffffff0);
      *pfVar23 = fVar54;
      pfVar23[1] = fVar56;
      pfVar23[2] = fVar68;
      pfVar23[3] = fVar52;
      pfVar23 = (float *)((uint)(auStack_250 + iVar13) & 0xfffffff0);
      *pfVar23 = fVar55;
      pfVar23[1] = fVar57;
      pfVar23[2] = fVar66;
      pfVar23[3] = fVar67;
      local_2b8 = local_318;
    }
    else {
      in_vr41 = vectorSplatImmediateSignedWord128(1);
      auVar82 = vectorConvertFromSignedFixedPoint128(in_vr41,1);
      auVar78 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
      vectorConditionalSelect(auVar78,auVar36,in_vs41);
      pfVar23 = (float *)((int)local_2c0 + iVar13 & 0xfffffff0);
      *pfVar23 = fVar72 * auVar82._0_4_;
      pfVar23[1] = fVar72 * auVar82._4_4_;
      pfVar23[2] = fVar72 * auVar82._8_4_;
      pfVar23[3] = fVar72 * auVar82._12_4_;
      local_2b8 = CONCAT44((int)((ulonglong)local_318 >> 0x20),(float)dVar35);
      pfVar23 = (float *)((int)local_2c0 + iVar13 & 0xfffffff0);
      fVar67 = *pfVar23;
      fVar79 = pfVar23[1];
      fVar80 = pfVar23[2];
      fVar81 = pfVar23[3];
      pfVar23 = (float *)((uint)(local_320 + iVar13) & 0xfffffff0);
      *pfVar23 = fVar67;
      pfVar23[1] = fVar79;
      pfVar23[2] = fVar80;
      pfVar23[3] = fVar81;
      in_vs40 = altv207_13(auVar78,auVar36);
      in_vs39 = altv207_13(auVar78,in_vs58);
      altv207_13(in_vs58,in_vs53);
      in_vs37 = altv207_13(in_vs58,in_vs57);
      pfVar23 = (float *)((uint)(auStack_270 + iVar13) & 0xfffffff0);
      *pfVar23 = in_register_00010270;
      pfVar23[1] = in_register_00010274;
      pfVar23[2] = in_register_00010278;
      pfVar23[3] = in_vr39;
      puVar5 = (undefined4 *)((uint)(auStack_260 + iVar13) & 0xfffffff0);
      *puVar5 = in_register_00010260;
      puVar5[1] = in_register_00010264;
      puVar5[2] = in_register_00010268;
      puVar5[3] = in_vr38;
      pfVar23 = (float *)((uint)(auStack_250 + iVar13) & 0xfffffff0);
      *pfVar23 = in_register_00010250;
      pfVar23[1] = in_register_00010254;
      pfVar23[2] = in_register_00010258;
      pfVar23[3] = in_vr37;
      puVar5 = (undefined4 *)((int)&local_240 + iVar13 & 0xfffffff0);
      *puVar5 = in_register_00010280;
      puVar5[1] = in_register_00010284;
      puVar5[2] = in_register_00010288;
      puVar5[3] = in_vr40;
      fVar66 = fVar72;
      fVar68 = fVar72;
      fVar73 = fVar72;
      func_0x82254bb0(&stack0x00000000 + -0x270,&stack0x00000000 + -0x2c0,&stack0x00000000 + -0x290)
      ;
      altv207_13(auVar78,in_vs37);
      in_register_00010230 = fVar72 * fVar72 + fVar66 * fVar66 + fVar68 * fVar68;
      auVar78 = vectorMultiplyAddFloatingPoint(auVar78,in_vs41,auVar78);
      auVar38 = vectorConditionalSelect(auVar78,auVar36,in_vs40);
      pfVar23 = (float *)((int)local_2f0 + iVar13 & 0xfffffff0);
      *pfVar23 = in_register_00010230 * auVar82._0_4_;
      pfVar23[1] = in_register_00010230 * auVar82._4_4_;
      pfVar23[2] = in_register_00010230 * auVar82._8_4_;
      pfVar23[3] = in_register_00010230 * auVar82._12_4_;
      altv207_13(auVar78,in_vs35);
      fVar67 = fVar72 * fVar67 + fVar66 * fVar79 + fVar68 * fVar80;
      pfVar23 = (float *)((int)local_2c0 + iVar13 & 0xfffffff0);
      *pfVar23 = fVar72;
      pfVar23[1] = fVar66;
      pfVar23[2] = fVar68;
      pfVar23[3] = fVar73;
      in_vs45 = vectorNegativeMultiplySubtractFloatingPoint(auVar78,in_vs42,auVar38);
      pfVar23 = (float *)((int)local_2f0 + iVar13 & 0xfffffff0);
      *pfVar23 = fVar67;
      pfVar23[1] = fVar67;
      pfVar23[2] = fVar67;
      pfVar23[3] = fVar67;
      local_2f0[0] = (float)((ulonglong)uVar20 >> 0x20);
      pfVar23 = (float *)((int)local_2f0 + iVar13 & 0xfffffff0);
      *pfVar23 = fVar73 * fVar80;
      pfVar23[1] = fVar73 * fVar81;
      pfVar23[2] = fVar73 * fVar79;
      pfVar23[3] = fVar66 * fVar80;
      local_2e8 = CONCAT44((int)((ulonglong)local_2e8 >> 0x20),(float)dVar34);
      in_vs32 = altv207_13(auVar78,in_vs42);
      puVar5 = (undefined4 *)((int)local_2f0 + iVar13 & 0xfffffff0);
      *puVar5 = in_register_00010200;
      puVar5[1] = in_register_00010204;
      puVar5[2] = in_register_00010208;
      puVar5[3] = in_vr32;
      in_register_00010234 = in_register_00010230;
      in_register_00010238 = in_register_00010230;
      in_vr35 = in_register_00010230;
      local_2b0 = uVar20;
      local_2a8 = local_2e8;
      dVar28 = (double)func_0x824bf0d0((double)local_2f0[0]);
      if ((double)DAT_8333a134 < dVar28) {
        func_0x827a3e88(&stack0x00000000 + -0x210,&stack0x00000000 + -0x2b0);
        func_0x827a3bb8(&stack0x00000000 + -0x210,&stack0x00000000 + -0x160);
        func_0x82221ea8(&stack0x00000000 + -0x270,&stack0x00000000 + -0x160,
                        &stack0x00000000 + -0x270);
      }
      func_0x8279e918(&stack0x00000000 + -0x160,uVar9);
      func_0x82221ea8(&stack0x00000000 + -0x270,&stack0x00000000 + -0x160,&stack0x00000000 + -0x270)
      ;
    }
    func_0x8279f228(iVar12,&stack0x00000000 + -800);
    func_0x8279f228(&stack0x00000000 + -0x270,&stack0x00000000 + -0x2b0);
    if (bVar7) {
      local_2a8 = CONCAT44((float)dVar35,local_2a8._4_4_);
      local_2b0 = CONCAT44((float)dVar35,(float)dVar35);
      dVar28 = dVar35;
    }
    else {
      dVar29 = (double)*pfVar25;
      dVar28 = (double)local_2b0._0_4_;
      if (dVar29 < (double)local_2b0._0_4_) {
        local_2b0 = CONCAT44(*pfVar25,local_2b0._4_4_);
        dVar28 = dVar29;
      }
      dVar29 = (double)pfVar25[1];
      if (dVar28 < dVar29) {
        local_2b0 = CONCAT44(pfVar25[1],local_2b0._4_4_);
        dVar28 = dVar29;
      }
      fVar67 = pfVar25[2];
      fVar66 = local_2b0._4_4_;
      if (fVar67 < local_2b0._4_4_) {
        local_2b0 = CONCAT44(local_2b0._0_4_,fVar67);
        fVar66 = fVar67;
      }
      if (fVar66 < pfVar25[3]) {
        local_2b0 = CONCAT44(local_2b0._0_4_,pfVar25[3]);
      }
      fVar67 = pfVar25[4];
      fVar66 = local_2a8._0_4_;
      if (fVar67 < local_2a8._0_4_) {
        local_2a8 = CONCAT44(fVar67,local_2a8._4_4_);
        fVar66 = fVar67;
      }
      if (fVar66 < pfVar25[5]) {
        local_2a8 = CONCAT44(pfVar25[5],local_2a8._4_4_);
      }
    }
    dVar28 = (double)func_0x827a47f8((double)(float)(dVar28 - (double)local_2c0[0]));
    fStack_31c = (float)uVar21;
    dVar29 = (double)func_0x827a47f8((double)(local_2b0._4_4_ - fStack_31c));
    pfVar23 = (float *)(piVar10 + 0x1a24);
    dVar28 = (double)func_0x827a47f8((double)(float)((double)local_2c0[0] + dVar28));
    piVar10[0x1a24] = (int)(float)dVar28;
    dVar28 = (double)func_0x827a47f8((double)(float)((double)fStack_31c + dVar29));
    piVar10[0x1a25] = (int)(float)dVar28;
    dVar28 = (double)func_0x827a47f8((double)local_318._0_4_);
    piVar10[0x1a26] = (int)(float)dVar28;
    if (piVar10[0x1a22] == 0) {
      local_2e8 = CONCAT44((float)dVar35,(float)dVar34);
    }
    else {
      local_2e8 = *(longlong *)(piVar10 + 0x1a26);
      *(undefined8 *)pfVar23 = uVar21;
      *(undefined8 *)(piVar10 + 0x1a26) = local_318;
    }
    if (bVar6) {
      fVar67 = (float)piVar10[0x1a34] + 0.05;
    }
    else {
      if (bVar7) {
        fVar67 = 0.125;
      }
      else {
        fVar67 = 0.05;
      }
      fVar67 = (float)piVar10[0x1a34] - fVar67;
    }
    dVar29 = (double)fVar67;
    piVar10[0x1a34] = (int)fVar67;
    dVar28 = dVar35;
    if ((dVar35 <= dVar29) && (dVar28 = dVar29, dVar34 < dVar29)) {
      dVar28 = dVar34;
    }
    piVar10[0x1a34] = (int)(float)dVar28;
    local_220 = (float)dVar35;
    local_21c = (float)dVar35;
    local_218 = (float)dVar35;
    local_214 = (float)dVar34;
    local_280 = (float)dVar35;
    local_27c = (float)dVar35;
    local_278 = (float)dVar35;
    local_274 = (float)dVar34;
    local_1e0 = (float)dVar35;
    local_1dc = (float)dVar35;
    local_1d8 = (float)dVar35;
    local_1d4 = (float)dVar34;
    local_1f0 = (float)dVar35;
    local_1ec = (float)dVar35;
    local_1e8 = (float)dVar35;
    local_1e4 = (float)dVar34;
    local_200 = (float)dVar35;
    local_1fc = (float)dVar35;
    local_1f8 = (float)dVar35;
    local_1f4 = (float)dVar34;
    dVar28 = (double)(float)((double)(float)(-(double)(float)((double)(float)(dVar34 - dVar28) *
                                                              (double)(float)(dVar34 - dVar28) -
                                                             dVar34) -
                                            (double)(float)(dVar28 * dVar28)) * dVar28 +
                            (double)(float)(dVar28 * dVar28));
    func_0x827a3f78(&stack0x00000000 + -0x220,iVar12);
    local_308 = (ulonglong)(uint)(float)dVar35 << 0x20;
    func_0x827a3e88((double)*pfVar23,&stack0x00000000 + -0x1e0,&stack0x00000000 + -0x310);
    local_308 = (ulonglong)(uint)(float)dVar35 << 0x20;
    func_0x827a3e88((double)(float)piVar10[0x1a25],&stack0x00000000 + -0x1f0,
                    &stack0x00000000 + -0x310);
    local_308 = (ulonglong)(uint)(float)dVar34 << 0x20;
    func_0x827a3e88((double)(float)piVar10[0x1a26],&stack0x00000000 + -0x200,
                    &stack0x00000000 + -0x310);
    func_0x827a43c0(&stack0x00000000 + -0x280,&stack0x00000000 + -0x1e0,&stack0x00000000 + -0x1f0);
    func_0x827a43c0(&stack0x00000000 + -0x280,&stack0x00000000 + -0x280,&stack0x00000000 + -0x200);
    func_0x827a3b08(&stack0x00000000 + -0x280);
    func_0x827a4488(dVar28,&stack0x00000000 + -0x220,&stack0x00000000 + -0x220,
                    &stack0x00000000 + -0x280);
    func_0x827a3bb8(&stack0x00000000 + -0x220,&stack0x00000000 + -0x270);
    func_0x8279f228(&stack0x00000000 + -0x270,pfVar23);
    pfVar25 = (float *)(piVar10 + 0x1a28);
    if ((double)(float)piVar10[0x1a34] <= dVar35) {
      *(undefined8 *)(piVar10 + 0x1a28) = *(undefined8 *)pfVar23;
      *(undefined8 *)(piVar10 + 0x1a2a) = *(undefined8 *)(piVar10 + 0x1a26);
    }
    else {
      local_308 = *(longlong *)(piVar10 + 0x1a26);
      uVar18 = *(undefined8 *)pfVar23;
      dVar29 = (double)(float)((double)(float)(dVar30 - dVar34) * dVar28 + dVar34);
      dVar32 = (double)(float)((double)(float)(dVar28 * -175.0 + 180.0) * dVar31);
      local_310 = (float)((ulonglong)uVar18 >> 0x20);
      dVar30 = (double)func_0x827a47f8((double)(local_310 - (float)piVar10[0x1a28]));
      fStack_30c = (float)uVar18;
      dVar33 = (double)(float)(dVar30 * dVar29);
      dVar30 = (double)func_0x827a47f8((double)(fStack_30c - (float)piVar10[0x1a29]));
      dVar28 = (double)(float)(dVar30 * dVar29);
      dVar31 = (double)func_0x827a47f8((double)(local_308._0_4_ - (float)piVar10[0x1a2a]));
      dVar30 = -dVar32;
      dVar29 = (double)(float)(dVar31 * dVar29);
      dVar31 = dVar30;
      if ((dVar30 <= dVar33) && (dVar31 = dVar33, dVar32 < dVar33)) {
        dVar31 = dVar32;
      }
      dVar33 = dVar30;
      if ((dVar30 <= dVar28) && (dVar33 = dVar28, dVar32 < dVar28)) {
        dVar33 = dVar32;
      }
      if ((dVar30 <= dVar29) && (dVar30 = dVar29, dVar32 < dVar29)) {
        dVar30 = dVar32;
      }
      dVar31 = (double)func_0x827a47f8((double)(float)(dVar31 + (double)*pfVar25));
      *pfVar25 = (float)dVar31;
      dVar31 = (double)func_0x827a47f8((double)(float)(dVar33 + (double)(float)piVar10[0x1a29]));
      piVar10[0x1a29] = (int)(float)dVar31;
      dVar30 = (double)func_0x827a47f8((double)(float)((double)(float)piVar10[0x1a2a] + dVar30));
      piVar10[0x1a2a] = (int)(float)dVar30;
    }
    func_0x8279eb00(&stack0x00000000 + -0x270,pfVar25);
    uStack_2dc = (undefined4)uVar19;
    local_23c = uStack_2dc;
    local_238 = local_2d8._0_4_;
    local_2e0 = (float)((ulonglong)uVar19 >> 0x20);
    local_240 = local_2e0;
    altv207_13(in_vs32,auVar36);
    altv207_13(in_vs32,in_vs41);
    altv207_13(in_vs32,in_vs40);
    altv207_13(in_vs32,in_vs42);
    pfVar23 = (float *)(iVar13 + iVar12 & 0xfffffff0);
    *pfVar23 = fVar62;
    pfVar23[1] = fVar63;
    pfVar23[2] = fVar64;
    pfVar23[3] = fVar65;
    puVar5 = (undefined4 *)(iVar12 + 0x10U & 0xfffffff0);
    *puVar5 = in_register_000103b0;
    puVar5[1] = in_register_000103b4;
    puVar5[2] = in_register_000103b8;
    puVar5[3] = in_vr59;
    pfVar23 = (float *)(iVar12 + 0x20U & 0xfffffff0);
    *pfVar23 = fVar54;
    pfVar23[1] = fVar55;
    pfVar23[2] = fVar56;
    pfVar23[3] = fVar57;
    pfVar23 = (float *)(iVar13 + iVar12 + 0x30 & 0xfffffff0);
    *pfVar23 = fVar58;
    pfVar23[1] = fVar59;
    pfVar23[2] = fVar60;
    pfVar23[3] = fVar61;
    piVar16 = (int *)func_0x82221ea8(iVar15,uVar9,iVar12);
    if (piVar10[0x1a22] != 0) {
      local_308 = local_2e8;
      if (bVar6) {
        uVar2 = auVar77._0_4_;
        uVar3 = auVar77._12_4_;
        uVar4 = auVar77._8_4_;
        local_308._4_4_ = (undefined4)local_2e8;
        local_308 = CONCAT44((float)dVar35,local_308._4_4_);
        puVar5 = (undefined4 *)((uint)(auStack_1a0 + iVar13) & 0xfffffff0);
        *puVar5 = uVar2;
        puVar5[1] = uVar3;
        puVar5[2] = uVar3;
        puVar5[3] = uVar3;
        puVar5 = (undefined4 *)((uint)(auStack_190 + iVar13) & 0xfffffff0);
        *puVar5 = uVar2;
        puVar5[1] = uVar3;
        puVar5[2] = uVar3;
        puVar5[3] = uVar4;
        puVar5 = (undefined4 *)((uint)(auStack_180 + iVar13) & 0xfffffff0);
        *puVar5 = uVar2;
        puVar5[1] = uVar3;
        puVar5[2] = uVar3;
        puVar5[3] = uVar4;
        puVar5 = (undefined4 *)((uint)(auStack_170 + iVar13) & 0xfffffff0);
        *puVar5 = uVar2;
        puVar5[1] = uVar3;
        puVar5[2] = uVar3;
        puVar5[3] = uVar4;
        func_0x8279eb00(&stack0x00000000 + -0x1a0,&stack0x00000000 + -0x310);
        func_0x82254bb0(&stack0x00000000 + -0x1a0,&stack0x00000000 + -0x2c0,
                        &stack0x00000000 + -0x290);
        altv207_13(in_vs32,in_vs39);
        fVar74 = fVar74 * fVar51 + fVar75 * fVar52 + fVar76 * fVar53;
        pfVar23 = (float *)((int)&local_2e0 + iVar13 & 0xfffffff0);
        *pfVar23 = fVar74;
        pfVar23[1] = fVar74;
        pfVar23[2] = fVar74;
        pfVar23[3] = fVar74;
        dVar30 = (double)func_0x824bf0d0((double)local_2e0);
        auVar78 = vectorSplatImmediateSignedWord128(1);
        auVar82 = vectorConvertFromSignedFixedPoint128(auVar78,1);
        local_318 = CONCAT44((float)dVar35,(int)local_2b8);
        altv207_13(in_vs32,in_vs35);
        fVar74 = fVar69 * fVar69 + fVar70 * fVar70 + fVar71 * fVar71;
        auVar78 = vectorNegativeMultiplySubtractFloatingPoint(auVar37,auVar36,in_vs32);
        auVar77 = vectorMultiplyAddFloatingPoint(in_vs45,auVar78,in_vs45);
        auVar38 = vectorConditionalSelect(auVar77,in_vs42,in_vs40);
        pfVar23 = (float *)((int)&local_2e0 + iVar13 & 0xfffffff0);
        *pfVar23 = fVar74 * auVar82._0_4_;
        pfVar23[1] = fVar74 * auVar82._4_4_;
        pfVar23[2] = fVar74 * auVar82._8_4_;
        pfVar23[3] = fVar74 * auVar82._12_4_;
        if (local_2e0 <= 0.0001) goto LAB_82ba7774;
        local_230 = (float)dVar34;
        iVar11 = -0x230;
        local_29c[0] = (float)(dVar30 * 1.2732396125793457);
        auVar38 = vectorNegativeMultiplySubtractFloatingPoint(auVar38,auVar36,in_vs32);
        in_vs32 = vectorMultiplyAddFloatingPoint(auVar77,auVar38,auVar77);
        vectorConditionalSelect(in_vs32,in_vs42,auVar78);
        pfVar23 = (float *)((int)&local_2e0 + iVar13 & 0xfffffff0);
        *pfVar23 = 1.0 / SQRT(fVar74);
        pfVar23[1] = 1.0 / SQRT(fVar74);
        pfVar23[2] = 1.0 / SQRT(fVar74);
        pfVar23[3] = 1.0 / SQRT(fVar74);
        if ((double)local_29c[0] <= dVar34) {
          iVar11 = -0x29c;
        }
        local_288 = *(undefined4 *)(&stack0x00000000 + iVar11);
        fStack_284 = (float)dVar34;
        altv207_13(in_vs32,auVar78);
        altv207_13(in_vs32,in_vs42);
        pfVar23 = (float *)((uint)(local_320 + iVar13) & 0xfffffff0);
        *pfVar23 = fVar47 * fVar43;
        pfVar23[1] = fVar48 * fVar44;
        pfVar23[2] = fVar49 * fVar45;
        pfVar23[3] = fVar50 * fVar46;
      }
      else {
LAB_82ba7774:
        local_318 = CONCAT44((float)dVar35,(float)dVar34);
      }
      iVar11 = piVar10[0x1a2f];
      altv207_13(in_vs32,in_vs42);
      piVar16 = (int *)(&stack0x00000000 + -0x2e0);
      altv207_13(in_vs32,auVar36);
      altv300_21(in_vs32,in_vs39);
      fVar74 = in_vr41._0_4_;
      pfVar23 = (float *)((int)&local_2e0 + iVar13 & 0xfffffff0);
      *pfVar23 = fVar39 - in_register_000102c0;
      pfVar23[1] = fVar40 - in_register_000102c4;
      pfVar23[2] = fVar41 - in_register_000102c8;
      pfVar23[3] = fVar42 - in_vr44;
      altv207_13(in_vs32,in_vs40);
      pfVar23 = (float *)((int)&local_2e0 + iVar13 & 0xfffffff0);
      *pfVar23 = in_register_00010270 * fVar74;
      pfVar23[1] = in_register_00010274 * fVar74;
      pfVar23[2] = in_register_00010278 * fVar74;
      pfVar23[3] = in_vr39 * fVar74;
      altv207_13(in_vs32,in_vs37);
      pfVar23 = (float *)((int)&local_2e0 + iVar13 & 0xfffffff0);
      *pfVar23 = in_register_000102c0 + in_register_00010250;
      pfVar23[1] = in_register_000102c4 + in_register_00010254;
      pfVar23[2] = in_register_000102c8 + in_register_00010258;
      pfVar23[3] = in_vr44 + in_vr37;
      local_2d8 = CONCAT44(local_2d8._0_4_,iVar11);
      altv207_13(in_vs32,in_vs35);
      pfVar23 = (float *)((int)piVar10 + iVar13 + 0x68b0 & 0xfffffff0);
      *pfVar23 = in_register_00010230;
      pfVar23[1] = in_register_00010234;
      pfVar23[2] = in_register_00010238;
      pfVar23[3] = in_vr35;
    }
  }
  if (DAT_8333a138 == 0) {
    piVar16 = (int *)func_0x82b9c270(piVar10);
  }
LAB_82ba780c:
  FUN_82efd934(piVar16);
  FUN_82efd1f0();
  return;
}

