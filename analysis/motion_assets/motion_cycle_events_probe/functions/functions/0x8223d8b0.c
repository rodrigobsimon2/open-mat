// rea decompile_all
// name: FUN_8223d8b0
// address: 0x8223d8b0
// body: available
// range: 0x8223d8b0-0x8223dc6f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8461920107c6f3ed9fd68a676155a83c135b246d99704ebf7b64b95358379af6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_cycle_events_probe/seeds.tsv (sha256 2b80a958e3ecfd524608f41c73e6fb978c28ff17b728464aecd5f65ee674b420: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8223d8b0(undefined8 param_1,undefined8 param_2,int param_3)

{
  undefined4 uVar1;
  float *pfVar2;
  undefined4 *puVar3;
  undefined8 in_r0;
  int iVar4;
  longlong lVar5;
  int iVar6;
  int iVar7;
  longlong lVar8;
  longlong lVar9;
  undefined8 extraout_f1;
  undefined8 uVar10;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined4 in_register_00010260;
  undefined4 in_register_00010264;
  undefined4 in_register_00010268;
  undefined4 in_vr38;
  float in_register_00010280;
  float in_register_00010284;
  float in_register_00010288;
  float in_vr40;
  float in_register_000102a0;
  float in_register_000102a4;
  float in_register_000102a8;
  float in_vr42;
  float in_register_000102c0;
  float in_register_000102e0;
  float in_register_000102e4;
  float in_register_000102e8;
  float in_vr46;
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  float in_vr47;
  float in_register_00010300;
  float in_register_00010304;
  float in_register_00010308;
  float in_vr48;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  float in_register_00010340;
  undefined4 in_register_00010350;
  undefined4 in_register_00010354;
  undefined4 in_register_00010358;
  undefined4 in_vr53;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103b0;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined8 local_150;
  undefined8 local_148;
  undefined8 local_140;
  undefined8 local_138;
  undefined1 auStack_130 [64];
  undefined1 auStack_f0 [64];
  undefined1 auStack_b0 [64];
  undefined1 auStack_70 [112];
  
  iVar4 = FUN_82efc908();
  *(undefined4 *)(iVar4 + 0x84) = 1;
  uVar10 = extraout_f1;
  if (param_3 != 0) {
    iVar6 = *(int *)(iVar4 + 0x240);
    if ((iVar6 < 0) || (*(int *)(*(int *)(iVar4 + 0x20) + 0xbc) <= iVar6)) {
      iVar6 = 0;
    }
    else {
      iVar6 = *(int *)(*(int *)(iVar4 + 0x20) + 0xb8) + iVar6 * 0x50;
    }
    uVar1 = *(undefined4 *)(iVar6 + 0x30);
    if ((*(int *)(iVar4 + 0x248) != -1) && (*(int *)(iVar4 + 0x254) != -1)) {
      func_0x8223b6c8(iVar4,*(int *)(iVar4 + 0x248),uVar1,auStack_b0);
      func_0x8223b6c8(iVar4,*(undefined4 *)(iVar4 + 0x254),uVar1,auStack_70);
      func_0x8223b440(iVar4,*(undefined4 *)(iVar4 + 0x248),uVar1,auStack_130);
      func_0x8223b440(iVar4,*(undefined4 *)(iVar4 + 0x254),uVar1,auStack_f0);
      func_0x8223d7c0(uVar10,iVar4,auStack_130,auStack_b0,auStack_130);
      func_0x8223d7c0(uVar10,iVar4,auStack_f0,auStack_70,auStack_f0);
    }
  }
  iVar6 = 0;
  if (0 < *(int *)(iVar4 + 0x70)) {
    lVar8 = 0;
    lVar9 = 0;
    do {
      if ((*(char *)(*(int *)(iVar4 + 0x1dc) + iVar6) == '\0') &&
         (*(char *)(*(int *)(iVar4 + 0x54) + iVar6) == '\0')) {
        func_0x827a4488(uVar10,(ulonglong)*(uint *)(iVar4 + 0x50) + lVar8,
                        (ulonglong)*(uint *)(iVar4 + 0x100) + lVar9);
      }
      iVar6 = iVar6 + 1;
      lVar9 = lVar9 + 0x10;
      lVar8 = lVar8 + 0x50;
    } while (iVar6 < *(int *)(iVar4 + 0x70));
  }
  iVar6 = (int)in_r0;
  if ((*(int *)(iVar4 + 0x1e4) != 0) && (iVar7 = 0, 0 < *(int *)(iVar4 + 0x70))) {
    lVar8 = 0;
    lVar9 = 0;
    do {
      if ((*(char *)(*(int *)(iVar4 + 0x1dc) + iVar7) == '\0') &&
         (*(char *)(*(int *)(iVar4 + 0x54) + iVar7) == '\0')) {
        lVar5 = (ulonglong)*(uint *)(iVar4 + 0x50) + lVar8 + 0x10;
        func_0x8279e168(uVar10,lVar5,lVar5,(ulonglong)*(uint *)(iVar4 + 0x104) + lVar9);
      }
      iVar6 = (int)in_r0;
      iVar7 = iVar7 + 1;
      lVar9 = lVar9 + 0x10;
      lVar8 = lVar8 + 0x50;
    } while (iVar7 < *(int *)(iVar4 + 0x70));
  }
  if ((*(int *)(iVar4 + 0x108) == 0) || (*(int *)(iVar4 + 0x114) != 1)) {
    if (*(int *)(iVar4 + 0x1ec) != 0) {
      uVar1 = *(undefined4 *)(iVar4 + 0xbc);
      altv300_21(in_vs32,in_vs42);
      altv207_13(in_vs32,in_vs43);
      pfVar2 = (float *)((int)&local_150 + iVar6 & 0xfffffff0);
      *pfVar2 = in_register_00010330 * in_register_00010340;
      pfVar2[1] = in_register_00010334 * in_register_00010340;
      pfVar2[2] = in_register_00010338 * in_register_00010340;
      pfVar2[3] = in_vr51 * in_register_00010340;
      local_148 = CONCAT44(local_148._0_4_,uVar1);
      *(undefined8 *)(iVar4 + 0xb0) = local_150;
      *(undefined8 *)(iVar4 + 0xb8) = local_148;
      return;
    }
    local_138 = *(undefined8 *)(iVar4 + 0x208);
    local_140 = *(undefined8 *)(iVar4 + 0x200);
    altv207_13(in_vs32,in_vs43);
    altv300_21(in_vs32,in_vs42);
    altv207_13(in_vs32,in_vs35);
    altv207_13(in_vs32,in_vs39);
    pfVar2 = (float *)((int)&local_150 + iVar6 & 0xfffffff0);
    *pfVar2 = in_register_000102f0 - in_register_000102e0;
    pfVar2[1] = in_register_000102f4 - in_register_000102e4;
    pfVar2[2] = in_register_000102f8 - in_register_000102e8;
    pfVar2[3] = in_vr47 - in_vr46;
    altv207_13(in_vs32,in_vs40);
    pfVar2 = (float *)((int)&local_150 + iVar6 & 0xfffffff0);
    *pfVar2 = in_register_000102a0 * in_register_000102c0;
    pfVar2[1] = in_register_000102a4 * in_register_000102c0;
    pfVar2[2] = in_register_000102a8 * in_register_000102c0;
    pfVar2[3] = in_vr42 * in_register_000102c0;
    altv207_13(in_vs32,in_vs38);
    pfVar2 = (float *)((int)&local_150 + iVar6 & 0xfffffff0);
    *pfVar2 = in_register_00010300 + in_register_00010280;
    pfVar2[1] = in_register_00010304 + in_register_00010284;
    pfVar2[2] = in_register_00010308 + in_register_00010288;
    pfVar2[3] = in_vr48 + in_vr40;
    altv207_13(in_vs32,in_vs36);
    puVar3 = (undefined4 *)((int)&local_140 + iVar6 & 0xfffffff0);
    *puVar3 = in_register_00010260;
    puVar3[1] = in_register_00010264;
    puVar3[2] = in_register_00010268;
    puVar3[3] = in_vr38;
  }
  else {
    local_140 = *(undefined8 *)(iVar4 + 0x200);
    local_138 = *(undefined8 *)(iVar4 + 0x208);
    altv207_13(in_vs32,in_vs39);
    altv207_13(in_vs32,in_vs35);
    altv207_13(in_vs32,in_vs43);
    altv300_21(in_vs32,in_vs42);
    pfVar2 = (float *)((int)&local_150 + iVar6 & 0xfffffff0);
    *pfVar2 = in_register_000103f0 - in_register_000103d0;
    pfVar2[1] = in_register_000103f4 - in_register_000103d4;
    pfVar2[2] = in_register_000103f8 - in_register_000103d8;
    pfVar2[3] = in_vr63 - in_vr61;
    altv207_13(in_vs32,in_vs40);
    pfVar2 = (float *)((int)&local_150 + iVar6 & 0xfffffff0);
    *pfVar2 = in_register_00010390 * in_register_000103b0;
    pfVar2[1] = in_register_00010394 * in_register_000103b0;
    pfVar2[2] = in_register_00010398 * in_register_000103b0;
    pfVar2[3] = in_vr57 * in_register_000103b0;
    altv207_13(in_vs32,in_vs38);
    pfVar2 = (float *)((int)&local_150 + iVar6 & 0xfffffff0);
    *pfVar2 = in_register_000103e0 + in_register_00010370;
    pfVar2[1] = in_register_000103e4 + in_register_00010374;
    pfVar2[2] = in_register_000103e8 + in_register_00010378;
    pfVar2[3] = in_vr62 + in_vr55;
    altv207_13(in_vs32,in_vs36);
    puVar3 = (undefined4 *)((int)&local_140 + iVar6 & 0xfffffff0);
    *puVar3 = in_register_00010350;
    puVar3[1] = in_register_00010354;
    puVar3[2] = in_register_00010358;
    puVar3[3] = in_vr53;
  }
  *(undefined8 *)(iVar4 + 0xb8) = local_138;
  *(undefined8 *)(iVar4 + 0xb0) = local_140;
  return;
}

