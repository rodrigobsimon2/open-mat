// rea decompile_all
// name: entry
// address: 0x82648fe8
// body: available
// range: 0x82648fe8-0x826495e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x826495e0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
          ulonglong param_5)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  float *pfVar4;
  undefined4 *puVar5;
  int iVar6;
  float *pfVar7;
  ulonglong uVar8;
  int iVar9;
  undefined8 in_r0;
  ulonglong uVar10;
  longlong lVar11;
  uint *puVar12;
  int iVar14;
  longlong lVar13;
  longlong lVar15;
  longlong lVar16;
  ulonglong uVar17;
  int iVar18;
  int *in_r13;
  int iVar19;
  longlong lVar20;
  int iVar21;
  longlong lVar22;
  int *piVar23;
  ulonglong uVar24;
  longlong lVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  undefined1 auVar29 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 auVar30 [16];
  undefined1 auVar31 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 auVar32 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar33 [16];
  undefined1 auVar34 [16];
  undefined1 in_vs55 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  undefined1 in_vs63 [16];
  float in_register_00010000;
  float fVar35;
  float fVar36;
  float fVar37;
  float fVar38;
  float fVar39;
  float fVar40;
  float fVar41;
  float fVar42;
  float fVar43;
  float in_register_00010010;
  float in_register_00010014;
  float in_register_00010018;
  float fVar44;
  float in_register_00010050;
  float in_register_00010060;
  float in_register_00010070;
  float fVar45;
  undefined4 uVar46;
  undefined4 uVar47;
  undefined4 uVar48;
  undefined4 uVar49;
  float in_register_000100b0;
  float in_register_000100b4;
  float in_register_000100b8;
  float in_vr11;
  float fVar50;
  float fVar51;
  float fVar52;
  float in_register_000100d0;
  float in_register_00010180;
  float in_register_00010184;
  float in_register_00010188;
  float in_vr24;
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
  float fVar66;
  float fVar67;
  uint uStack_18c;
  float fStack_17c;
  float fStack_178;
  float fStack_174;
  undefined1 auStack_160 [16];
  undefined1 auStack_150 [16];
  undefined1 auStack_140 [16];
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [288];
  
  uVar10 = ZEXT48(&stack0x00000000);
  FUN_82efc8d0();
  FUN_82efd1b8();
  dVar26 = (double)FUN_82efd69c();
  iVar1 = *in_r13;
  puVar12 = (uint *)param_3;
  iVar14 = (int)param_5;
  iVar19 = *(int *)(iVar1 + 8);
  uVar8 = ((ulonglong)*puVar12 + ((ulonglong)*puVar12 & 0x7fffffff) * 2 & 0x7ffffff) * 0x20 + 0x7f &
          0xffffff80;
  uStack_18c = *(uint *)(iVar19 + 0xc);
  uVar17 = (ulonglong)uStack_18c;
  if ((*(int *)(iVar19 + 8) < (int)uVar8) ||
     ((ulonglong)*(uint *)(iVar19 + 0x10) < (uVar8 + uVar17 & 0xffffffff))) {
    uStack_18c = func_0x824be8c8(iVar19,uVar8);
    uVar17 = (ulonglong)uStack_18c;
  }
  else {
    *(int *)(iVar19 + 0xc) = (int)(uVar8 + uVar17);
  }
  func_0x82648c10(*(undefined4 *)((int)param_2 + 0x30),param_3,param_4,param_2,uVar17);
  iVar19 = 0;
  auVar29 = loadVectorLeftIndexed128(in_r0,uVar10 - 0x170);
  if (0 < (int)*puVar12) {
    iVar21 = 0;
    lVar20 = 0;
    lVar22 = uVar17 + 0x40;
    dVar27 = 0.0;
    uVar24 = param_5;
    fVar65 = in_register_00010000;
    fVar66 = in_register_00010000;
    fVar67 = in_register_00010000;
    do {
      if (puVar12[3] == 0) {
        iVar18 = 0;
LAB_82649114:
        iVar2 = *(int *)(puVar12[1] + iVar21);
        iVar18 = iVar18 * 0x30 + (int)param_4;
        dVar28 = (double)*(float *)(iVar18 + 0x1c);
        if (puVar12[4] != 0) {
          dVar28 = (double)(float)((double)*(float *)(iVar21 + puVar12[4]) * dVar28);
        }
        pfVar4 = (float *)((int)lVar22 - 0x40U & 0xfffffff0);
        fVar35 = *pfVar4;
        fVar53 = pfVar4[1];
        fVar39 = pfVar4[2];
        fVar62 = pfVar4[3];
        lVar16 = uVar10 - 0x16c;
        lVar25 = (ulonglong)*(uint *)((int)param_2 + 0x34) + lVar20;
        iVar9 = (int)lVar25;
        loadVectorLeftIndexed128(in_r0,lVar16);
        lVar15 = uVar10 - 0x188;
        auVar32 = vectorSubtractFloatingPoint(auVar29,in_vs44);
        iVar6 = (int)in_r0;
        puVar5 = (undefined4 *)(iVar6 + iVar9 + 0x20 & 0xfffffff0);
        uVar46 = *puVar5;
        uVar47 = puVar5[1];
        uVar48 = puVar5[2];
        uVar49 = puVar5[3];
        auVar31 = vectorSubtractFloatingPoint(auVar29,in_vs42);
        pfVar4 = (float *)(iVar6 + iVar9 & 0xfffffff0);
        *pfVar4 = fVar35;
        pfVar4[1] = fVar53;
        pfVar4[2] = fVar39;
        pfVar4[3] = fVar62;
        lVar13 = uVar10 - 0x184;
        loadVectorLeftIndexed128(in_r0,lVar15);
        lVar11 = uVar10 - 0x17c;
        auVar30 = loadVectorLeftIndexed128(in_r0,lVar13);
        loadVectorLeftIndexed128(in_r0,uVar10 - 0x180);
        pfVar4 = (float *)(iVar6 + iVar9 + 0x20 & 0xfffffff0);
        *pfVar4 = in_register_000100b0 * in_register_00010000;
        pfVar4[1] = in_register_000100b4 * fVar65;
        pfVar4[2] = in_register_000100b8 * fVar66;
        pfVar4[3] = in_vr11 * fVar67;
        auVar29 = vectorSubtractFloatingPoint(in_vs36,in_vs41);
        pfVar4 = (float *)(iVar2 + 0x1b0U & 0xfffffff0);
        fVar63 = pfVar4[1];
        fVar64 = pfVar4[2];
        fVar44 = pfVar4[3];
        auVar33 = vectorSubtractFloatingPoint(in_vs36,auVar29);
        vectorSubtractFloatingPoint(in_vs35,auVar33);
        pfVar7 = (float *)(iVar6 + (int)(uVar10 - 0x140) & 0xfffffff0);
        *pfVar7 = in_register_00010060 * *pfVar4 * in_register_000100d0 +
                  in_register_00010070 * fVar35 + *pfVar4 * in_register_000100d0;
        pfVar7[1] = in_register_00010060 * fVar63 * in_register_000100d0 +
                    in_register_00010070 * fVar53 + fVar63 * in_register_000100d0;
        pfVar7[2] = in_register_00010060 * fVar64 * in_register_000100d0 +
                    in_register_00010070 * fVar39 + fVar64 * in_register_000100d0;
        pfVar7[3] = in_register_00010060 * fVar44 * in_register_000100d0 +
                    in_register_00010070 * fVar62 + fVar44 * in_register_000100d0;
        fVar35 = *(float *)(iVar18 + 0x14);
        fVar53 = in_register_00010010 * in_register_00010050 *
                 in_register_00010010 * in_register_00010050 +
                 in_register_00010014 * in_register_00010050 *
                 in_register_00010014 * in_register_00010050 +
                 in_register_00010018 * in_register_00010050 *
                 in_register_00010018 * in_register_00010050;
        uVar3 = storeVectorElementWordIndexed(in_vs63,0,lVar11);
        *(undefined4 *)lVar11 = uVar3;
        if (fVar35 * fVar35 < fStack_17c) {
          in_vs44 = loadVectorLeftIndexed128(in_r0,uVar10 - 0x16c);
          auVar32 = in_vs44 >> 0x60;
          auVar32 = auVar32 & (undefined1  [16])0xffffffff | auVar32 << 0x20 | auVar32 << 0x40 |
                    auVar32 << 0x60;
        }
        in_vs41 = vectorAddFloatingPoint(auVar33,auVar29);
        puVar5 = (undefined4 *)((uint)(auStack_140 + iVar6) & 0xfffffff0);
        *puVar5 = uVar46;
        puVar5[1] = uVar47;
        puVar5[2] = uVar48;
        puVar5[3] = uVar49;
        fVar35 = in_register_00010050;
        if (dVar28 != dVar27) {
          pfVar4 = (float *)((uint)(&DAT_82068200 + iVar6) & 0xfffffff0);
          fVar44 = *pfVar4;
          fVar36 = pfVar4[1];
          fVar50 = pfVar4[2];
          fVar38 = pfVar4[3];
          lVar16 = -0x10;
          auVar34 = auVar29 & (undefined1  [16])0xffffffff | auVar29 << 0x20 |
                    (auVar29 & (undefined1  [16])0xffffffff) << 0x40 | auVar29 << 0x60;
          lVar15 = uVar10 - 400;
          fVar35 = *(float *)(iVar6 + iVar2 + 0x170 & 0xfffffff0);
          vectorMultiplyAddFloatingPoint(auVar34,auVar34,in_vs44);
          auVar33 = loadVectorLeftIndexed128(in_r0,lVar15);
          lVar13 = uVar10 - 0x178;
          auVar33 = auVar33 >> 0x60;
          in_vs63 = auVar33 & (undefined1  [16])0xffffffff | auVar33 << 0x20 | auVar33 << 0x40 |
                    auVar33 << 0x60;
          fVar64 = *(float *)(iVar18 + 0x20) * *(float *)(iVar18 + 0x20);
          in_vs44 = vectorSubtractFloatingPoint(in_vs61,in_vs62);
          auVar29 = vectorMultiplyAddFloatingPoint(auVar29,auVar32,in_vs42);
          auVar29 = vectorMultiplyAddFloatingPoint(auVar34,in_vs44,auVar29);
          auVar32 = vectorAddFloatingPoint(auVar29,auVar29);
          auVar32 = vectorAddFloatingPoint(auVar32,in_vs35);
          vectorSubtractFloatingPoint(auVar32,auVar31);
          vectorSubtractFloatingPoint(in_vs57,in_vs41);
          fVar39 = in_register_00010180 * fVar53;
          fVar62 = in_register_00010184 * fVar53;
          fVar63 = in_register_00010188 * fVar53;
          fVar53 = in_vr24 * fVar53;
          uVar3 = storeVectorElementWordIndexed(in_vs55,0,lVar13);
          *(undefined4 *)lVar13 = uVar3;
          if (fVar64 < fStack_178) {
            auVar32 = loadVectorLeftIndexed128(in_r0,uVar10 - 0x16c);
            auVar32 = auVar32 >> 0x60;
            in_vs44 = auVar32 & (undefined1  [16])0xffffffff | auVar32 << 0x20 | auVar32 << 0x40 |
                      auVar32 << 0x60;
            fVar39 = fVar39 * fVar44;
            fVar62 = fVar62 * fVar36;
            fVar63 = fVar63 * fVar50;
            fVar53 = fVar53 * fVar38;
          }
          if ((uVar24 & 0xffffffff) != 0) {
            *(float *)(iVar21 + (int)uVar24) = fStack_178 / fVar64;
          }
          vectorAddFloatingPoint(in_vs41,auVar29);
          pfVar4 = (float *)((uint)(auStack_140 + iVar6) & 0xfffffff0);
          *pfVar4 = fVar39;
          pfVar4[1] = fVar62;
          pfVar4[2] = fVar63;
          pfVar4[3] = fVar53;
        }
        fVar53 = in_register_000100d0;
        fVar54 = in_register_000100d0;
        fVar55 = in_register_000100d0;
        fVar56 = in_register_00010050;
        fVar57 = in_register_00010050;
        fVar58 = in_register_00010050;
        fVar59 = in_register_00010060;
        fVar60 = in_register_00010060;
        fVar61 = in_register_00010060;
        fVar62 = in_register_00010070;
        fVar63 = in_register_00010070;
        fVar64 = in_register_00010070;
        func_0x825a0a90(iVar2,lVar11,uVar10 - 0x140,uVar10 - 0x180,lVar13,lVar15,lVar16);
        piVar23 = (int *)(iVar2 + 0xe0);
        (**(code **)(*(int *)(iVar2 + 0xe0) + 0x40))(piVar23,uVar10 - 0x140);
        lVar11 = lVar22 + -0x30;
        func_0x82648848(iVar2 + 0x160,lVar11,uVar10 - 0x120);
        lVar25 = lVar25 + 0x10;
        func_0x82648848(lVar25,lVar11,uVar10 - 0x130);
        iVar6 = (int)in_r0;
        pfVar4 = (float *)(iVar6 + (int)lVar11 & 0xfffffff0);
        fVar36 = *pfVar4;
        fVar38 = pfVar4[1];
        fVar41 = pfVar4[2];
        fVar43 = pfVar4[3];
        pfVar4 = (float *)(iVar6 + (int)lVar25 & 0xfffffff0);
        *pfVar4 = fVar36;
        pfVar4[1] = fVar38;
        pfVar4[2] = fVar41;
        pfVar4[3] = fVar43;
        pfVar4 = (float *)((uint)(auStack_130 + iVar6) & 0xfffffff0);
        in_register_000100b0 = *pfVar4;
        in_register_000100b4 = pfVar4[1];
        in_register_000100b8 = pfVar4[2];
        in_vr11 = pfVar4[3];
        pfVar4 = (float *)((uint)(auStack_120 + iVar6) & 0xfffffff0);
        fVar39 = *pfVar4;
        fVar37 = pfVar4[1];
        fVar40 = pfVar4[2];
        fVar42 = pfVar4[3];
        fVar44 = fVar39 * in_register_00010000;
        fVar50 = fVar37 * fVar65;
        fVar51 = fVar40 * fVar66;
        fVar52 = fVar42 * fVar67;
        pfVar4 = (float *)(iVar6 + iVar9 + 0x30 & 0xfffffff0);
        *pfVar4 = in_register_000100b0 * in_register_00010000;
        pfVar4[1] = in_register_000100b4 * fVar65;
        pfVar4[2] = in_register_000100b8 * fVar66;
        pfVar4[3] = in_vr11 * fVar67;
        auVar29 = vectorSubtractFloatingPoint(in_vs42,auVar31);
        pfVar4 = (float *)(iVar2 + 0x1c0U & 0xfffffff0);
        fVar45 = *pfVar4;
        in_register_000100d0 = fVar45 * in_register_000100d0;
        fVar53 = pfVar4[1] * fVar53;
        fVar54 = pfVar4[2] * fVar54;
        fVar55 = pfVar4[3] * fVar55;
        fVar39 = in_register_00010070 * fVar39 + in_register_000100d0;
        fVar62 = fVar62 * fVar37 + fVar53;
        fVar63 = fVar63 * fVar40 + fVar54;
        fVar64 = fVar64 * fVar42 + fVar55;
        auVar32 = vectorSubtractFloatingPoint(in_vs42,auVar29);
        pfVar4 = (float *)((uint)(auStack_130 + iVar6) & 0xfffffff0);
        *pfVar4 = in_register_000100d0;
        pfVar4[1] = fVar53;
        pfVar4[2] = fVar54;
        pfVar4[3] = fVar55;
        in_register_000100d0 = in_register_00010060 * in_register_000100d0 + fVar39;
        auVar29 = vectorSubtractFloatingPoint(in_vs44,auVar32);
        pfVar4 = (float *)((uint)(auStack_150 + iVar6) & 0xfffffff0);
        *pfVar4 = in_register_000100d0;
        pfVar4[1] = fVar59 * fVar53 + fVar62;
        pfVar4[2] = fVar60 * fVar54 + fVar63;
        pfVar4[3] = fVar61 * fVar55 + fVar64;
        fVar53 = *(float *)(iVar18 + 0x18);
        pfVar4 = (float *)((uint)(auStack_120 + iVar6) & 0xfffffff0);
        *pfVar4 = fVar39;
        pfVar4[1] = fVar62;
        pfVar4[2] = fVar63;
        pfVar4[3] = fVar64;
        fVar39 = fVar39 * in_register_00010050;
        fVar62 = fVar62 * fVar56;
        fVar63 = fVar63 * fVar57;
        fVar64 = fVar64 * fVar58;
        in_register_00010060 = fVar39 * fVar39 + fVar62 * fVar62 + fVar63 * fVar63;
        uVar3 = storeVectorElementWordIndexed(auVar30,0,uVar10 - 0x174);
        *(undefined4 *)(uVar10 - 0x174) = uVar3;
        if (fVar53 * fVar53 < fStack_174) {
          in_vs44 = loadVectorLeftIndexed128(in_r0,uVar10 - 0x16c);
          fVar39 = fVar39 * in_register_000100b0;
          fVar62 = fVar62 * in_register_000100b4;
          fVar63 = fVar63 * in_register_000100b8;
          fVar64 = fVar64 * in_vr11;
        }
        auVar29 = vectorAddFloatingPoint(auVar32,auVar29);
        pfVar4 = (float *)((uint)(auStack_150 + iVar6) & 0xfffffff0);
        *pfVar4 = fVar39;
        pfVar4[1] = fVar62;
        pfVar4[2] = fVar63;
        pfVar4[3] = fVar64;
        in_register_00010070 = fVar45;
        if (dVar28 != dVar27) {
          func_0x82648848(iVar2 + 0x160,lVar22,uVar10 - 0x160);
          fVar53 = *(float *)(iVar18 + 0x24) * *(float *)(iVar18 + 0x24);
          iVar18 = (int)in_r0;
          pfVar4 = (float *)((uint)(auStack_160 + iVar18) & 0xfffffff0);
          in_register_000100b0 = *pfVar4;
          in_register_000100b4 = pfVar4[1];
          in_register_000100b8 = pfVar4[2];
          in_vr11 = pfVar4[3];
          in_register_000100d0 = *(float *)((uint)(auStack_150 + iVar18) & 0xfffffff0);
          auVar30 = loadVectorLeftIndexed128(in_r0,uVar10 - 400);
          auVar29 = auVar30 >> 0x60;
          in_vs44 = auVar29 & (undefined1  [16])0xffffffff | auVar29 << 0x20 | auVar29 << 0x40 |
                    auVar29 << 0x60;
          in_vs41 = vectorSubtractFloatingPoint(in_vs42,auVar32);
          fVar36 = fVar36 * fVar44;
          fVar38 = fVar38 * fVar50;
          fVar41 = fVar41 * fVar51;
          fVar43 = fVar43 * fVar52;
          pfVar4 = (float *)((uint)(auStack_160 + iVar18) & 0xfffffff0);
          *pfVar4 = fVar36;
          pfVar4[1] = fVar38;
          pfVar4[2] = fVar41;
          pfVar4[3] = fVar43;
          uVar3 = storeVectorElementWordIndexed(auVar31,0,uVar10 - 0x170);
          *(undefined4 *)(uVar10 - 0x170) = uVar3;
          if (fVar53 < (float)(1.0 / dVar26)) {
            in_vs44 = loadVectorLeftIndexed128(in_r0,uVar10 - 0x16c);
            fVar36 = fVar36 * in_register_000100b0;
            fVar38 = fVar38 * in_register_000100b4;
            fVar41 = fVar41 * in_register_000100b8;
            fVar43 = fVar43 * in_vr11;
            pfVar4 = (float *)((uint)(auStack_160 + iVar18) & 0xfffffff0);
            *pfVar4 = fVar36;
            pfVar4[1] = fVar38;
            pfVar4[2] = fVar41;
            pfVar4[3] = fVar43;
          }
          if (iVar14 != 0) {
            *(float *)(iVar21 + iVar14) =
                 (float)(1.0 / dVar26) / fVar53 + *(float *)(iVar21 + iVar14);
          }
          auVar29 = vectorAddFloatingPoint(auVar32,auVar30);
          pfVar4 = (float *)((uint)(auStack_150 + iVar18) & 0xfffffff0);
          *pfVar4 = fVar36;
          pfVar4[1] = fVar38;
          pfVar4[2] = fVar41;
          pfVar4[3] = fVar43;
        }
        func_0x825a0a90(iVar2);
        (**(code **)(*piVar23 + 0x44))(piVar23,uVar10 - 0x150);
        uVar17 = (ulonglong)uStack_18c;
        uVar24 = param_5 & 0xffffffff;
        in_register_00010050 = fVar35;
      }
      else {
        iVar18 = *(int *)(iVar21 + puVar12[3]);
        if (iVar18 != -1) goto LAB_82649114;
      }
      iVar19 = iVar19 + 1;
      lVar22 = lVar22 + 0x60;
      lVar20 = lVar20 + 0x40;
      iVar21 = iVar21 + 4;
    } while (iVar19 < (int)*puVar12);
  }
  iVar1 = *(int *)(iVar1 + 8);
  if (((*(int *)(iVar1 + 8) < (int)uVar8) ||
      (((uVar8 + 0xf & 0xfffffff0) + uVar17 & 0xffffffff) != (ulonglong)*(uint *)(iVar1 + 0xc))) ||
     (*(uint *)(iVar1 + 0x14) == uVar17)) {
    func_0x824bebf0(iVar1,uVar17);
  }
  else {
    *(int *)(iVar1 + 0xc) = (int)uVar17;
  }
  FUN_82efd934();
  FUN_82efd204();
  FUN_82efc920();
  return;
}

