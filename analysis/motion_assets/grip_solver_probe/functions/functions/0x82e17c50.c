// rea decompile_all
// name: FUN_82e17c50
// address: 0x82e17c50
// body: available
// range: 0x82e17c50-0x82e18113 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82e17c50(undefined8 param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  undefined4 *puVar5;
  int in_r0;
  int iVar6;
  int iVar7;
  float *pfVar8;
  float *pfVar9;
  double extraout_f1;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  undefined1 in_vs32 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar14 [16];
  undefined1 auVar15 [16];
  undefined4 in_register_00010330;
  undefined4 in_register_00010334;
  undefined4 in_register_00010338;
  undefined4 in_vr51;
  undefined4 in_register_00010340;
  undefined4 in_register_00010344;
  undefined4 in_register_00010348;
  undefined4 in_vr52;
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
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
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  float fStack_590;
  float fStack_58c;
  float fStack_588;
  float fStack_584;
  float afStack_580 [4];
  undefined1 auStack_570 [4];
  float fStack_56c;
  longlong lStack_568;
  ulonglong uStack_560;
  float fStack_558;
  undefined4 uStack_554;
  undefined4 uStack_550;
  undefined4 uStack_54c;
  undefined4 uStack_548;
  undefined4 uStack_544;
  float fStack_540;
  float fStack_53c;
  undefined8 uStack_538;
  float fStack_52c;
  float fStack_528;
  undefined1 auStack_500 [16];
  undefined1 auStack_4f0 [16];
  undefined1 auStack_4e0 [16];
  undefined1 auStack_4d0 [16];
  undefined1 auStack_4c0 [16];
  undefined1 auStack_4b0 [16];
  undefined1 auStack_4a0 [16];
  undefined1 auStack_490 [16];
  undefined1 auStack_480 [16];
  undefined1 auStack_470 [16];
  undefined1 auStack_460 [16];
  undefined1 auStack_450 [16];
  undefined1 auStack_440 [16];
  undefined1 auStack_430 [16];
  undefined1 auStack_420 [48];
  undefined1 auStack_3f0 [16];
  undefined1 auStack_3e0 [48];
  undefined1 auStack_3b0 [16];
  undefined1 auStack_3a0 [20];
  float fStack_38c;
  float fStack_388;
  undefined1 auStack_360 [64];
  undefined1 auStack_320 [64];
  undefined1 auStack_2e0 [64];
  undefined1 auStack_2a0 [64];
  undefined1 auStack_260 [64];
  undefined1 auStack_220 [64];
  undefined1 auStack_1e0 [64];
  undefined1 auStack_1a0 [64];
  undefined1 auStack_160 [64];
  undefined1 auStack_120 [288];
  
  FUN_82efc908();
  iVar6 = FUN_82efd1b8();
  dVar13 = extraout_f1;
  iVar7 = (**(code **)(*(int *)param_2 + 0x2c))(param_2);
  if (iVar7 == 2) {
    if (*(int *)(iVar6 + 8) == 2) {
      func_0x825a3750(auStack_120);
      func_0x824bc5d8(auStack_320,param_4);
      func_0x824bc5d8(auStack_2a0,param_3);
      func_0x824bc7d8(auStack_3e0,auStack_320,param_2 + 0x20);
      func_0x824bc7d8(auStack_420,auStack_2a0,param_2 + 0x60);
      altv207_13(in_vs32,in_vs41);
      puVar5 = (undefined4 *)((uint)(auStack_3b0 + in_r0) & 0xfffffff0);
      *puVar5 = in_register_00010330;
      puVar5[1] = in_register_00010334;
      puVar5[2] = in_register_00010338;
      puVar5[3] = in_vr51;
      puVar5 = (undefined4 *)((uint)(auStack_3f0 + in_r0) & 0xfffffff0);
      *puVar5 = in_register_00010330;
      puVar5[1] = in_register_00010334;
      puVar5[2] = in_register_00010338;
      puVar5[3] = in_vr51;
      func_0x824bc750(auStack_220,auStack_420);
      func_0x824bc7d8(auStack_1a0,auStack_220,auStack_3e0);
      func_0x824bc580(auStack_1a0,auStack_3a0);
      dVar10 = (double)FUN_82efda48((double)fStack_388,(double)fStack_38c);
      pfVar9 = &fStack_590;
      fStack_584 = (float)((double)(float)dVar10 - dVar13);
      fStack_58c = (float)((double)(float)dVar10 + dVar13);
      if (-3.1415927 <= fStack_584) {
        pfVar9 = &fStack_584;
      }
      fVar4 = *pfVar9;
      pfVar9 = &fStack_590;
      fStack_590 = 3.1415927;
      if (fStack_58c <= 3.1415927) {
        pfVar9 = &fStack_58c;
      }
      if (*(float *)(iVar6 + 0x10) < *pfVar9) {
        *(float *)(iVar6 + 0x10) = *pfVar9;
      }
      if (fVar4 < *(float *)(iVar6 + 0xc)) {
        *(float *)(iVar6 + 0xc) = fVar4;
      }
    }
  }
  else if ((iVar7 == 7) && (*(int *)(iVar6 + 8) == 7)) {
    func_0x825a3750(auStack_120);
    func_0x824bc5d8(auStack_2e0,param_4);
    func_0x824bc5d8(auStack_360,param_3);
    func_0x825a4ce8(param_2,auStack_450);
    auVar14 = altv207_13(in_vs32,in_vs42);
    altv207_13(in_vs32,in_vs41);
    altv207_13(in_vs32,in_vs40);
    altv207_13(in_vs32,auVar14);
    puVar5 = (undefined4 *)((uint)(auStack_500 + in_r0) & 0xfffffff0);
    *puVar5 = in_register_000103e0;
    puVar5[1] = in_register_000103e4;
    puVar5[2] = in_register_000103e8;
    puVar5[3] = in_vr62;
    puVar5 = (undefined4 *)((uint)(auStack_4f0 + in_r0) & 0xfffffff0);
    *puVar5 = in_register_000103d0;
    puVar5[1] = in_register_000103d4;
    puVar5[2] = in_register_000103d8;
    puVar5[3] = in_vr61;
    puVar5 = (undefined4 *)((uint)(auStack_4e0 + in_r0) & 0xfffffff0);
    *puVar5 = in_register_000103c0;
    puVar5[1] = in_register_000103c4;
    puVar5[2] = in_register_000103c8;
    puVar5[3] = in_vr60;
    pfVar9 = (float *)((uint)(auStack_4d0 + in_r0) & 0xfffffff0);
    *pfVar9 = in_register_000103f0;
    pfVar9[1] = in_register_000103f4;
    pfVar9[2] = in_register_000103f8;
    pfVar9[3] = in_vr63;
    func_0x824bc7d8(auStack_500,auStack_2e0,auStack_500,auStack_4f0,auStack_500,auStack_430,
                    auStack_440,auStack_450);
    func_0x825a4d10(param_2,auStack_480);
    altv207_13(in_vs32,auVar14);
    altv207_13(in_vs32,in_vs42);
    altv207_13(in_vs32,in_vs41);
    altv207_13(in_vs32,in_vs40);
    puVar5 = (undefined4 *)((uint)(auStack_4c0 + in_r0) & 0xfffffff0);
    *puVar5 = in_register_000103a0;
    puVar5[1] = in_register_000103a4;
    puVar5[2] = in_register_000103a8;
    puVar5[3] = in_vr58;
    puVar5 = (undefined4 *)((uint)(auStack_4b0 + in_r0) & 0xfffffff0);
    *puVar5 = in_register_00010390;
    puVar5[1] = in_register_00010394;
    puVar5[2] = in_register_00010398;
    puVar5[3] = in_vr57;
    puVar5 = (undefined4 *)((uint)(auStack_4a0 + in_r0) & 0xfffffff0);
    *puVar5 = in_register_00010380;
    puVar5[1] = in_register_00010384;
    puVar5[2] = in_register_00010388;
    puVar5[3] = in_vr56;
    puVar5 = (undefined4 *)((uint)(auStack_490 + in_r0) & 0xfffffff0);
    *puVar5 = in_register_000103b0;
    puVar5[1] = in_register_000103b4;
    puVar5[2] = in_register_000103b8;
    puVar5[3] = in_vr59;
    func_0x824bc7d8(auStack_4c0,auStack_360,auStack_4c0,auStack_4b0,auStack_4c0,auStack_460,
                    auStack_470,auStack_480);
    func_0x824bc750(auStack_1e0,auStack_4c0);
    func_0x824bc7d8(auStack_260,auStack_1e0,auStack_500);
    func_0x824bc580(auStack_260,&fStack_540);
    fStack_56c = fStack_53c;
    lStack_568 = uStack_538;
    dVar10 = (double)func_0x824bf0d0((double)fStack_540);
    dVar12 = (double)fStack_56c;
    dVar11 = (double)func_0x825b43a8(dVar12);
    uStack_550 = 0;
    uStack_54c = 0;
    uStack_548 = 0;
    uStack_544 = 0x3f800000;
    uStack_560 = (ulonglong)(uint)-lStack_568._0_4_;
    auVar14 = vectorSplatImmediateSignedWord128(1);
    _fStack_558 = CONCAT44((float)dVar12,uStack_554);
    vectorSplatImmediateSignedWord128(0);
    altv207_13(in_vs32,in_vs43);
    fVar4 = in_register_000103f0 * in_register_000103f0 +
            in_register_000103f4 * in_register_000103f4 +
            in_register_000103f8 * in_register_000103f8;
    auVar15 = vectorConvertFromSignedFixedPoint128(auVar14,1);
    auVar14 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
    auVar14 = vectorMultiplyAddFloatingPoint(in_vs32,auVar14,in_vs32);
    vectorConditionalSelect(auVar14,in_vs43,in_vs41);
    pfVar9 = (float *)((uint)(auStack_570 + in_r0) & 0xfffffff0);
    *pfVar9 = fVar4 * auVar15._0_4_;
    pfVar9[1] = fVar4 * auVar15._4_4_;
    pfVar9[2] = fVar4 * auVar15._8_4_;
    pfVar9[3] = fVar4 * auVar15._12_4_;
    lStack_568 = (ulonglong)(uint)lStack_568._0_4_ << 0x20;
    altv207_13(auVar14,in_vs41);
    puVar5 = (undefined4 *)((int)&uStack_560 + in_r0 & 0xfffffff0);
    *puVar5 = in_register_00010340;
    puVar5[1] = in_register_00010344;
    puVar5[2] = in_register_00010348;
    puVar5[3] = in_vr52;
    func_0x827a3e88(-dVar10,&uStack_550,&uStack_560);
    func_0x827a3bb8(&uStack_550,auStack_160);
    func_0x82221ea8(&fStack_540,auStack_160,&fStack_540);
    dVar12 = (double)FUN_82efda48((double)fStack_528,(double)fStack_52c);
    pfVar9 = afStack_580;
    if ((float)(dVar10 + dVar13) <= 3.1415927) {
      pfVar9 = &fStack_588;
    }
    afStack_580[0] = (float)(dVar11 - dVar13);
    fStack_590 = (float)((double)(float)dVar12 + dVar13);
    pfVar8 = &fStack_588;
    if (-1.5707964 <= afStack_580[0]) {
      pfVar8 = afStack_580;
    }
    fVar4 = *pfVar8;
    pfVar8 = &fStack_588;
    fStack_588 = 1.5707964;
    if ((float)(dVar11 + dVar13) <= 1.5707964) {
      pfVar8 = &fStack_58c;
    }
    fVar1 = *pfVar8;
    pfVar8 = &fStack_58c;
    fStack_58c = -3.1415927;
    if (-3.1415927 <= (float)((double)(float)dVar12 - dVar13)) {
      pfVar8 = &fStack_584;
    }
    fVar2 = *pfVar8;
    fStack_584 = 3.1415927;
    pfVar8 = &fStack_584;
    if (fStack_590 <= 3.1415927) {
      pfVar8 = &fStack_590;
    }
    fVar3 = *pfVar8;
    if (*(float *)(iVar6 + 0x1c) < *pfVar9) {
      *(float *)(iVar6 + 0x1c) = *pfVar9;
    }
    if (fVar4 < *(float *)(iVar6 + 0x14)) {
      *(float *)(iVar6 + 0x14) = fVar4;
    }
    if (*(float *)(iVar6 + 0x18) < fVar1) {
      *(float *)(iVar6 + 0x18) = fVar1;
    }
    if (fVar2 < *(float *)(iVar6 + 0xc)) {
      *(float *)(iVar6 + 0xc) = fVar2;
    }
    if (*(float *)(iVar6 + 0x10) < fVar3) {
      *(float *)(iVar6 + 0x10) = fVar3;
      FUN_82efd204();
      return;
    }
  }
  FUN_82efd204();
  return;
}

