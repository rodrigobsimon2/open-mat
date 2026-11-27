// rea decompile_all
// name: FUN_82d86270
// address: 0x82d86270
// body: available
// range: 0x82d86270-0x82d864d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00e21812aa2f2f3c7a884ae498d2b912f951267892eeec4837b38d7b6d683272
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_lookup_probe/seeds.tsv (sha256 669a3ccc6019cce7e0c2574f9d56acf312e05e69e576c01e38d6f029ad13d407: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82d86270(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  char cVar3;
  double dVar4;
  undefined1 auStack_118 [28];
  undefined4 uStack_fc;
  undefined4 uStack_f0;
  undefined4 uStack_ec;
  undefined4 uStack_e8;
  undefined4 uStack_e4;
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  
  puVar1 = (undefined4 *)FUN_82efc8fc();
  iVar2 = func_0x82ef1738(uRam83577768,param_3,*(undefined4 *)((int)param_2 + 0x7248));
  if (iVar2 == 0) {
    puVar1[1] = 2;
    puVar1[8] = 8;
    puVar1[9] = 1;
    puVar1[4] = 0;
    puVar1[7] = 0;
  }
  else {
    uStack_f0 = 0;
    uStack_ec = 0;
    uStack_e8 = 0;
    uStack_e4 = 0xffffffff;
    dVar4 = 0.0;
    uStack_dc = 0;
    uStack_e0 = 0;
    uStack_d8 = 0;
    uStack_d4 = 0;
    uStack_d0 = 8;
    uStack_cc = 1;
    uStack_c8 = 0;
    uStack_c4 = 0xffffffff;
    uStack_c0 = 0;
    uStack_bc = 0;
    uStack_b8 = 0;
    uStack_b4 = 0xffffffff;
    uStack_b0 = 0xffffffff;
    uStack_ac = 0xffffffff;
    uStack_a8 = 0;
    uStack_a4 = 0;
    if (*(int *)(iVar2 + 0x18) == 0) {
      if (*(undefined4 **)(iVar2 + 0x1c) != (undefined4 *)0x0) {
        uStack_a0 = **(undefined4 **)(iVar2 + 0x1c);
        uStack_90 = 0;
        uStack_98 = 0;
        uStack_84 = 0;
        uStack_9c = 3;
        uStack_94 = 0xffffffff;
        uStack_8c = 0;
        uStack_88 = 0;
        uStack_80 = 8;
        uStack_7c = 1;
        uStack_78 = 0;
        uStack_74 = 0xffffffff;
        uStack_70 = 0;
        uStack_6c = 0;
        uStack_68 = 0;
        uStack_64 = 0xffffffff;
        uStack_60 = 0xffffffff;
        uStack_5c = 0xffffffff;
        uStack_58 = 0;
        uStack_54 = 0;
        FUN_82efcac0(&uStack_f0,&uStack_a0,0x50);
      }
    }
    else {
      uStack_f0 = *(undefined4 *)(*(int *)(iVar2 + 0x18) + 0x18);
      uStack_e0 = 0;
      uStack_d4 = 0;
      uStack_ec = 2;
      uStack_e8 = 0;
      uStack_e4 = 0xffffffff;
      uStack_c8 = 0;
      uStack_bc = 0;
      uStack_c4 = 0xffffffff;
      uStack_c0 = 0;
      uStack_b8 = 0;
      uStack_b4 = 0xffffffff;
      uStack_b0 = 0xffffffff;
      uStack_ac = 0xffffffff;
    }
    cVar3 = func_0x82904660(&uStack_f0);
    if (cVar3 != '\0') {
      uStack_fc = 0;
      FUN_82efcac0(auStack_118,&uStack_b8,0x18);
      iVar2 = func_0x82d83c80(param_2,CONCAT44(uStack_f0,uStack_ec),CONCAT44(uStack_e8,uStack_e4),
                              CONCAT44(uStack_e0,uStack_dc),CONCAT44(uStack_d8,uStack_d4),
                              CONCAT44(uStack_d0,uStack_cc),CONCAT44(uStack_c8,uStack_c4),
                              CONCAT44(uStack_c0,uStack_bc));
      if (iVar2 == 0) {
        FUN_82efcac0(puVar1,&uStack_f0,0x50);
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

