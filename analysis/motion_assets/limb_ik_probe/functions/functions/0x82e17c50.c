// rea decompile_all
// name: FUN_82e17c50
// address: 0x82e17c50
// body: available
// range: 0x82e17c50-0x82e17eaf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0530d65d02b0d1ffc0597cffc97e7f1064e07c598c3304b2d4040188dd9c509e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/limb_ik_probe/seeds.tsv (sha256 46890a32751cea1e9eb32d2e9be911c7f14806accd341b62bb550085465a20d2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82e17c50(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  float fVar1;
  undefined4 *puVar2;
  float *pfVar3;
  int in_r0;
  int iVar4;
  int iVar5;
  double dVar6;
  double dVar7;
  undefined1 in_vs32 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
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
  undefined1 auStack_570 [4];
  float fStack_56c;
  longlong lStack_568;
  undefined4 uStack_560;
  float fStack_55c;
  float fStack_558;
  undefined4 uStack_550;
  undefined4 uStack_54c;
  undefined4 uStack_548;
  undefined4 uStack_544;
  float fStack_540;
  float fStack_53c;
  undefined8 uStack_538;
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
  undefined1 auStack_430 [208];
  undefined1 auStack_360 [128];
  undefined1 auStack_2e0 [128];
  undefined1 auStack_260 [128];
  undefined1 auStack_1e0 [128];
  undefined1 auStack_160 [64];
  undefined1 auStack_120 [288];
  
  FUN_82efc908();
  iVar4 = FUN_82efd1b8();
  iVar5 = (**(code **)(*(int *)param_2 + 0x2c))(param_2);
  if (iVar5 == 2) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((iVar5 == 7) && (*(int *)(iVar4 + 8) == 7)) {
    func_0x825a3750(auStack_120);
    func_0x824bc5d8(auStack_2e0,param_4);
    func_0x824bc5d8(auStack_360,param_3);
    func_0x825a4ce8(param_2,auStack_450);
    auVar8 = altv207_13(in_vs32,in_vs42);
    altv207_13(in_vs32,in_vs41);
    altv207_13(in_vs32,in_vs40);
    altv207_13(in_vs32,auVar8);
    puVar2 = (undefined4 *)((uint)(auStack_500 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_000103e0;
    puVar2[1] = in_register_000103e4;
    puVar2[2] = in_register_000103e8;
    puVar2[3] = in_vr62;
    puVar2 = (undefined4 *)((uint)(auStack_4f0 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_000103d0;
    puVar2[1] = in_register_000103d4;
    puVar2[2] = in_register_000103d8;
    puVar2[3] = in_vr61;
    puVar2 = (undefined4 *)((uint)(auStack_4e0 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_000103c0;
    puVar2[1] = in_register_000103c4;
    puVar2[2] = in_register_000103c8;
    puVar2[3] = in_vr60;
    pfVar3 = (float *)((uint)(auStack_4d0 + in_r0) & 0xfffffff0);
    *pfVar3 = in_register_000103f0;
    pfVar3[1] = in_register_000103f4;
    pfVar3[2] = in_register_000103f8;
    pfVar3[3] = in_vr63;
    func_0x824bc7d8(auStack_500,auStack_2e0,auStack_500,auStack_4f0,auStack_500,auStack_430,
                    auStack_440,auStack_450);
    func_0x825a4d10(param_2,auStack_480);
    altv207_13(in_vs32,auVar8);
    altv207_13(in_vs32,in_vs42);
    altv207_13(in_vs32,in_vs41);
    altv207_13(in_vs32,in_vs40);
    puVar2 = (undefined4 *)((uint)(auStack_4c0 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_000103a0;
    puVar2[1] = in_register_000103a4;
    puVar2[2] = in_register_000103a8;
    puVar2[3] = in_vr58;
    puVar2 = (undefined4 *)((uint)(auStack_4b0 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_00010390;
    puVar2[1] = in_register_00010394;
    puVar2[2] = in_register_00010398;
    puVar2[3] = in_vr57;
    puVar2 = (undefined4 *)((uint)(auStack_4a0 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_00010380;
    puVar2[1] = in_register_00010384;
    puVar2[2] = in_register_00010388;
    puVar2[3] = in_vr56;
    puVar2 = (undefined4 *)((uint)(auStack_490 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_000103b0;
    puVar2[1] = in_register_000103b4;
    puVar2[2] = in_register_000103b8;
    puVar2[3] = in_vr59;
    func_0x824bc7d8(auStack_4c0,auStack_360,auStack_4c0,auStack_4b0,auStack_4c0,auStack_460,
                    auStack_470,auStack_480);
    func_0x824bc750(auStack_1e0,auStack_4c0);
    func_0x824bc7d8(auStack_260,auStack_1e0,auStack_500);
    func_0x824bc580(auStack_260,&fStack_540);
    fStack_56c = fStack_53c;
    lStack_568 = uStack_538;
    dVar6 = (double)func_0x824bf0d0((double)fStack_540);
    dVar7 = (double)fStack_56c;
    func_0x825b43a8(dVar7);
    uStack_550 = 0;
    uStack_54c = 0;
    uStack_548 = 0;
    uStack_544 = 0x3f800000;
    fStack_55c = -lStack_568._0_4_;
    uStack_560 = 0;
    auVar8 = vectorSplatImmediateSignedWord128(1);
    fStack_558 = (float)dVar7;
    vectorSplatImmediateSignedWord128(0);
    altv207_13(in_vs32,in_vs43);
    fVar1 = in_register_000103f0 * in_register_000103f0 +
            in_register_000103f4 * in_register_000103f4 +
            in_register_000103f8 * in_register_000103f8;
    auVar9 = vectorConvertFromSignedFixedPoint128(auVar8,1);
    auVar8 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
    auVar8 = vectorMultiplyAddFloatingPoint(in_vs32,auVar8,in_vs32);
    vectorConditionalSelect(auVar8,in_vs43,in_vs41);
    pfVar3 = (float *)((uint)(auStack_570 + in_r0) & 0xfffffff0);
    *pfVar3 = fVar1 * auVar9._0_4_;
    pfVar3[1] = fVar1 * auVar9._4_4_;
    pfVar3[2] = fVar1 * auVar9._8_4_;
    pfVar3[3] = fVar1 * auVar9._12_4_;
    lStack_568 = (ulonglong)(uint)lStack_568._0_4_ << 0x20;
    altv207_13(auVar8,in_vs41);
    puVar2 = (undefined4 *)((int)&uStack_560 + in_r0 & 0xfffffff0);
    *puVar2 = in_register_00010340;
    puVar2[1] = in_register_00010344;
    puVar2[2] = in_register_00010348;
    puVar2[3] = in_vr52;
    func_0x827a3e88(-dVar6,&uStack_550,&uStack_560);
    func_0x827a3bb8(&uStack_550,auStack_160);
    func_0x82221ea8(&fStack_540,auStack_160,&fStack_540);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

