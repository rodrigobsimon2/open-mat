// rea decompile_all
// name: FUN_82d685f0
// address: 0x82d685f0
// body: available
// range: 0x82d685f0-0x82d688d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82d685f0(undefined8 param_1,undefined8 *param_2)

{
  float *pfVar1;
  undefined4 *puVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  int in_r0;
  int *piVar9;
  int iVar10;
  int iVar11;
  undefined1 in_vs32 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs59 [16];
  undefined1 auVar12 [16];
  undefined1 in_vs60 [16];
  undefined1 auVar13 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar14 [16];
  undefined1 auVar15 [16];
  undefined4 in_register_00010340;
  undefined4 in_register_00010344;
  undefined4 in_register_00010348;
  undefined4 in_vr52;
  undefined4 in_register_00010350;
  undefined4 in_register_00010354;
  undefined4 in_register_00010358;
  undefined4 in_vr53;
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  undefined4 in_register_00010370;
  undefined4 in_register_00010374;
  undefined4 in_register_00010378;
  undefined4 in_vr55;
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
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined1 auStack_60 [12];
  undefined4 local_54;
  undefined1 local_50 [8];
  undefined8 local_48;
  
  piVar9 = (int *)FUN_82efc900();
  if (piVar9 != (int *)0x0) {
    local_80._0_4_ = (float)((ulonglong)*param_2 >> 0x20);
    local_80._4_4_ = (float)*param_2;
    fVar8 = 0.5;
    local_70._4_4_ = (float)*(undefined8 *)(piVar9 + 0x14);
    fVar4 = -0.5;
    local_78._0_4_ = (float)((ulonglong)param_2[1] >> 0x20);
    fVar5 = fVar8;
    if (local_78._0_4_ < 0.0) {
      fVar5 = fVar4;
    }
    fVar3 = fVar8;
    if (local_80._0_4_ < 0.0) {
      fVar3 = fVar4;
    }
    local_70._0_4_ = (float)((ulonglong)*(undefined8 *)(piVar9 + 0x14) >> 0x20);
    fVar6 = fVar8;
    if (local_80._4_4_ < 0.0) {
      fVar6 = fVar4;
    }
    fVar7 = fVar8;
    if (local_70._4_4_ < 0.0) {
      fVar7 = fVar4;
    }
    local_68._0_4_ = (float)((ulonglong)*(undefined8 *)(piVar9 + 0x16) >> 0x20);
    fVar5 = (float)(longlong)(local_78._0_4_ * 32768.0 + fVar5) * 3.0517578e-05;
    local_78 = CONCAT44(fVar5,(int)param_2[1]);
    fVar3 = (float)(longlong)(local_80._0_4_ * 32768.0 + fVar3) * 3.0517578e-05;
    local_68._0_4_ = local_68._0_4_ + fVar5;
    local_70._0_4_ = local_70._0_4_ + fVar3;
    local_80 = CONCAT44(fVar3,(float)(longlong)(local_80._4_4_ * 32768.0 + fVar6) * 3.0517578e-05);
    fVar5 = fVar8;
    if (local_68._0_4_ < 0.0) {
      fVar5 = fVar4;
    }
    fVar3 = (float)(longlong)(local_70._4_4_ * 32768.0 + fVar7) * 3.0517578e-05;
    *(undefined8 *)(piVar9 + 0xf88) = local_80;
    if (local_70._0_4_ < 0.0) {
      fVar8 = fVar4;
    }
    *(undefined8 *)(piVar9 + 0xf8a) = local_78;
    piVar9[0x15] = (int)fVar3;
    fVar4 = (float)(longlong)(local_68._0_4_ * 32768.0 + fVar5) * 3.0517578e-05;
    local_68._4_4_ = (undefined4)*(undefined8 *)(piVar9 + 0x16);
    local_68 = CONCAT44(fVar4,local_68._4_4_);
    piVar9[0x16] = (int)fVar4;
    fVar4 = (float)(longlong)(local_70._0_4_ * 32768.0 + fVar8) * 3.0517578e-05;
    local_70 = CONCAT44(fVar4,fVar3);
    piVar9[0x14] = (int)fVar4;
    *(undefined8 *)(piVar9 + 0xf7c) = local_70;
    *(undefined8 *)(piVar9 + 0xf7e) = local_68;
    func_0x82756648(piVar9,&local_80);
    (**(code **)(*(int *)piVar9[0x2fd] + 4))((int *)piVar9[0x2fd],0xffffffffffffffff);
    iVar10 = (**(code **)(*piVar9 + 4))(piVar9,0xffffffffffffffff);
    iVar11 = piVar9[0x2fd];
    local_68 = *(undefined8 *)(iVar10 + 0x38);
    auVar15 = altv207_13(in_vs61,in_vs62);
    auVar14 = altv207_13(in_vs32,in_vs42);
    pfVar1 = (float *)((uint)(auStack_60 + in_r0) & 0xfffffff0);
    *pfVar1 = in_register_000103e0 - in_register_000103f0;
    pfVar1[1] = in_register_000103e4 - in_register_000103f4;
    pfVar1[2] = in_register_000103e8 - in_register_000103f8;
    pfVar1[3] = in_vr62 - in_vr63;
    local_54 = local_68._4_4_;
    auVar13 = altv207_13(in_vs32,in_vs60);
    puVar2 = (undefined4 *)((int)&local_70 + in_r0 & 0xfffffff0);
    *puVar2 = in_register_000103c0;
    puVar2[1] = in_register_000103c4;
    puVar2[2] = in_register_000103c8;
    puVar2[3] = in_vr60;
    local_48 = local_68;
    func_0x82756648(iVar11,local_50);
    (**(code **)(*piVar9 + 4))(piVar9,0xffffffffffffffff);
    iVar11 = (**(code **)(*(int *)piVar9[0x2fd] + 4))((int *)piVar9[0x2fd],0xffffffffffffffff);
    auVar12 = altv207_13(in_vs32,in_vs59);
    altv207_13(auVar12,auVar14);
    altv207_13(auVar12,auVar13);
    altv207_13(auVar12,in_vs61);
    puVar2 = (undefined4 *)(in_r0 + iVar11 & 0xfffffff0);
    *puVar2 = in_register_000103b0;
    puVar2[1] = in_register_000103b4;
    puVar2[2] = in_register_000103b8;
    puVar2[3] = in_vr59;
    puVar2 = (undefined4 *)(iVar11 + 0x10U & 0xfffffff0);
    *puVar2 = in_register_00010390;
    puVar2[1] = in_register_00010394;
    puVar2[2] = in_register_00010398;
    puVar2[3] = in_vr57;
    puVar2 = (undefined4 *)(iVar11 + 0x20U & 0xfffffff0);
    *puVar2 = in_register_00010380;
    puVar2[1] = in_register_00010384;
    puVar2[2] = in_register_00010388;
    puVar2[3] = in_vr56;
    puVar2 = (undefined4 *)(iVar11 + 0x30U & 0xfffffff0);
    *puVar2 = in_register_000103a0;
    puVar2[1] = in_register_000103a4;
    puVar2[2] = in_register_000103a8;
    puVar2[3] = in_vr58;
    (**(code **)(*piVar9 + 8))(piVar9,0xffffffffffffffff);
    iVar11 = (**(code **)(*(int *)piVar9[0x2fd] + 8))((int *)piVar9[0x2fd],0xffffffffffffffff);
    altv207_13(in_vs32,auVar15);
    altv207_13(auVar15,auVar13);
    altv207_13(auVar15,in_vs61);
    altv207_13(auVar15,auVar14);
    puVar2 = (undefined4 *)(in_r0 + iVar11 & 0xfffffff0);
    *puVar2 = in_register_00010370;
    puVar2[1] = in_register_00010374;
    puVar2[2] = in_register_00010378;
    puVar2[3] = in_vr55;
    puVar2 = (undefined4 *)(iVar11 + 0x10U & 0xfffffff0);
    *puVar2 = in_register_00010360;
    puVar2[1] = in_register_00010364;
    puVar2[2] = in_register_00010368;
    puVar2[3] = in_vr54;
    puVar2 = (undefined4 *)(iVar11 + 0x20U & 0xfffffff0);
    *puVar2 = in_register_00010350;
    puVar2[1] = in_register_00010354;
    puVar2[2] = in_register_00010358;
    puVar2[3] = in_vr53;
    puVar2 = (undefined4 *)(iVar11 + 0x30U & 0xfffffff0);
    *puVar2 = in_register_00010340;
    puVar2[1] = in_register_00010344;
    puVar2[2] = in_register_00010348;
    puVar2[3] = in_vr52;
  }
  return;
}

