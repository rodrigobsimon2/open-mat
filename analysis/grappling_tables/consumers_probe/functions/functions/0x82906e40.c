// rea decompile_all
// name: FUN_82906e40
// address: 0x82906e40
// body: available
// range: 0x82906e40-0x8290709f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82906e40(undefined8 param_1,ulonglong param_2,undefined1 *param_3)

{
  short sVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  undefined1 local_a0;
  undefined1 local_9f;
  undefined1 local_9e;
  undefined1 local_9d;
  undefined1 local_9c;
  undefined1 local_9b;
  undefined1 uStack_99;
  undefined1 local_98 [4];
  undefined1 local_94;
  undefined1 local_93;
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
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  
  iVar3 = FUN_82efc900();
  if ((DAT_83574928 == 8) || (iVar4 = DAT_83574a08, DAT_83574928 == 9)) {
    iVar4 = 0;
  }
  if ((iVar3 < 0) || (9 < iVar3)) {
    iVar3 = 0;
  }
  else {
    iVar3 = *(int *)((iVar3 + 0x5f) * 4 + iVar4);
  }
  lVar6 = (param_2 & 0x7ffffff) * 0x20 + (ulonglong)*(uint *)(iVar3 + 0x7248);
  iVar4 = func_0x82ef1738(DAT_83577768,lVar6 + 4);
  if (iVar4 == 0) {
    return;
  }
  if (*(int *)(iVar4 + 0x18) == 0) {
    return;
  }
  local_90 = *(undefined4 *)(*(int *)(iVar4 + 0x18) + 0x18);
  local_88 = 0;
  local_7c = 0;
  local_84 = 0xffffffff;
  local_8c = 2;
  local_80 = 0;
  local_78 = 0;
  local_74 = 0;
  local_70 = 8;
  local_6c = 1;
  local_68 = 0;
  local_64 = 0xffffffff;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0xffffffff;
  local_50 = 0xffffffff;
  local_4c = 0xffffffff;
  local_48 = 0;
  local_44 = 0;
  iVar4 = func_0x822c1278(iVar3,&local_90);
  if (iVar4 == 0) {
    return;
  }
  sVar1 = *(short *)(iVar4 + 8);
  if ((((sVar1 != 0x201) && (sVar1 != 0x209)) && (sVar1 != 0x202)) &&
     ((sVar1 != 0x203 && (sVar1 != 0x204)))) {
    return;
  }
  puVar5 = local_98;
  lVar7 = 6;
  do {
    puVar5 = puVar5 + 1;
    *puVar5 = 0;
    lVar7 = lVar7 + -1;
  } while (lVar7 != 0);
  puVar5 = &uStack_99;
  lVar7 = lVar6 + 3;
  lVar8 = 6;
  do {
    lVar7 = lVar7 + 1;
    puVar5 = puVar5 + 1;
    *puVar5 = *(undefined1 *)lVar7;
    lVar8 = lVar8 + -1;
  } while (lVar8 != 0);
  iVar4 = (int)lVar6;
  if ((*(char *)(iVar4 + 8) == 'T') && (*(char *)(iVar4 + 9) == '2')) {
    local_93 = 0x30;
  }
  else {
    if ((*(char *)(iVar4 + 8) != 'U') || (*(char *)(iVar4 + 9) != '2')) goto LAB_8290700c;
    local_93 = 0x36;
  }
  local_94 = 0x49;
LAB_8290700c:
  iVar3 = func_0x82ef1738(DAT_83577768,local_98,*(undefined4 *)(iVar3 + 0x7248));
  if ((iVar3 != 0) && (puVar2 = *(undefined4 **)(iVar3 + 0x1c), puVar2 != (undefined4 *)0x0)) {
    puVar5 = &local_a0;
    local_a0 = 0;
    lVar6 = 6;
    do {
      puVar5 = puVar5 + 1;
      *puVar5 = 0;
      lVar6 = lVar6 + -1;
    } while (lVar6 != 0);
    func_0x82ef13d8(DAT_8357776c,*puVar2,&local_a0,0);
    param_3[6] = 0;
    *param_3 = local_a0;
    param_3[1] = local_9f;
    param_3[2] = local_9e;
    param_3[3] = local_9d;
    param_3[4] = local_9c;
    param_3[5] = local_9b;
  }
  return;
}

