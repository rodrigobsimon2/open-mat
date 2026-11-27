// rea decompile_all
// name: FUN_82d86270
// address: 0x82d86270
// body: available
// range: 0x82d86270-0x82d864d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82d86270(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  char cVar3;
  double dVar4;
  undefined1 auStack_118 [28];
  undefined4 local_fc;
  undefined4 local_f0;
  undefined4 uStack_ec;
  undefined4 local_e8;
  undefined4 uStack_e4;
  undefined4 local_e0;
  undefined4 uStack_dc;
  undefined4 local_d8;
  undefined4 uStack_d4;
  undefined4 local_d0;
  undefined4 uStack_cc;
  undefined4 local_c8;
  undefined4 uStack_c4;
  undefined4 local_c0;
  undefined4 uStack_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  
  puVar1 = (undefined4 *)FUN_82efc8fc();
  iVar2 = FUN_82ef1738(DAT_83577768,param_3,*(undefined4 *)((int)param_2 + 0x7248));
  if (iVar2 == 0) {
    puVar1[1] = 2;
    puVar1[8] = 8;
    puVar1[9] = 1;
    puVar1[4] = 0;
    puVar1[7] = 0;
  }
  else {
    local_f0 = 0;
    uStack_ec = 0;
    local_e8 = 0;
    uStack_e4 = 0xffffffff;
    dVar4 = 0.0;
    uStack_dc = 0;
    local_e0 = 0;
    local_d8 = 0;
    uStack_d4 = 0;
    local_d0 = 8;
    uStack_cc = 1;
    local_c8 = 0;
    uStack_c4 = 0xffffffff;
    local_c0 = 0;
    uStack_bc = 0;
    local_b8 = 0;
    local_b4 = 0xffffffff;
    local_b0 = 0xffffffff;
    local_ac = 0xffffffff;
    local_a8 = 0;
    local_a4 = 0;
    if (*(int *)(iVar2 + 0x18) == 0) {
      if (*(undefined4 **)(iVar2 + 0x1c) != (undefined4 *)0x0) {
        local_a0 = **(undefined4 **)(iVar2 + 0x1c);
        local_90 = 0;
        local_98 = 0;
        local_84 = 0;
        local_9c = 3;
        local_94 = 0xffffffff;
        local_8c = 0;
        local_88 = 0;
        local_80 = 8;
        local_7c = 1;
        local_78 = 0;
        local_74 = 0xffffffff;
        local_70 = 0;
        local_6c = 0;
        local_68 = 0;
        local_64 = 0xffffffff;
        local_60 = 0xffffffff;
        local_5c = 0xffffffff;
        local_58 = 0;
        local_54 = 0;
        FUN_82efcac0(&local_f0,&local_a0,0x50);
      }
    }
    else {
      local_f0 = *(undefined4 *)(*(int *)(iVar2 + 0x18) + 0x18);
      local_e0 = 0;
      uStack_d4 = 0;
      uStack_ec = 2;
      local_e8 = 0;
      uStack_e4 = 0xffffffff;
      local_c8 = 0;
      uStack_bc = 0;
      uStack_c4 = 0xffffffff;
      local_c0 = 0;
      local_b8 = 0;
      local_b4 = 0xffffffff;
      local_b0 = 0xffffffff;
      local_ac = 0xffffffff;
    }
    cVar3 = func_0x82904660(&local_f0);
    if (cVar3 != '\0') {
      local_fc = 0;
      FUN_82efcac0(auStack_118,&local_b8,0x18);
      iVar2 = func_0x82d83c80(param_2,CONCAT44(local_f0,uStack_ec),CONCAT44(local_e8,uStack_e4),
                              CONCAT44(local_e0,uStack_dc),CONCAT44(local_d8,uStack_d4),
                              CONCAT44(local_d0,uStack_cc),CONCAT44(local_c8,uStack_c4),
                              CONCAT44(local_c0,uStack_bc));
      if (iVar2 == 0) {
        FUN_82efcac0(puVar1,&local_f0,0x50);
        return puVar1;
      }
    }
    puVar1[4] = (float)dVar4;
    puVar1[1] = 2;
    puVar1[7] = (float)dVar4;
    puVar1[8] = 8;
    puVar1[9] = 1;
  }
  puVar1[0x13] = 0;
  puVar1[0x12] = 0;
  puVar1[0x11] = 0xffffffff;
  puVar1[0x10] = 0xffffffff;
  puVar1[0xf] = 0xffffffff;
  puVar1[0xe] = 0;
  puVar1[0xd] = 0;
  puVar1[0xc] = 0;
  puVar1[0xb] = 0xffffffff;
  puVar1[10] = 0;
  puVar1[6] = 0;
  puVar1[5] = 0;
  puVar1[3] = 0xffffffff;
  puVar1[2] = 0;
  *puVar1 = 0xffffffff;
  return puVar1;
}

