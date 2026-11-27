// rea decompile_all
// name: FUN_82d85860
// address: 0x82d85860
// body: available
// range: 0x82d85860-0x82d85abb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00e21812aa2f2f3c7a884ae498d2b912f951267892eeec4837b38d7b6d683272
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_lookup_probe/seeds.tsv (sha256 669a3ccc6019cce7e0c2574f9d56acf312e05e69e576c01e38d6f029ad13d407: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82d85860(undefined8 param_1,int *param_2,undefined8 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  char cVar3;
  undefined *puVar4;
  int iVar5;
  double dVar6;
  char cStack_100;
  char cStack_ff;
  char cStack_fe;
  undefined4 uStack_f0;
  undefined4 uStack_ec;
  undefined4 uStack_e8;
  int iStack_e4;
  float fStack_e0;
  undefined4 uStack_dc;
  undefined4 uStack_d8;
  float fStack_d4;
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
  undefined1 auStack_a0 [160];
  
  puVar1 = (undefined4 *)FUN_82efc8fc();
  if (iRam83574964 == 1) {
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[8] = 8;
    puVar1[4] = 0;
    puVar1[9] = 1;
    puVar1[7] = 0;
    goto LAB_82d85a74;
  }
  iVar2 = func_0x82d726f8(param_3,0xd80000);
  dVar6 = 0.0;
  if ((((iVar2 != 0) && (iVar2 = func_0x82d70fb0(param_3), iVar2 == 1)) &&
      (func_0x82d847a8(*param_2,&cStack_100), cStack_100 == 'A')) && (cStack_ff == '0')) {
    fStack_e0 = (float)dVar6;
    uStack_f0 = 0;
    fStack_d4 = (float)dVar6;
    uStack_ec = 0;
    uStack_e8 = 0;
    iStack_e4 = 0xffffffff;
    uStack_dc = 0;
    uStack_d8 = 0;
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
    iVar5 = cStack_fe + -0x30;
    iVar2 = (**(code **)(*(int *)*param_2 + 0x180))();
    if (iVar2 == 0) {
      if ((-1 < iVar5) && (iVar5 < 8)) {
        puVar4 = &UNK_82150ebc;
        goto LAB_82d859a4;
      }
    }
    else if ((-1 < iVar5) && (iVar5 < 8)) {
      puVar4 = &UNK_82150edc;
LAB_82d859a4:
      func_0x82b7fe00(auStack_a0,&uStack_f0,*(undefined4 *)(puVar4 + iVar5 * 4));
    }
    cVar3 = func_0x82904660(&uStack_f0);
    if ((cVar3 != '\0') &&
       (iVar2 = func_0x82ba1240(*param_2,&uStack_f0,0xffffffffffffffff), iVar2 != 0)) {
      iStack_e4 = ((int *)*param_2)[0x199];
      uStack_d8 = (**(code **)(*(int *)*param_2 + 0x180))();
      FUN_82efcac0(puVar1,&uStack_f0,0x50);
      return puVar1;
    }
  }
  puVar1[4] = (float)dVar6;
  puVar1[7] = (float)dVar6;
  *puVar1 = 0xffffffff;
  puVar1[1] = 2;
  puVar1[8] = 8;
  puVar1[9] = 1;
LAB_82d85a74:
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
  return puVar1;
}

