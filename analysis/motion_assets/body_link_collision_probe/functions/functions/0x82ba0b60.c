// rea decompile_all
// name: FUN_82ba0b60
// address: 0x82ba0b60
// body: available
// range: 0x82ba0b60-0x82ba0ddf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba0b60(void)

{
  float *pfVar1;
  undefined4 *puVar2;
  int in_r0;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined1 in_vs32 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar6 [16];
  undefined1 in_vs60 [16];
  undefined1 auVar7 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined4 in_register_00010300;
  undefined4 in_register_00010304;
  undefined4 in_register_00010308;
  undefined4 in_vr48;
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
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined4 local_80 [4];
  undefined1 local_70 [8];
  undefined8 local_68;
  undefined1 auStack_60 [12];
  undefined4 local_54;
  undefined1 local_50 [8];
  undefined8 local_48;
  
  piVar3 = (int *)FUN_82efc900();
  FUN_82b9d410(piVar3,0,1);
  FUN_82b9d410(piVar3,1,1);
  FUN_82b9d410(piVar3,2,1);
  FUN_82b9d410(piVar3,3,1);
  func_0x822489e8(piVar3[0x2fd]);
  if (0.0 < (float)piVar3[0xfd8]) {
    piVar3[0xfd8] = (int)-(DAT_833c80f0 * DAT_8333a044 - (float)piVar3[0xfd8]);
  }
  if (((0.0 < (float)piVar3[0xfd8]) || (DAT_8333a0dc == 0)) && (piVar3[0x30d] != 0)) {
    func_0x822395d0();
  }
  local_80[0] = 0;
  func_0x82b9c3b8(piVar3);
  (**(code **)(*piVar3 + 0x1d4))(local_70,piVar3,local_80);
  (**(code **)(*(int *)piVar3[0x2fd] + 4))((int *)piVar3[0x2fd],0xffffffffffffffff);
  iVar4 = (**(code **)(*piVar3 + 4))(piVar3,0xffffffffffffffff);
  iVar5 = piVar3[0x2fd];
  local_68 = *(undefined8 *)(iVar4 + 0x38);
  auVar9 = altv207_13(in_vs61,in_vs62);
  auVar8 = altv207_13(in_vs32,in_vs41);
  pfVar1 = (float *)((uint)(auStack_60 + in_r0) & 0xfffffff0);
  *pfVar1 = in_register_000103e0 - in_register_000103f0;
  pfVar1[1] = in_register_000103e4 - in_register_000103f4;
  pfVar1[2] = in_register_000103e8 - in_register_000103f8;
  pfVar1[3] = in_vr62 - in_vr63;
  local_54 = local_68._4_4_;
  auVar7 = altv207_13(in_vs32,in_vs60);
  puVar2 = (undefined4 *)((uint)(local_70 + in_r0) & 0xfffffff0);
  *puVar2 = in_register_000103c0;
  puVar2[1] = in_register_000103c4;
  puVar2[2] = in_register_000103c8;
  puVar2[3] = in_vr60;
  local_48 = local_68;
  func_0x82756648(iVar5,local_50);
  iVar5 = piVar3[0x1bb3];
  auVar6 = altv207_13(auVar9,in_vs40);
  altv207_13(in_vs32,in_vs43);
  local_54 = *(undefined4 *)(iVar5 + 0xcc);
  pfVar1 = (float *)((uint)(auStack_60 + in_r0) & 0xfffffff0);
  *pfVar1 = in_register_000103a0 + in_register_000103b0;
  pfVar1[1] = in_register_000103a4 + in_register_000103b4;
  pfVar1[2] = in_register_000103a8 + in_register_000103b8;
  pfVar1[3] = in_vr58 + in_vr59;
  altv207_13(in_vs32,in_vs38);
  puVar2 = (undefined4 *)(in_r0 + iVar5 + 0xc0 & 0xfffffff0);
  *puVar2 = in_register_00010380;
  puVar2[1] = in_register_00010384;
  puVar2[2] = in_register_00010388;
  puVar2[3] = in_vr56;
  (**(code **)(*piVar3 + 4))(piVar3,0xffffffffffffffff,*piVar3,auStack_60,auStack_60,0x3e20);
  iVar5 = (**(code **)(*(int *)piVar3[0x2fd] + 4))((int *)piVar3[0x2fd],0xffffffffffffffff);
  altv207_13(in_vs32,auVar6);
  altv207_13(auVar6,auVar8);
  altv207_13(auVar6,auVar7);
  altv207_13(auVar6,in_vs61);
  puVar2 = (undefined4 *)(in_r0 + iVar5 & 0xfffffff0);
  *puVar2 = in_register_00010370;
  puVar2[1] = in_register_00010374;
  puVar2[2] = in_register_00010378;
  puVar2[3] = in_vr55;
  puVar2 = (undefined4 *)(iVar5 + 0x10U & 0xfffffff0);
  *puVar2 = in_register_00010350;
  puVar2[1] = in_register_00010354;
  puVar2[2] = in_register_00010358;
  puVar2[3] = in_vr53;
  puVar2 = (undefined4 *)(iVar5 + 0x20U & 0xfffffff0);
  *puVar2 = in_register_00010340;
  puVar2[1] = in_register_00010344;
  puVar2[2] = in_register_00010348;
  puVar2[3] = in_vr52;
  puVar2 = (undefined4 *)(iVar5 + 0x30U & 0xfffffff0);
  *puVar2 = in_register_00010360;
  puVar2[1] = in_register_00010364;
  puVar2[2] = in_register_00010368;
  puVar2[3] = in_vr54;
  (**(code **)(*piVar3 + 8))(piVar3,0xffffffffffffffff);
  iVar5 = (**(code **)(*(int *)piVar3[0x2fd] + 8))((int *)piVar3[0x2fd],0xffffffffffffffff);
  altv207_13(in_vs32,auVar9);
  altv207_13(auVar9,auVar7);
  altv207_13(auVar9,in_vs61);
  altv207_13(auVar9,auVar8);
  puVar2 = (undefined4 *)(in_r0 + iVar5 & 0xfffffff0);
  *puVar2 = in_register_00010330;
  puVar2[1] = in_register_00010334;
  puVar2[2] = in_register_00010338;
  puVar2[3] = in_vr51;
  puVar2 = (undefined4 *)(iVar5 + 0x10U & 0xfffffff0);
  *puVar2 = in_register_00010320;
  puVar2[1] = in_register_00010324;
  puVar2[2] = in_register_00010328;
  puVar2[3] = in_vr50;
  puVar2 = (undefined4 *)(iVar5 + 0x20U & 0xfffffff0);
  *puVar2 = in_register_00010310;
  puVar2[1] = in_register_00010314;
  puVar2[2] = in_register_00010318;
  puVar2[3] = in_vr49;
  puVar2 = (undefined4 *)(iVar5 + 0x30U & 0xfffffff0);
  *puVar2 = in_register_00010300;
  puVar2[1] = in_register_00010304;
  puVar2[2] = in_register_00010308;
  puVar2[3] = in_vr48;
  return;
}

