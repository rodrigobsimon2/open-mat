// rea decompile_all
// name: entry
// address: 0x82338608
// body: available
// range: 0x82338608-0x82338807 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 31e4f134d5ced75994154c948cbb61502a61fca9cc0f6afae18f8abb5c631356
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/role_letter_probe/seeds.tsv (sha256 5dfc351517a466ae5f0d3a11af7048837c8e01316789eb657ecaa5bb17eae78e: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * entry(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  longlong lVar9;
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
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  uStack_a0 = 0x40;
  uStack_b0 = 0x3b;
  uStack_ac = 0x3c;
  lVar9 = 0x40;
  uStack_a4 = 0x3e;
  uStack_a8 = 0x3d;
  uStack_9c = 0x41;
  uStack_98 = 0x42;
  uStack_94 = 0x43;
  uStack_90 = 0x44;
  uStack_8c = 0x45;
  uStack_88 = 0x46;
  uStack_84 = 0x47;
  uStack_7c = 0x49;
  uStack_80 = 0x48;
  uStack_78 = 0x4a;
  uStack_74 = 0x4b;
  uStack_70 = 0x4c;
  uStack_6c = 0x4d;
  uStack_68 = 0x4e;
  uStack_64 = 0x4f;
  uStack_60 = 0x50;
  uStack_58 = 0x52;
  uStack_5c = 0x51;
  uStack_54 = 0x53;
  uStack_50 = 0x54;
  uStack_4c = 0x55;
  uStack_48 = 0x56;
  uStack_44 = 0x57;
  uStack_40 = 0x58;
  uStack_3c = 0x59;
  uStack_34 = 0x5b;
  uStack_38 = 0x5a;
  uStack_30 = 0x5c;
  uStack_2c = 0x5d;
  uStack_28 = 0x5e;
  uStack_24 = 0x5f;
  uStack_20 = 0x60;
  uStack_1c = 0x61;
  uStack_18 = 0x62;
  puVar7 = param_1 + 0x40;
  do {
    puVar7[1] = 0xffffffff;
    puVar7 = puVar7 + 2;
    *puVar7 = 0xffffffff;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  puVar7 = &uStack_b4;
  iVar6 = 0;
  puVar8 = param_1 + 0x40;
  lVar9 = 0xd;
  do {
    uVar1 = puVar7[1];
    iVar5 = iVar6 + 2;
    uVar2 = puVar7[2];
    puVar7 = puVar7 + 3;
    uVar3 = *puVar7;
    iVar4 = iVar6 + 1;
    puVar8[1] = iVar6;
    iVar6 = iVar6 + 3;
    puVar8[3] = iVar4;
    puVar8[2] = uVar1;
    puVar8[4] = uVar2;
    puVar8[5] = iVar5;
    puVar8 = puVar8 + 6;
    *puVar8 = uVar3;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  *(undefined8 *)(param_1 + 0xc4) = 0;
  *param_1 = 0;
  param_1[0xc2] = 0xfe;
  FUN_82efca20(param_1 + 1,0,0x100);
  func_0x827a4850(param_1 + 0xc6,0x134);
  return param_1;
}

