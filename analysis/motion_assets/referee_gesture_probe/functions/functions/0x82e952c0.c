// rea decompile_all
// name: FUN_82e952c0
// address: 0x82e952c0
// body: available
// range: 0x82e952c0-0x82e95483 inclusive
// range: 0x82e954ec-0x82e9564f inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ccf8853d90cae5ebd958ffe6c3463930b1e15c02fff87796222b68db1cc9680
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_gesture_probe/seeds.tsv (sha256 dbd0ce61646c9d40f719b9bc303ca92ea289161b9161aad27ac56e4ec6bb279e: 34 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 33 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e952c0(undefined8 param_1,undefined8 param_2,longlong param_3)

{
  code *pcVar1;
  int iVar2;
  undefined4 *puVar5;
  int iVar6;
  undefined8 uVar3;
  longlong lVar4;
  undefined4 uVar7;
  char cVar8;
  double dVar9;
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined1 auStack_180 [80];
  undefined1 auStack_130 [80];
  undefined1 auStack_e0 [80];
  undefined1 auStack_90 [144];
  
  puVar5 = (undefined4 *)FUN_82efc904();
  iVar2 = (int)param_2;
  iVar6 = func_0x82cb66b0(*(undefined4 *)(iVar2 + 0x5c),param_3);
  if (iVar6 == 0) {
    puVar5[4] = 0;
    puVar5[2] = 0;
    puVar5[7] = 0;
    *puVar5 = 0xffffffff;
    puVar5[1] = 2;
    puVar5[3] = 0xffffffff;
    puVar5[5] = 0;
    puVar5[6] = 0;
    puVar5[8] = 8;
    puVar5[9] = 1;
    puVar5[10] = 0;
    puVar5[0xb] = 0xffffffff;
    puVar5[0xc] = 0;
    puVar5[0xd] = 0;
    puVar5[0xe] = 0;
    puVar5[0xf] = 0xffffffff;
    puVar5[0x10] = 0xffffffff;
    puVar5[0x11] = 0xffffffff;
    puVar5[0x12] = 0;
    puVar5[0x13] = 0;
    return puVar5;
  }
  dVar9 = 0.0;
  local_1c0 = 0;
  local_1c8 = 0;
  local_1b4 = 0;
  local_1d0 = 0xffffffff;
  local_1cc = 2;
  iVar6 = (int)param_3;
  local_1c4 = 0xffffffff;
  local_1bc = 0;
  local_1b8 = 0;
  local_1b0 = 8;
  local_1ac = 1;
  local_1a8 = 0;
  local_1a4 = 0xffffffff;
  local_1a0 = 0;
  local_19c = 0;
  local_198 = 0;
  local_194 = 0xffffffff;
  local_190 = 0xffffffff;
  local_18c = 0xffffffff;
  local_188 = 0;
  local_184 = 0;
  if (((0xb < iVar6) && (iVar6 < 0x14)) && ((*(int **)(iVar2 + 0x5c))[0x1d90] != 1)) {
    uVar3 = (**(code **)(**(int **)(iVar2 + 0x5c) + 0x17c))();
    uVar3 = FUN_82e92e20(auStack_180,uVar3,param_3 + -0xc);
    FUN_82efcac0(&local_1d0,uVar3,0x50);
    iVar6 = (*(int **)(iVar2 + 0x5c))[0x1bb9];
    pcVar1 = *(code **)(**(int **)(iVar2 + 0x5c) + 0x17c);
    if ((int)(param_3 + -0xc) == 6) {
      lVar4 = (*pcVar1)();
      *(uint *)(iVar6 + 0x564) = (uint)(lVar4 != 0);
      *(float *)(iVar2 + 0x60) = (float)dVar9;
    }
    else {
      uVar7 = (*pcVar1)();
      *(uint *)(iVar6 + 0x564) = (uint)LZCOUNT(uVar7) >> 5;
      *(float *)(iVar2 + 0x60) = (float)dVar9;
    }
    goto switchD_82e95480_caseD_8;
  }
  switch(iVar6) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
    uVar3 = FUN_82e8fe38(auStack_130,param_2,param_3);
    goto LAB_82e95604;
  case 5:
    uVar3 = func_0x82b96c88(*(undefined4 *)(iVar2 + 4));
    func_0x82b7fe00(auStack_e0,&local_1d0,uVar3);
    local_1b0 = 0;
    local_1ac = 1;
    break;
  case 6:
    iVar6 = *(int *)(*(int *)(iVar2 + 0x5c) + 0x775c);
    uVar7 = *(undefined4 *)(*(int *)(iVar2 + 0x5c) + 0x77d0);
    if (((iVar6 == 0) || (iVar6 == 5)) || ((iVar6 == 1 || (iVar6 == 6)))) {
      func_0x82b7fe00(auStack_180,&local_1d0,0x7a226);
      func_0x82c4fd70(uVar7,0);
      func_0x82b33760();
      func_0x82b38e08();
    }
    else {
      func_0x82b7fe00(auStack_180,&local_1d0,0x7a227);
      func_0x82c4fd70(uVar7,1);
      func_0x82b33760();
      func_0x82b38e08();
    }
    break;
  case 7:
    uVar3 = FUN_82e8fca0(auStack_180,param_2);
    goto LAB_82e95604;
  case 9:
    uVar3 = FUN_82e93fb8(auStack_e0,param_2);
    goto LAB_82e95604;
  case 10:
    uVar3 = FUN_82e94378(auStack_90,param_2);
LAB_82e95604:
    FUN_82efcac0(&local_1d0,uVar3,0x50);
    break;
  case 0x15:
    func_0x82b7fe00(auStack_130,&local_1d0,0x7a217);
    break;
  case 0x19:
    func_0x82b7fe00(auStack_130,&local_1d0,0x7a218);
  }
switchD_82e95480_caseD_8:
  cVar8 = func_0x82904660(&local_1d0);
  if (cVar8 != '\0') {
    func_0x82b975c8(*(undefined4 *)(iVar2 + 0x5c));
  }
  FUN_82efcac0(puVar5,&local_1d0,0x50);
  return puVar5;
}

