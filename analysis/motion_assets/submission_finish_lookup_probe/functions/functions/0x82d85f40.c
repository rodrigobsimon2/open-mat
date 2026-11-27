// rea decompile_all
// name: FUN_82d85f40
// address: 0x82d85f40
// body: available
// range: 0x82d85f40-0x82d861ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00e21812aa2f2f3c7a884ae498d2b912f951267892eeec4837b38d7b6d683272
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_lookup_probe/seeds.tsv (sha256 669a3ccc6019cce7e0c2574f9d56acf312e05e69e576c01e38d6f029ad13d407: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82d85f40(undefined8 param_1,undefined8 param_2,ulonglong param_3,int param_4)

{
  undefined4 *puVar2;
  int iVar3;
  undefined8 uVar1;
  char cVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  longlong lVar7;
  double dVar8;
  undefined1 uStack_111;
  char acStack_110 [8];
  undefined1 auStack_108 [8];
  undefined1 auStack_100 [16];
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
  undefined1 auStack_a0 [160];
  
  puVar2 = (undefined4 *)FUN_82efc8f8();
  uStack_f0 = 0;
  uStack_ec = 0;
  dVar8 = 0.0;
  uStack_e8 = 0;
  uStack_e0 = 0;
  uStack_e4 = 0xffffffff;
  uStack_d4 = 0;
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
  func_0x82ef1160(acStack_110);
  if ((param_3 & 0xffffffff) == 0) {
    iVar3 = func_0x82ef11a8(auStack_108,0xffffffff82150f0c);
    puVar5 = &uStack_111;
    puVar6 = (undefined1 *)(iVar3 + -1);
    lVar7 = 6;
    do {
      puVar6 = puVar6 + 1;
      puVar5 = puVar5 + 1;
      *puVar5 = *puVar6;
      lVar7 = lVar7 + -1;
    } while (lVar7 != 0);
  }
  else if ((param_3 & 0xffffffff) == 1) {
    iVar3 = func_0x82ef11a8(auStack_100,0xffffffff82150f0c);
    puVar5 = &uStack_111;
    puVar6 = (undefined1 *)(iVar3 + -1);
    lVar7 = 6;
    do {
      puVar6 = puVar6 + 1;
      puVar5 = puVar5 + 1;
      *puVar5 = *puVar6;
      lVar7 = lVar7 + -1;
    } while (lVar7 != 0);
  }
  iVar3 = func_0x82ef1220(acStack_110);
  if (iVar3 == 0) {
    func_0x82d847a8(*(undefined4 *)param_2,auStack_108);
    acStack_110[0] = (char)param_4 + '0';
    if (9 < param_4) {
      acStack_110[0] = (char)param_4 + '7';
    }
    uVar1 = func_0x82d84de8(auStack_a0,param_2,acStack_110,auStack_108,0,0,0);
    FUN_82efcac0(&uStack_f0,uVar1,0x50);
    cVar4 = func_0x82b6f5d8(&uStack_f0);
    if ((cVar4 != '\0') && (param_4 != 0)) {
      acStack_110[0] = '0';
      uVar1 = func_0x82d84de8(auStack_a0,param_2,acStack_110,auStack_108,0,0,0);
      FUN_82efcac0(&uStack_f0,uVar1,0x50);
    }
    cVar4 = func_0x82904660(&uStack_f0);
    if (cVar4 != '\0') {
      func_0x82b9cb50(auStack_100,*(undefined4 *)param_2,&uStack_f0,0,0);
      cVar4 = func_0x8223c308(auStack_100);
      if (cVar4 != '\0') {
        FUN_82efcac0(puVar2,&uStack_f0,0x50);
        return puVar2;
      }
    }
  }
  puVar2[4] = (float)dVar8;
  *puVar2 = 0;
  puVar2[7] = (float)dVar8;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0xffffffff;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[8] = 8;
  puVar2[9] = 1;
  puVar2[10] = 0;
  puVar2[0xb] = 0xffffffff;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0xffffffff;
  puVar2[0x10] = 0xffffffff;
  puVar2[0x11] = 0xffffffff;
  puVar2[0x12] = 0;
  puVar2[0x13] = 0;
  return puVar2;
}

