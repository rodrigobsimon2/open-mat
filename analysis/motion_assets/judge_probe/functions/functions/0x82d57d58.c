// rea decompile_all
// name: FUN_82d57d58
// address: 0x82d57d58
// body: available
// range: 0x82d57d58-0x82d582d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d582d0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82d57d58(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  int *piVar8;
  float *pfVar9;
  undefined4 *puVar10;
  undefined8 uVar11;
  undefined8 in_r0;
  int iVar12;
  undefined1 *puVar13;
  undefined8 *puVar14;
  int *piVar15;
  undefined8 uVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  longlong lVar20;
  int iVar21;
  int iVar22;
  longlong lVar23;
  ulonglong uVar24;
  undefined8 uVar25;
  ulonglong uVar26;
  bool bVar27;
  undefined1 in_vs32 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs55 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs62 [16];
  undefined4 in_register_00010310;
  undefined4 in_register_00010314;
  undefined4 in_register_00010318;
  undefined4 in_vr49;
  undefined4 in_register_00010320;
  undefined4 in_register_00010324;
  undefined4 in_register_00010328;
  undefined4 in_vr50;
  undefined4 in_register_00010330;
  undefined4 in_register_00010334;
  undefined4 in_register_00010338;
  undefined4 in_vr51;
  undefined4 in_register_00010340;
  undefined4 in_register_00010344;
  undefined4 in_register_00010348;
  undefined4 in_vr52;
  undefined4 in_register_00010350;
  undefined4 in_register_00010354;
  undefined4 in_register_00010358;
  undefined4 in_vr53;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_000103a0;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 local_240 [8];
  undefined4 local_238;
  undefined4 local_234;
  int local_230;
  int local_22c;
  int local_228;
  int local_224;
  undefined8 local_220;
  undefined8 local_218;
  undefined1 local_210 [8];
  undefined8 local_208;
  undefined1 auStack_200 [16];
  undefined1 auStack_1f0 [16];
  undefined1 auStack_1e0 [16];
  undefined1 local_1d0 [8];
  undefined4 local_1c8;
  undefined4 uStack_1c4;
  undefined1 auStack_1c0 [4];
  int *local_1bc;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined1 auStack_1a0 [4];
  int *local_19c;
  undefined4 local_190;
  undefined4 local_18c;
  undefined1 auStack_180 [4];
  int *local_17c;
  undefined4 local_170;
  undefined4 local_16c;
  undefined1 auStack_150 [4];
  int *local_14c;
  undefined4 local_140;
  undefined4 local_13c;
  undefined1 auStack_120 [4];
  int *local_11c;
  undefined1 auStack_100 [4];
  int *local_fc;
  undefined1 auStack_e0 [4];
  int *local_dc;
  undefined1 auStack_c0 [4];
  int *local_bc;
  
  uVar11 = local_220;
  iVar12 = FUN_82efc8d0();
  piVar8 = (int *)param_2;
  local_230 = piVar8[8];
  local_228 = piVar8[10];
  local_224 = piVar8[0xb];
  local_22c = piVar8[7];
  iVar1 = piVar8[0x25];
  uVar25 = *(undefined8 *)(iVar12 + 0x28);
  if (iVar1 == 0) {
    (**(code **)(*piVar8 + 100))(param_2,1,0);
  }
  (**(code **)(*piVar8 + 0x10))(param_2,6,0);
  (**(code **)(*piVar8 + 0x14))(param_2,0xf0,0);
  (**(code **)(*piVar8 + 4))(param_2,1,0);
  (**(code **)(*piVar8 + 8))(param_2,5,0);
  (**(code **)(*piVar8 + 0x94))(param_2,0,0,0);
  if (*(int *)(iVar12 + 0xec) == 0) {
    local_13c = 0;
    puVar13 = auStack_150;
    local_140 = 0xffff;
    uVar16 = 0xffffffff8214f5dc;
    local_14c = piVar8;
  }
  else {
    local_16c = 0;
    puVar13 = auStack_180;
    local_170 = 0xffff;
    uVar16 = 0xffffffff8214f5f0;
    local_17c = piVar8;
  }
  func_0x8277edc0(puVar13,iVar12 + 0x30,uVar16,0,0);
  local_1b0 = 0xffff;
  local_1ac = 0;
  local_1bc = piVar8;
  func_0x8277f2e8(auStack_1c0,uVar25);
  piVar15 = (int *)0x0;
  puVar14 = (undefined8 *)func_0x82c42300(local_210,0xffffffff83541fe0,0);
  local_218 = puVar14[1];
  local_220._0_4_ = (float)((ulonglong)*puVar14 >> 0x20);
  if ((((local_220._0_4_ != *(float *)(iVar12 + 0x100)) ||
       (local_220._4_4_ = (float)*puVar14, local_220._4_4_ != *(float *)(iVar12 + 0x104))) ||
      (local_218._0_4_ = (float)((ulonglong)local_218 >> 0x20),
      bVar27 = local_218._0_4_ != *(float *)(iVar12 + 0x108), bVar27)) &&
     (piVar15 = (int *)func_0x8273aed0(DAT_833b98b8,1), piVar15 != (int *)0x0)) {
    altv207_13(in_vs32,in_vs62);
    altv207_13(in_vs32,in_vs42);
    fVar4 = in_register_000103e0 - in_register_000103f0;
    fVar5 = in_register_000103e4 - in_register_000103f4;
    fVar6 = in_register_000103e8 - in_register_000103f8;
    fVar7 = in_vr62 - in_vr63;
    altv207_13(in_vs32,in_vs43);
    altv207_13(in_vs32,in_vs40);
    iVar22 = (int)in_r0;
    pfVar9 = (float *)((uint)(local_1d0 + iVar22) & 0xfffffff0);
    *pfVar9 = in_register_000103c0;
    pfVar9[1] = in_register_000103c4;
    pfVar9[2] = in_register_000103c8;
    pfVar9[3] = in_vr60;
    local_208 = CONCAT44(local_1c8,uStack_1c4);
    pfVar9 = (float *)((uint)(auStack_200 + iVar22) & 0xfffffff0);
    *pfVar9 = in_register_000103f0;
    pfVar9[1] = in_register_000103f4;
    pfVar9[2] = in_register_000103f8;
    pfVar9[3] = in_vr63;
    pfVar9 = (float *)((uint)(local_240 + iVar22) & 0xfffffff0);
    *pfVar9 = fVar4;
    pfVar9[1] = fVar5;
    pfVar9[2] = fVar6;
    pfVar9[3] = fVar7;
    altv207_13(in_vs32,in_vs59);
    altv207_13(in_vs32,in_vs42);
    altv207_13(in_vs32,in_vs41);
    pfVar9 = (float *)((uint)(auStack_1f0 + iVar22) & 0xfffffff0);
    *pfVar9 = in_register_000103e0;
    pfVar9[1] = in_register_000103e4;
    pfVar9[2] = in_register_000103e8;
    pfVar9[3] = in_vr62;
    pfVar9 = (float *)((uint)(auStack_1e0 + iVar22) & 0xfffffff0);
    *pfVar9 = fVar4;
    pfVar9[1] = fVar5;
    pfVar9[2] = fVar6;
    pfVar9[3] = fVar7;
    altv300_21(in_vs32,in_vs58);
    pfVar9 = (float *)((int)piVar15 + iVar22 + 0xf0 & 0xfffffff0);
    *pfVar9 = in_register_000103f0;
    pfVar9[1] = in_register_000103f4;
    pfVar9[2] = in_register_000103f8;
    pfVar9[3] = in_vr63;
    pfVar9 = (float *)((int)piVar15 + iVar22 + 0x100 & 0xfffffff0);
    *pfVar9 = in_register_000103e0;
    pfVar9[1] = in_register_000103e4;
    pfVar9[2] = in_register_000103e8;
    pfVar9[3] = in_vr62;
    pfVar9 = (float *)((int)piVar15 + iVar22 + 0x110 & 0xfffffff0);
    *pfVar9 = fVar4;
    pfVar9[1] = fVar5;
    pfVar9[2] = fVar6;
    pfVar9[3] = fVar7;
    pfVar9 = (float *)((uint)(local_240 + iVar22) & 0xfffffff0);
    *pfVar9 = in_register_000103b0 * in_register_000103a0;
    pfVar9[1] = in_register_000103b4 * in_register_000103a0;
    pfVar9[2] = in_register_000103b8 * in_register_000103a0;
    pfVar9[3] = in_vr59 * in_register_000103a0;
    altv207_13(in_vs32,in_vs55);
    pfVar9 = (float *)((uint)(local_240 + iVar22) & 0xfffffff0);
    *pfVar9 = in_register_000103c0 + in_register_00010370;
    pfVar9[1] = in_register_000103c4 + in_register_00010374;
    pfVar9[2] = in_register_000103c8 + in_register_00010378;
    pfVar9[3] = in_vr60 + in_vr55;
    local_1c8 = local_238;
    altv207_13(in_vs32,in_vs38);
    puVar10 = (undefined4 *)((int)piVar15 + iVar22 + 0x120 & 0xfffffff0);
    *puVar10 = in_register_00010350;
    puVar10[1] = in_register_00010354;
    puVar10[2] = in_register_00010358;
    puVar10[3] = in_vr53;
    local_234 = uStack_1c4;
    (**(code **)(*piVar15 + 0x1c))(piVar15,*piVar15,local_210,local_1d0);
    func_0x8273ea90(DAT_833c7ce0,param_2,piVar15);
  }
  iVar22 = (int)in_r0;
  uVar19 = (ulonglong)*(uint *)(iVar12 + 4);
  *(undefined8 *)(iVar12 + 0x100) = uVar11;
  *(undefined8 *)(iVar12 + 0x108) = local_218;
  if (0 < (int)*(uint *)(iVar12 + 4)) {
    iVar21 = 0;
    do {
      uVar2 = *(uint *)(iVar12 + 0xc);
      uVar26 = (ulonglong)uVar2;
      trapWord(6,uVar26,0);
      uVar3 = *(uint *)(iVar21 + *(int *)(iVar12 + 0x1c));
      trapWord(5,uVar26 & ~((((ulonglong)uVar3 & 0x7fffffff) << 1 | (ulonglong)(uVar3 >> 0x1f)) - 1)
               ,0xffff);
      local_bc = piVar8;
      func_0x8277f088(auStack_c0,*(undefined4 *)(*(int *)(iVar12 + 0x3c) + iVar21));
      uVar24 = 0;
      if (0 < (int)uVar2) {
        iVar22 = 0;
        lVar20 = 0;
        do {
          if ((int)uVar3 <= (int)lVar20) break;
          uVar18 = (ulonglong)uVar3 - (longlong)((int)uVar3 / (int)uVar2) * (longlong)(int)uVar2;
          uVar17 = (((ulonglong)uVar3 & 0x7fffffff) << 1 | (ulonglong)(uVar3 >> 0x1f)) - 1;
          trapWord(6,uVar26,0);
          trapWord(5,uVar26 & ~uVar17,0xffff);
          lVar23 = (((~(uVar18 ^ uVar24) & 0xffffffff) >> 0x1f) + (ulonglong)(uVar18 <= uVar24) & 1)
                   + (longlong)((int)uVar3 / (int)uVar2);
          if (0 < lVar23) {
            local_dc = piVar8;
            func_0x8277eb20(auStack_e0,*(undefined4 *)(iVar12 + 0x60 + iVar22),0,uVar24 - uVar18,
                            uVar17);
            local_fc = piVar8;
            func_0x8277ef98(auStack_100,0,
                            *(undefined4 *)(*(int *)(*(int *)(iVar12 + 0x38) + iVar21) + iVar22),0,
                            0x10);
            local_11c = piVar8;
            func_0x8277f140(auStack_120,0xd,0,0,lVar23);
          }
          uVar24 = uVar24 + 1;
          lVar20 = lVar20 + (int)uVar3 / (int)uVar2;
          iVar22 = iVar22 + 4;
        } while ((int)uVar24 < (int)uVar2);
      }
      iVar22 = (int)in_r0;
      uVar19 = uVar19 - 1;
      iVar21 = iVar21 + 4;
    } while (uVar19 != 0);
  }
  local_190 = 0xffff;
  local_18c = 0;
  local_19c = piVar8;
  func_0x8277ee88(auStack_1a0,iVar12 + 0x30);
  if (piVar15 != (int *)0x0) {
    local_1c8 = local_208._0_4_;
    altv207_13(in_vs32,in_vs42);
    altv207_13(in_vs32,in_vs40);
    altv207_13(in_vs32,in_vs39);
    altv207_13(in_vs32,in_vs41);
    puVar10 = (undefined4 *)((uint)(piVar15 + 0x40) & 0xfffffff0);
    *puVar10 = in_register_00010330;
    puVar10[1] = in_register_00010334;
    puVar10[2] = in_register_00010338;
    puVar10[3] = in_vr51;
    puVar10 = (undefined4 *)((uint)(piVar15 + 0x44) & 0xfffffff0);
    *puVar10 = in_register_00010320;
    puVar10[1] = in_register_00010324;
    puVar10[2] = in_register_00010328;
    puVar10[3] = in_vr50;
    puVar10 = (undefined4 *)((uint)(piVar15 + 0x48) & 0xfffffff0);
    *puVar10 = in_register_00010340;
    puVar10[1] = in_register_00010344;
    puVar10[2] = in_register_00010348;
    puVar10[3] = in_vr52;
    puVar10 = (undefined4 *)((int)piVar15 + iVar22 + 0xf0 & 0xfffffff0);
    *puVar10 = in_register_00010310;
    puVar10[1] = in_register_00010314;
    puVar10[2] = in_register_00010318;
    puVar10[3] = in_vr49;
    (**(code **)(*piVar15 + 0x1c))(piVar15);
    func_0x8273ea90(DAT_833c7ce0,param_2,piVar15);
  }
  (**(code **)(*piVar8 + 0x94))(param_2,0,1,0);
  (**(code **)(*piVar8 + 100))(param_2,iVar1,0);
  (**(code **)(*piVar8 + 0x10))(param_2,local_228,0);
  (**(code **)(*piVar8 + 0x14))(param_2,local_224,0);
  (**(code **)(*piVar8 + 4))(param_2,local_22c,0);
  (**(code **)(*piVar8 + 8))(param_2,local_230,0);
  FUN_82efc920(1);
  return;
}

