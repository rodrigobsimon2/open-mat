// rea decompile_all
// name: FUN_82cba788
// address: 0x82cba788
// body: available
// range: 0x82cba788-0x82cba9ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_82cba788(int param_1,int param_2)

{
  float fVar1;
  float *pfVar2;
  undefined4 *puVar3;
  int in_r0;
  uint uVar4;
  int *piVar5;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar6 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  undefined1 auVar9 [16];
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
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  int local_90 [4];
  longlong local_80;
  undefined8 local_78;
  longlong local_70;
  undefined8 local_68;
  float local_60 [3];
  undefined4 local_54;
  undefined8 auStack_50 [2];
  undefined1 auStack_40 [16];
  undefined1 auStack_30 [16];
  undefined1 auStack_20 [16];
  
  if ((param_2 != 0) && (-1 < *(int *)(param_2 + 0x598))) {
    local_80 = *(longlong *)(param_1 + 0x50);
    local_78 = *(undefined8 *)(param_1 + 0x58);
    altv207_13(in_vs32,in_vs38);
    altv207_13(in_vs43,in_vs37);
    pfVar2 = (float *)((int)&local_70 + in_r0 & 0xfffffff0);
    *pfVar2 = in_register_000103f0 - in_register_000103e0;
    pfVar2[1] = in_register_000103f4 - in_register_000103e4;
    pfVar2[2] = in_register_000103f8 - in_register_000103e8;
    pfVar2[3] = in_vr63 - in_vr62;
    altv207_13(in_vs32,in_vs42);
    puVar3 = (undefined4 *)((int)&local_80 + in_r0 & 0xfffffff0);
    *puVar3 = in_register_000103c0;
    puVar3[1] = in_register_000103c4;
    puVar3[2] = in_register_000103c8;
    puVar3[3] = in_vr60;
    local_68 = local_78;
    local_68._0_4_ = (float)((ulonglong)local_78 >> 0x20);
    local_70._0_4_ = (float)((ulonglong)local_80 >> 0x20);
    local_68._0_4_ = local_68._0_4_ + local_70._0_4_;
    altv207_13(in_vs32,in_vs43);
    altv207_13(in_vs43,in_vs37);
    altv207_13(in_vs43,in_vs36);
    local_70 = (ulonglong)(uint)local_70._0_4_ << 0x20;
    puVar3 = (undefined4 *)((int)auStack_50 + in_r0 & 0xfffffff0);
    *puVar3 = in_register_000103b0;
    puVar3[1] = in_register_000103b4;
    puVar3[2] = in_register_000103b8;
    puVar3[3] = in_vr59;
    pfVar2 = (float *)((uint)(auStack_20 + in_r0) & 0xfffffff0);
    *pfVar2 = in_register_000103e0;
    pfVar2[1] = in_register_000103e4;
    pfVar2[2] = in_register_000103e8;
    pfVar2[3] = in_vr62;
    puVar3 = (undefined4 *)((uint)(auStack_40 + in_r0) & 0xfffffff0);
    *puVar3 = in_register_000103a0;
    puVar3[1] = in_register_000103a4;
    puVar3[2] = in_register_000103a8;
    puVar3[3] = in_vr58;
    puVar3 = (undefined4 *)((uint)(auStack_30 + in_r0) & 0xfffffff0);
    *puVar3 = in_register_00010390;
    puVar3[1] = in_register_00010394;
    puVar3[2] = in_register_00010398;
    puVar3[3] = in_vr57;
    if (local_68._0_4_ != 0.0) {
      auVar9 = vectorSplatImmediateSignedWord128(1);
      vectorSplatImmediateSignedWord128(0);
      auVar8 = vectorConvertFromSignedFixedPoint128(auVar9,1);
      local_90[0] = 1;
      altv207_13(in_vs32,in_vs43);
      local_90[1] = 2;
      fVar1 = in_register_000103f0 * in_register_000103f0 +
              in_register_000103f4 * in_register_000103f4 +
              in_register_000103f8 * in_register_000103f8;
      uVar4 = 0;
      piVar5 = local_90;
      auVar9 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,in_vs43,in_vs32);
      auVar7 = vectorMultiplyAddFloatingPoint(in_vs45,auVar9,in_vs45);
      auVar6 = vectorConditionalSelect(auVar7,in_vs42,in_vs40);
      pfVar2 = (float *)((int)local_60 + in_r0 & 0xfffffff0);
      *pfVar2 = fVar1 * auVar8._0_4_;
      pfVar2[1] = fVar1 * auVar8._4_4_;
      pfVar2[2] = fVar1 * auVar8._8_4_;
      pfVar2[3] = fVar1 * auVar8._12_4_;
      local_54 = 0;
      do {
        local_78 = auStack_50[*piVar5 * 2 + 1];
        local_80._0_4_ = (float)((ulonglong)auStack_50[*piVar5 * 2] >> 0x20);
        fVar1 = local_80._0_4_;
        local_80 = (ulonglong)(uint)local_80._0_4_ << 0x20;
        local_78._0_4_ = (float)((ulonglong)auStack_50[*piVar5 * 2 + 1] >> 0x20);
        if (local_78._0_4_ + fVar1 != 0.0) {
          altv207_13(in_vs32,in_vs43);
          fVar1 = in_register_000103f0 * in_register_000103f0 +
                  in_register_000103f4 * in_register_000103f4 +
                  in_register_000103f8 * in_register_000103f8;
          auVar8 = vectorNegativeMultiplySubtractFloatingPoint(in_vs42,in_vs43,in_vs32);
          in_vs32 = vectorMultiplyAddFloatingPoint(auVar7,auVar8,auVar7);
          vectorConditionalSelect(in_vs32,auVar6,auVar9);
          pfVar2 = (float *)((int)&local_70 + in_r0 & 0xfffffff0);
          *pfVar2 = 1.0 / SQRT(fVar1);
          pfVar2[1] = 1.0 / SQRT(fVar1);
          pfVar2[2] = 1.0 / SQRT(fVar1);
          pfVar2[3] = 1.0 / SQRT(fVar1);
          altv207_13(in_vs32,auVar9);
          goto LAB_82cba974;
        }
        uVar4 = uVar4 + 1;
        piVar5 = piVar5 + 1;
      } while (uVar4 < 2);
      altv207_13(in_vs32,in_vs43);
LAB_82cba974:
      if (uVar4 != 2) {
        altv207_13(in_vs32,in_vs43);
        fVar1 = in_register_00010350 * in_register_000103f0 +
                in_register_00010354 * in_register_000103f4 +
                in_register_00010358 * in_register_000103f8;
        pfVar2 = (float *)((int)local_60 + in_r0 & 0xfffffff0);
        *pfVar2 = fVar1;
        pfVar2[1] = fVar1;
        pfVar2[2] = fVar1;
        pfVar2[3] = fVar1;
        return local_60[0] < 0.0;
      }
    }
  }
  return 4;
}

