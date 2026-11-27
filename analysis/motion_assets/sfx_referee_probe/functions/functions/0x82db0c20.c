// rea decompile_all
// name: FUN_82db0c20
// address: 0x82db0c20
// body: available
// range: 0x82db0c20-0x82db0f0f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82db0c20(undefined8 param_1,undefined8 param_2,int param_3,undefined4 param_4)

{
  int *piVar1;
  undefined4 *puVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  undefined8 uVar2;
  longlong lVar3;
  undefined8 uVar8;
  undefined1 auStack_e0 [36];
  int local_bc;
  undefined4 local_ac;
  undefined8 local_a0;
  undefined8 local_98;
  undefined8 local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined1 auStack_70 [112];
  
  puVar4 = (undefined4 *)FUN_82efc8f8();
  iVar7 = (int)param_2;
  piVar1 = *(int **)(iVar7 + 4);
  uVar8 = 0;
  puVar4[4] = 0;
  puVar4[7] = 0;
  puVar4[2] = 0;
  *puVar4 = 0xffffffff;
  puVar4[1] = 2;
  puVar4[3] = 0xffffffff;
  puVar4[5] = 0;
  puVar4[6] = 0;
  puVar4[8] = 8;
  puVar4[9] = 1;
  puVar4[10] = 0;
  puVar4[0xb] = 0xffffffff;
  puVar4[0xc] = 0;
  puVar4[0xd] = 0;
  puVar4[0xe] = 0;
  puVar4[0xf] = 0xffffffff;
  puVar4[0x10] = 0xffffffff;
  puVar4[0x11] = 0xffffffff;
  puVar4[0x12] = 0;
  puVar4[0x13] = 0;
  iVar5 = (**(code **)(*piVar1 + 0xbc))();
  if ((iVar5 < 0) || (9 < iVar5)) {
    iVar5 = 0;
  }
  else {
    iVar5 = *(int *)((iVar5 + 0x5f) * 4 + DAT_83574a08);
  }
  if (*(int *)(iVar5 + 0x3084) == -1) {
    uVar2 = func_0x82b98d40(*(undefined4 *)(iVar7 + 4),10);
    lVar3 = func_0x82ba1240(*(undefined4 *)(iVar7 + 4),uVar2,2);
    FUN_82efcac0(puVar4,uVar2,0x50);
    iVar5 = *(int *)(iVar7 + 4);
    uVar6 = *(undefined4 *)(iVar5 + 0x664);
    puVar4[2] = -(uint)(lVar3 != 0) & 2;
    puVar4[3] = uVar6;
    uVar6 = func_0x82b9a478(iVar5,0);
    iVar5 = *(int *)(iVar7 + 4);
    puVar4[5] = uVar6;
    puVar4[6] = param_4;
    *(uint *)(iVar5 + 0x3d24) = (uint)(param_3 == 3);
    func_0x828d5820(*(undefined4 *)(iVar7 + 4),0x15);
    uVar2 = func_0x82ec55c0(param_2);
    func_0x828d5820(uVar2,0x15);
    uVar2 = func_0x82b98d40(*(undefined4 *)(iVar7 + 4),10);
    uVar6 = *(undefined4 *)(iVar7 + 4);
    FUN_82efcac0(&local_a0,uVar2,0x50);
    uVar2 = func_0x82c8be68(uVar6);
    FUN_82efcac0(auStack_e0,auStack_70,0x20);
    local_ac = 0;
    local_bc = param_3;
    func_0x82cf9508(uVar8,uVar2,uVar6,local_a0,local_98,local_90,local_88,local_80,local_78);
    if (DAT_833dfa84 != 0) {
      FUN_827d26f8(DAT_833dfa84,0x10e6704,3);
    }
  }
  else {
    uVar8 = func_0x82b98d40(*(undefined4 *)(iVar7 + 4),10);
    iVar5 = func_0x82ba1240(*(undefined4 *)(iVar7 + 4),uVar8,0x14);
    if (iVar5 != 0) {
      FUN_82efcac0(puVar4,uVar8,0x50);
      iVar5 = *(int *)(iVar7 + 4);
      puVar4[2] = 0x14;
      puVar4[3] = *(undefined4 *)(iVar5 + 0x664);
      uVar6 = func_0x82b9a478(iVar5,0);
      puVar4[5] = uVar6;
      puVar4[6] = param_4;
    }
    iVar7 = *(int *)(*(int *)(iVar7 + 4) + 0x664);
    if (((-1 < iVar7) && (iVar7 < 2)) &&
       (iVar7 = *(int *)((iVar7 + 1) * 4 + DAT_83574a68), iVar7 != 0)) {
      func_0x82bb59f8(iVar7,0x14,0);
    }
    iVar7 = func_0x82ec55c0(param_2);
    iVar7 = *(int *)(iVar7 + 0x664);
    if (((-1 < iVar7) && (iVar7 < 2)) &&
       (iVar7 = *(int *)((iVar7 + 1) * 4 + DAT_83574a68), iVar7 != 0)) {
      func_0x82bb59f8(iVar7,0x14,0);
    }
  }
  return puVar4;
}

