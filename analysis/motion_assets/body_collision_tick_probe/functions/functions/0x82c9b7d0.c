// rea decompile_all
// name: FUN_82c9b7d0
// address: 0x82c9b7d0
// body: available
// range: 0x82c9b7d0-0x82c9bb7f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c9b7d0(void)

{
  undefined4 *puVar1;
  int in_r0;
  int *piVar2;
  int *piVar3;
  int iVar4;
  undefined8 uVar5;
  undefined1 in_vs32 [16];
  undefined1 in_vs57 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  undefined1 in_vs60 [16];
  undefined1 auVar8 [16];
  undefined1 in_vs61 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined4 in_register_000102c0;
  undefined4 in_register_000102c4;
  undefined4 in_register_000102c8;
  undefined4 in_vr44;
  undefined4 in_register_000102d0;
  undefined4 in_register_000102d4;
  undefined4 in_register_000102d8;
  undefined4 in_vr45;
  undefined4 in_register_000102e0;
  undefined4 in_register_000102e4;
  undefined4 in_register_000102e8;
  undefined4 in_vr46;
  undefined4 in_register_000102f0;
  undefined4 in_register_000102f4;
  undefined4 in_register_000102f8;
  undefined4 in_vr47;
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
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  
  piVar2 = (int *)FUN_82efc8fc();
  piVar2[0xbb6] = 0;
  if ((piVar2[0xb74] != 0) && (piVar2[0x154c] == 0)) {
    piVar3 = (int *)func_0x82ecfa28();
    iVar4 = func_0x82ecfa48();
    if (iVar4 != 0) {
      uVar5 = func_0x82c53af0(piVar3);
      if ((piVar3[9] == 0) && (piVar3[0x16] == 0)) {
        (**(code **)(*piVar3 + 0x5c))(piVar3,piVar2);
      }
      func_0x82e63208(0x3ff0000000000000,piVar2[0x1d2e]);
      func_0x82e73f78(uVar5,piVar2[0x1d2f]);
      func_0x82e73bf0(uVar5,piVar2[0x1d30]);
      func_0x82c7ef58(uVar5,piVar2[0x3b0]);
      func_0x82c177e8(uVar5,piVar2[0x3b1]);
      if ((int *)piVar2[0x3b2] != (int *)0x0) {
        (**(code **)(*(int *)piVar2[0x3b2] + 0x10))(uVar5);
      }
      (**(code **)(*piVar3 + 0x40))(piVar3,piVar2);
      (**(code **)(*piVar2 + 4))(piVar2,0xffffffffffffffff);
      iVar4 = (**(code **)(*piVar2 + 8))(piVar2,0xffffffffffffffff);
      altv207_13(in_vs32,in_vs57);
      auVar10 = altv207_13(in_vs57,in_vs60);
      auVar9 = altv207_13(in_vs57,in_vs61);
      auVar8 = altv207_13(in_vs57,auVar10);
      puVar1 = (undefined4 *)(in_r0 + iVar4 & 0xfffffff0);
      *puVar1 = in_register_000103f0;
      puVar1[1] = in_register_000103f4;
      puVar1[2] = in_register_000103f8;
      puVar1[3] = in_vr63;
      puVar1 = (undefined4 *)(iVar4 + 0x10U & 0xfffffff0);
      *puVar1 = in_register_000103e0;
      puVar1[1] = in_register_000103e4;
      puVar1[2] = in_register_000103e8;
      puVar1[3] = in_vr62;
      puVar1 = (undefined4 *)(iVar4 + 0x20U & 0xfffffff0);
      *puVar1 = in_register_000103d0;
      puVar1[1] = in_register_000103d4;
      puVar1[2] = in_register_000103d8;
      puVar1[3] = in_vr61;
      puVar1 = (undefined4 *)(iVar4 + 0x30U & 0xfffffff0);
      *puVar1 = in_register_000103c0;
      puVar1[1] = in_register_000103c4;
      puVar1[2] = in_register_000103c8;
      puVar1[3] = in_vr60;
      (**(code **)(*piVar2 + 4))(piVar2,0xffffffffffffffff);
      iVar4 = (**(code **)(*(int *)piVar2[0x2fd] + 4))((int *)piVar2[0x2fd],0xffffffffffffffff);
      auVar7 = altv207_13(in_vs32,in_vs57);
      altv207_13(in_vs57,auVar8);
      auVar6 = altv207_13(in_vs57,auVar9);
      altv207_13(auVar6,auVar10);
      puVar1 = (undefined4 *)(in_r0 + iVar4 & 0xfffffff0);
      *puVar1 = in_register_000103b0;
      puVar1[1] = in_register_000103b4;
      puVar1[2] = in_register_000103b8;
      puVar1[3] = in_vr59;
      puVar1 = (undefined4 *)(iVar4 + 0x10U & 0xfffffff0);
      *puVar1 = in_register_000103a0;
      puVar1[1] = in_register_000103a4;
      puVar1[2] = in_register_000103a8;
      puVar1[3] = in_vr58;
      puVar1 = (undefined4 *)(iVar4 + 0x20U & 0xfffffff0);
      *puVar1 = in_register_00010390;
      puVar1[1] = in_register_00010394;
      puVar1[2] = in_register_00010398;
      puVar1[3] = in_vr57;
      puVar1 = (undefined4 *)(iVar4 + 0x30U & 0xfffffff0);
      *puVar1 = in_register_00010380;
      puVar1[1] = in_register_00010384;
      puVar1[2] = in_register_00010388;
      puVar1[3] = in_vr56;
      (**(code **)(*piVar2 + 8))(piVar2,0xffffffffffffffff);
      iVar4 = (**(code **)(*(int *)piVar2[0x2fd] + 8))((int *)piVar2[0x2fd],0xffffffffffffffff);
      altv207_13(in_vs32,auVar6);
      altv207_13(auVar6,auVar8);
      altv207_13(auVar6,auVar9);
      altv207_13(auVar6,auVar10);
      puVar1 = (undefined4 *)(in_r0 + iVar4 & 0xfffffff0);
      *puVar1 = in_register_00010370;
      puVar1[1] = in_register_00010374;
      puVar1[2] = in_register_00010378;
      puVar1[3] = in_vr55;
      puVar1 = (undefined4 *)(iVar4 + 0x10U & 0xfffffff0);
      *puVar1 = in_register_00010360;
      puVar1[1] = in_register_00010364;
      puVar1[2] = in_register_00010368;
      puVar1[3] = in_vr54;
      puVar1 = (undefined4 *)(iVar4 + 0x20U & 0xfffffff0);
      *puVar1 = in_register_00010350;
      puVar1[1] = in_register_00010354;
      puVar1[2] = in_register_00010358;
      puVar1[3] = in_vr53;
      puVar1 = (undefined4 *)(iVar4 + 0x30U & 0xfffffff0);
      *puVar1 = in_register_00010340;
      puVar1[1] = in_register_00010344;
      puVar1[2] = in_register_00010348;
      puVar1[3] = in_vr52;
      (**(code **)(*piVar3 + 0x44))(piVar3,piVar2);
      func_0x822489e8(piVar2[0x2fd]);
      if (piVar2[0x30d] != 0) {
        func_0x82238ee8();
      }
      piVar2[0x1ca6] = 0;
      (**(code **)(*piVar2 + 0x18))(piVar2);
      func_0x82b57118(piVar2);
      (**(code **)(*piVar3 + 0x48))(piVar3,piVar2);
      func_0x822489e8(piVar2[0x2fd]);
      (**(code **)(*(int *)piVar2[0x2fd] + 4))((int *)piVar2[0x2fd],0xffffffffffffffff);
      iVar4 = (**(code **)(*piVar2 + 4))(piVar2,0xffffffffffffffff);
      altv207_13(in_vs32,auVar7);
      altv207_13(auVar7,auVar8);
      altv207_13(auVar7,auVar9);
      altv207_13(auVar7,auVar10);
      puVar1 = (undefined4 *)(iVar4 + 0x30U & 0xfffffff0);
      *puVar1 = in_register_00010300;
      puVar1[1] = in_register_00010304;
      puVar1[2] = in_register_00010308;
      puVar1[3] = in_vr48;
      puVar1 = (undefined4 *)(in_r0 + iVar4 & 0xfffffff0);
      *puVar1 = in_register_00010330;
      puVar1[1] = in_register_00010334;
      puVar1[2] = in_register_00010338;
      puVar1[3] = in_vr51;
      puVar1 = (undefined4 *)(iVar4 + 0x10U & 0xfffffff0);
      *puVar1 = in_register_00010320;
      puVar1[1] = in_register_00010324;
      puVar1[2] = in_register_00010328;
      puVar1[3] = in_vr50;
      puVar1 = (undefined4 *)(iVar4 + 0x20U & 0xfffffff0);
      *puVar1 = in_register_00010310;
      puVar1[1] = in_register_00010314;
      puVar1[2] = in_register_00010318;
      puVar1[3] = in_vr49;
      (**(code **)(*(int *)piVar2[0x2fd] + 8))((int *)piVar2[0x2fd],0xffffffffffffffff);
      iVar4 = (**(code **)(*piVar2 + 8))(piVar2,0xffffffffffffffff);
      altv207_13(in_vs32,auVar7);
      altv207_13(auVar7,auVar8);
      altv207_13(auVar7,auVar9);
      altv207_13(auVar7,auVar10);
      puVar1 = (undefined4 *)(in_r0 + iVar4 & 0xfffffff0);
      *puVar1 = in_register_000102f0;
      puVar1[1] = in_register_000102f4;
      puVar1[2] = in_register_000102f8;
      puVar1[3] = in_vr47;
      puVar1 = (undefined4 *)(iVar4 + 0x10U & 0xfffffff0);
      *puVar1 = in_register_000102e0;
      puVar1[1] = in_register_000102e4;
      puVar1[2] = in_register_000102e8;
      puVar1[3] = in_vr46;
      puVar1 = (undefined4 *)(iVar4 + 0x20U & 0xfffffff0);
      *puVar1 = in_register_000102d0;
      puVar1[1] = in_register_000102d4;
      puVar1[2] = in_register_000102d8;
      puVar1[3] = in_vr45;
      puVar1 = (undefined4 *)(iVar4 + 0x30U & 0xfffffff0);
      *puVar1 = in_register_000102c0;
      puVar1[1] = in_register_000102c4;
      puVar1[2] = in_register_000102c8;
      puVar1[3] = in_vr44;
      if (piVar2[0x30d] != 0) {
        func_0x822395d0();
      }
      piVar2[0x1ca6] = 1;
      (**(code **)(*piVar2 + 0x10))(piVar2);
      (**(code **)(*(int *)piVar2[0x1c8a] + 4))();
      if (piVar2[0x3b9] != 0) {
        func_0x82b69d28();
      }
      func_0x82d67408(piVar2);
      if (*(int *)(DAT_83574a08 + 0x3e2c) == 0) {
        func_0x82b5fe78(piVar2);
      }
    }
  }
  return;
}

