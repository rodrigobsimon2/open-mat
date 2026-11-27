// rea decompile_all
// name: FUN_82be0148
// address: 0x82be0148
// body: available
// range: 0x82be0148-0x82be036b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82be0368 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be0148(void)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined8 in_r0;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  undefined1 in_vs32 [16];
  undefined1 in_vs46 [16];
  undefined1 in_vs47 [16];
  undefined1 in_vs48 [16];
  undefined1 in_vs49 [16];
  undefined1 in_vs50 [16];
  undefined1 in_vs51 [16];
  undefined1 in_vs52 [16];
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined1 in_vs59 [16];
  undefined1 auVar10 [16];
  undefined1 auVar11 [16];
  undefined1 in_vs63 [16];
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
  int local_b0;
  uint local_ac;
  
  iVar3 = FUN_82efc8d0();
  iVar5 = 0;
  if (DAT_83574a08 != 0) {
    local_ac = 0;
    iVar3 = iVar3 + 0x30;
    local_b0 = 0x1a4;
    iVar4 = DAT_83574a08;
    do {
      if ((((-1 < (int)local_ac) && ((int)local_ac < 10)) &&
          (piVar6 = *(int **)(local_b0 + iVar4 + -0x28), piVar6 != (int *)0x0)) ||
         ((local_ac < 10 && (piVar6 = *(int **)(local_b0 + iVar4), piVar6 != (int *)0x0)))) {
        if (*(int *)(iVar3 + -0x30) == 0) break;
        *(undefined4 *)(iVar3 + -0x30) = 0;
        func_0x82754e60(piVar6,*(undefined4 *)(iVar3 + -0x28),*(undefined4 *)(iVar3 + -0x24));
        iVar4 = (**(code **)(*piVar6 + 4))(piVar6,0xffffffffffffffff);
        in_vs63 = altv207_13(in_vs32,in_vs63);
        altv207_13(in_vs63,in_vs46);
        auVar11 = altv207_13(in_vs63,in_vs47);
        auVar10 = altv207_13(in_vs63,in_vs59);
        puVar1 = (undefined4 *)((int)in_r0 + iVar4 & 0xfffffff0);
        *puVar1 = in_register_000103e0;
        puVar1[1] = in_register_000103e4;
        puVar1[2] = in_register_000103e8;
        puVar1[3] = in_vr62;
        puVar1 = (undefined4 *)(iVar4 + 0x10U & 0xfffffff0);
        *puVar1 = in_register_000103d0;
        puVar1[1] = in_register_000103d4;
        puVar1[2] = in_register_000103d8;
        puVar1[3] = in_vr61;
        puVar1 = (undefined4 *)(iVar4 + 0x20U & 0xfffffff0);
        *puVar1 = in_register_000103f0;
        puVar1[1] = in_register_000103f4;
        puVar1[2] = in_register_000103f8;
        puVar1[3] = in_vr63;
        puVar1 = (undefined4 *)(iVar4 + 0x30U & 0xfffffff0);
        *puVar1 = in_register_000103c0;
        puVar1[1] = in_register_000103c4;
        puVar1[2] = in_register_000103c8;
        puVar1[3] = in_vr60;
        iVar4 = (**(code **)(*piVar6 + 8))(piVar6,0xffffffffffffffff);
        in_vs59 = altv207_13(in_vs63,auVar10);
        altv207_13(in_vs63,auVar11);
        auVar9 = altv207_13(in_vs63,in_vs48);
        auVar8 = altv207_13(in_vs63,in_vs49);
        puVar1 = (undefined4 *)((int)in_r0 + iVar4 & 0xfffffff0);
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
        iVar4 = (**(code **)(*(int *)piVar6[0x2ec] + 4))((int *)piVar6[0x2ec],0xffffffffffffffff);
        auVar7 = altv207_13(in_vs63,in_vs50);
        auVar11 = altv207_13(in_vs63,in_vs51);
        auVar10 = altv207_13(in_vs63,in_vs52);
        in_vs52 = altv207_13(in_vs63,auVar10);
        puVar1 = (undefined4 *)((int)in_r0 + iVar4 & 0xfffffff0);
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
        iVar4 = (**(code **)(*(int *)piVar6[0x2ec] + 8))((int *)piVar6[0x2ec],0xffffffffffffffff);
        in_vs51 = altv207_13(in_vs63,auVar11);
        in_vs50 = altv207_13(in_vs63,auVar7);
        iVar5 = iVar5 + 1;
        in_vs49 = altv207_13(in_vs63,auVar8);
        in_vs48 = altv207_13(in_vs63,auVar9);
        puVar1 = (undefined4 *)((int)in_r0 + iVar4 & 0xfffffff0);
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
        puVar1 = (undefined4 *)(iVar4 + 0x30U & 0xfffffff0);
        *puVar1 = in_register_00010300;
        puVar1[1] = in_register_00010304;
        puVar1[2] = in_register_00010308;
        puVar1[3] = in_vr48;
        iVar4 = *(int *)(iVar3 + 0xe0);
        piVar6[0x2fd] = iVar4;
        piVar6[0x2ff] = iVar4;
        iVar4 = *(int *)(iVar3 + 0xe4);
        piVar6[0x2fe] = iVar4;
        piVar6[0x30c] = iVar4;
        piVar6[0x30d] = *(int *)(iVar3 + 0xe8);
        piVar2 = (int *)(iVar3 + 0xec);
        iVar3 = iVar3 + 0x120;
        piVar6[0x3ba] = *piVar2;
        iVar4 = DAT_83574a08;
        if (9 < iVar5) break;
      }
      local_b0 = local_b0 + 4;
      local_ac = local_ac + 1;
    } while (local_b0 < 0x1cc);
  }
  FUN_82efc920();
  return;
}

