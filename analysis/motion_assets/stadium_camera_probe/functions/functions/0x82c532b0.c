// rea decompile_all
// name: entry
// address: 0x82c532b0
// body: available
// range: 0x82c532b0-0x82c534cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 901ec8eb8c8b13d8ccd8bad92f6db00f4f27ab759021f4c431e9ae225b0f984b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c534b8 to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c534cc to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stadium_camera_probe/seeds.tsv (sha256 767e25c3378249a538b8771c0be7921fbc353dcdfe2cdf061b7eb5509f7cede0: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int in_r0;
  int iVar6;
  undefined4 uVar7;
  double dVar8;
  undefined1 in_vs32 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs43 [16];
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
  undefined1 uStack_70;
  undefined1 auStack_6f [111];
  
  iVar6 = FUN_82efc8fc();
  iVar1 = *(int *)(iVar6 + 8);
  dVar8 = 0.0;
  iVar2 = *(int *)(*(int *)(iRam8344ac48 + 0x298) + 0x20);
  if (iVar2 != 0) {
    *(undefined4 *)(iVar2 + 0x88) = 0;
    iVar3 = *(int *)(iVar1 + 0x6c);
    if (((iVar3 == 3) || (iVar3 == 4)) || (iVar3 == 5)) {
      uStack_70 = 0;
      FUN_82efca20(auStack_6f,0,0x1f);
      func_0x827a0878(&uStack_70,0x20,0xffffffff8213a820,*(undefined4 *)(iVar1 + 0xb8));
      func_0x8223f540(iVar2,&uStack_70);
      uVar7 = 0;
    }
    else {
      func_0x8223f540(iVar2,0xffffffff820121d8);
      uVar7 = *(undefined4 *)(iVar1 + 0xb8);
    }
    func_0x8223dde0(dVar8,iVar2,*(undefined4 *)(iVar1 + 0xb0),*(undefined4 *)(iVar1 + 0xb4),uVar7);
    *(float *)(iVar2 + 0x1c4) = (float)dVar8;
    *(float *)(iVar2 + 0x1c8) = (float)dVar8;
    *(uint *)(iVar2 + 0x1e0) = *(uint *)(iVar2 + 0x1e0) | 2;
  }
  iVar3 = *(int *)(*(int *)(iRam8344ac48 + 0x298) + 0x24);
  if (iVar3 != 0) {
    *(undefined4 *)(iVar3 + 0x88) = 0;
    iVar4 = *(int *)(iVar1 + 0x6c);
    if (((iVar4 == 3) || (iVar4 == 4)) || (iVar4 == 5)) {
      uStack_70 = 0;
      FUN_82efca20(auStack_6f,0,0x1f);
      func_0x827a0878(&uStack_70,0x20,0xffffffff8213a810,*(undefined4 *)(iVar1 + 0xb8));
      uVar7 = 0;
    }
    else {
      func_0x8223f540(iVar3,0xffffffff820121c8);
      uVar7 = *(undefined4 *)(iVar1 + 0xb8);
    }
    func_0x8223dde0(dVar8,iVar3,*(undefined4 *)(iVar1 + 0xb0),*(undefined4 *)(iVar1 + 0xb4),uVar7);
    *(float *)(iVar3 + 0x1c8) = (float)dVar8;
    *(float *)(iVar3 + 0x1c4) = (float)dVar8;
    *(uint *)(iVar3 + 0x1e0) = *(uint *)(iVar3 + 0x1e0) | 2;
  }
  iVar4 = *(int *)(*(int *)(iRam8344ac48 + 0x298) + 4);
  if (iVar4 != 0) {
    altv207_13(in_vs32,in_vs43);
    altv207_13(in_vs43,in_vs39);
    altv207_13(in_vs43,in_vs40);
    altv207_13(in_vs43,in_vs41);
    puVar5 = (undefined4 *)(in_r0 + iVar4 + 0x270 & 0xfffffff0);
    *puVar5 = in_register_000103f0;
    puVar5[1] = in_register_000103f4;
    puVar5[2] = in_register_000103f8;
    puVar5[3] = in_vr63;
    puVar5 = (undefined4 *)(iVar4 + 0x280U & 0xfffffff0);
    *puVar5 = in_register_000103e0;
    puVar5[1] = in_register_000103e4;
    puVar5[2] = in_register_000103e8;
    puVar5[3] = in_vr62;
    puVar5 = (undefined4 *)(iVar4 + 0x290U & 0xfffffff0);
    *puVar5 = in_register_000103d0;
    puVar5[1] = in_register_000103d4;
    puVar5[2] = in_register_000103d8;
    puVar5[3] = in_vr61;
    puVar5 = (undefined4 *)(iVar4 + 0x2a0U & 0xfffffff0);
    *puVar5 = in_register_000103c0;
    puVar5[1] = in_register_000103c4;
    puVar5[2] = in_register_000103c8;
    puVar5[3] = in_vr60;
    *(undefined4 *)(iVar4 + 0x360) = *(undefined4 *)(iVar1 + 0x100);
    func_0x82bc2ce0(iVar4,2);
    uVar7 = *(undefined4 *)(iVar1 + 0xbc);
    *(int *)(iVar4 + 0x250) = iVar2;
    *(int *)(iVar4 + 0x254) = iVar3;
    *(undefined4 *)(iVar4 + 0x314) = uVar7;
    *(undefined4 *)(iVar6 + 0x50) = 1;
    FUN_82efc94c();
    return;
  }
  *(undefined4 *)(iVar6 + 0x50) = 1;
  FUN_82efc94c();
  return;
}

