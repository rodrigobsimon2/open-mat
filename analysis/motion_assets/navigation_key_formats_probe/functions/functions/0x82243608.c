// rea decompile_all
// name: FUN_82243608
// address: 0x82243608
// body: available
// range: 0x82243608-0x8224380f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82243608(undefined8 param_1,uint *param_2,ulonglong param_3,undefined8 *param_4)

{
  uint uVar1;
  uint uVar2;
  float fVar3;
  undefined4 *puVar4;
  float *pfVar5;
  int iVar6;
  int in_r0;
  undefined8 uVar7;
  undefined8 uVar8;
  longlong lVar9;
  undefined1 in_vs32 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_vr53;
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
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined1 auStack_60 [16];
  undefined1 auStack_50 [16];
  float afStack_40 [16];
  
  FUN_82efc904();
  uVar1 = *param_2;
  uVar2 = param_2[1];
  altv207_13(in_vs32,in_vs41);
  puVar4 = (undefined4 *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
  *puVar4 = in_register_000103f0;
  puVar4[1] = in_register_000103f4;
  puVar4[2] = in_register_000103f8;
  puVar4[3] = in_vr63;
  lVar9 = (param_3 & 0x3fffffff) * 4 + (ulonglong)uVar1;
  puVar4 = (undefined4 *)((int)&uStack_70 + in_r0 & 0xfffffff0);
  *puVar4 = in_register_000103f0;
  puVar4[1] = in_register_000103f4;
  puVar4[2] = in_register_000103f8;
  puVar4[3] = in_vr63;
  puVar4 = (undefined4 *)((int)&uStack_80 + in_r0 & 0xfffffff0);
  *puVar4 = in_register_000103f0;
  puVar4[1] = in_register_000103f4;
  puVar4[2] = in_register_000103f8;
  puVar4[3] = in_vr63;
  puVar4 = (undefined4 *)((uint)(auStack_60 + in_r0) & 0xfffffff0);
  *puVar4 = in_register_000103f0;
  puVar4[1] = in_register_000103f4;
  puVar4[2] = in_register_000103f8;
  puVar4[3] = in_vr63;
  func_0x8223edc8(&uStack_70,lVar9);
  iVar6 = (int)param_3;
  if (iVar6 + 1 < (int)uVar2) {
    func_0x8223edc8(&uStack_80,lVar9 + 4);
    uVar7 = CONCAT44(uStack_68,uStack_64);
    uVar8 = CONCAT44(uStack_70,uStack_6c);
  }
  else {
    uStack_80 = CONCAT44(uStack_70,uStack_6c);
    uStack_78 = CONCAT44(uStack_68,uStack_64);
    uVar7 = uStack_78;
    uVar8 = uStack_80;
  }
  if (iVar6 == 0) {
    *param_4 = uVar8;
    param_4[1] = uVar7;
    param_4[2] = uStack_80;
    param_4[3] = uStack_78;
    param_4[4] = uVar8;
    param_4[5] = uVar7;
    param_4[6] = uStack_80;
    param_4[7] = uStack_78;
    return;
  }
  if (0 < iVar6) {
    func_0x8223edc8(auStack_50,lVar9 + -4);
  }
  if ((int)(param_3 + 2) < (int)uVar2) {
    func_0x8223edc8(auStack_60,(param_3 + 2 & 0x3fffffff) * 4 + (ulonglong)uVar1);
  }
  altv207_13(in_vs32,in_vs43);
  altv207_13(in_vs32,in_vs42);
  fVar3 = in_register_000103a0 * in_register_000103b0 + in_register_000103a4 * in_register_000103b4
          + in_register_000103a8 * in_register_000103b8 + in_vr58 * in_vr59;
  pfVar5 = (float *)((int)afStack_40 + in_r0 & 0xfffffff0);
  *pfVar5 = fVar3;
  pfVar5[1] = fVar3;
  pfVar5[2] = fVar3;
  pfVar5[3] = fVar3;
  altv207_13(in_vs32,in_vs43);
  altv207_13(in_vs32,in_vs42);
  fVar3 = in_register_00010370 * in_register_00010380 + in_register_00010374 * in_register_00010384
          + in_register_00010378 * in_register_00010388 + in_vr55 * in_vr56;
  pfVar5 = (float *)((int)afStack_40 + in_r0 & 0xfffffff0);
  *pfVar5 = fVar3;
  pfVar5[1] = fVar3;
  pfVar5[2] = fVar3;
  pfVar5[3] = fVar3;
  altv207_13(in_vs32,in_vs43);
  altv207_13(in_vs32,in_vs42);
  fVar3 = in_register_00010350 * in_register_00010340 + in_register_00010354 * in_register_00010344
          + in_register_00010358 * in_register_00010348 + in_vr53 * in_vr52;
  pfVar5 = (float *)((int)afStack_40 + in_r0 & 0xfffffff0);
  *pfVar5 = fVar3;
  pfVar5[1] = fVar3;
  pfVar5[2] = fVar3;
  pfVar5[3] = fVar3;
  if (afStack_40[0] < 0.0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

