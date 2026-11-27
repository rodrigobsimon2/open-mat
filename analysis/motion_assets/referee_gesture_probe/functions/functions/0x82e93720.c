// rea decompile_all
// name: FUN_82e93720
// address: 0x82e93720
// body: available
// range: 0x82e93720-0x82e93bbb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ccf8853d90cae5ebd958ffe6c3463930b1e15c02fff87796222b68db1cc9680
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_gesture_probe/seeds.tsv (sha256 dbd0ce61646c9d40f719b9bc303ca92ea289161b9161aad27ac56e4ec6bb279e: 34 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 33 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e93720(undefined8 param_1,undefined8 param_2,ulonglong param_3,longlong param_4)

{
  short sVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  char cVar5;
  undefined4 uVar6;
  double dVar7;
  undefined4 local_180 [36];
  undefined1 auStack_f0 [240];
  
  puVar3 = (undefined4 *)FUN_82efc8d4();
  iVar2 = (int)param_2;
  iVar4 = func_0x822c2840(*(undefined4 *)(iVar2 + 0x5c));
  if ((iVar4 != 0) && (*(short *)(iVar4 + 10) == 4)) {
    puVar3[1] = 2;
    puVar3[8] = 8;
    puVar3[4] = 0;
    puVar3[9] = 1;
    puVar3[7] = 0;
    goto LAB_82e93b70;
  }
  if ((int)param_4 == -1) {
    FUN_82e8fa28(puVar3,param_2);
    return puVar3;
  }
  local_180[0x12] = 0;
  local_180[0x10] = 0xffffffff;
  dVar7 = 0.0;
  local_180[0x14] = 0;
  local_180[0x11] = 2;
  local_180[0x17] = 0;
  local_180[0x13] = 0xffffffff;
  local_180[0x15] = 0;
  local_180[0x16] = 0;
  local_180[0x18] = 8;
  local_180[0x19] = 1;
  local_180[0x1a] = 0;
  local_180[0x1b] = 0xffffffff;
  local_180[0x1c] = 0;
  local_180[0x1d] = 0;
  local_180[0x1e] = 0;
  local_180[0x1f] = 0xffffffff;
  local_180[0x20] = 0xffffffff;
  local_180[0x21] = 0xffffffff;
  local_180[0x22] = 0;
  local_180[0x23] = 0;
  iVar4 = func_0x822c2840(*(undefined4 *)(iVar2 + 0x5c));
  if (iVar4 != 0) {
    sVar1 = *(short *)(iVar4 + 8);
    if (sVar1 == 0x19) {
      local_180[4] = 0x7a1c9;
      local_180[0] = 0x7a1c5;
      local_180[1] = 0x7a1c6;
      local_180[2] = 0x7a1c7;
      local_180[3] = 0x7a1c8;
      local_180[5] = 0x7a1ca;
      local_180[6] = 0x7a1cb;
      local_180[7] = 0x7a1cc;
      local_180[0xc] = 0x7a1d1;
      local_180[8] = 0x7a1cd;
      local_180[9] = 0x7a1ce;
      local_180[10] = 0x7a1cf;
      local_180[0xb] = 0x7a1d0;
      local_180[0xd] = 0x7a1d2;
      local_180[0xe] = 0x7a1d3;
      local_180[0xf] = 0x7a1d4;
      uVar6 = *(undefined4 *)
               ((int)local_180 + (int)(((param_3 & 0x1fffffff) * 8 + param_4 & 0xffffffff) << 2));
    }
    else if (sVar1 == 0x1a) {
      local_180[2] = 0x7a1d7;
      local_180[3] = 0x7a1d8;
      local_180[5] = 0x7a1da;
      local_180[7] = 0x7a1dc;
      local_180[1] = 0x7a1d6;
      local_180[4] = 0x7a1d9;
      local_180[0xb] = 0x7a1e0;
      local_180[0xc] = 0x7a1e1;
      local_180[10] = 0x7a1df;
      local_180[0xd] = 0x7a1e2;
      local_180[0xe] = 0x7a1e3;
      local_180[0xf] = 0x7a1e4;
      local_180[0] = 0x7a1d5;
      local_180[9] = 0x7a1de;
      local_180[6] = 0x7a1db;
      local_180[8] = 0x7a1dd;
      uVar6 = *(undefined4 *)
               ((int)local_180 + (int)(((param_3 & 0x1fffffff) * 8 + param_4 & 0xffffffff) << 2));
    }
    else if (sVar1 == 0x1b) {
      local_180[2] = 0x7a1e7;
      local_180[3] = 0x7a1e8;
      local_180[6] = 0x7a1eb;
      local_180[0] = 0x7a1e5;
      local_180[1] = 0x7a1e6;
      local_180[0xb] = 0x7a1f0;
      local_180[0xc] = 0x7a1f1;
      local_180[0xf] = 0x7a1f4;
      local_180[9] = 0x7a1ee;
      local_180[10] = 0x7a1ef;
      local_180[4] = 0x7a1e9;
      local_180[5] = 0x7a1ea;
      local_180[7] = 0x7a1ec;
      local_180[8] = 0x7a1ed;
      local_180[0xd] = 0x7a1f2;
      local_180[0xe] = 0x7a1f3;
      uVar6 = *(undefined4 *)
               ((int)local_180 + (int)(((param_3 & 0x1fffffff) * 8 + param_4 & 0xffffffff) << 2));
    }
    else {
      if (sVar1 != 0x1c) goto LAB_82e93af8;
      uVar6 = 0x7a131;
    }
    func_0x82b7fe00(auStack_f0,local_180 + 0x10,uVar6);
  }
LAB_82e93af8:
  cVar5 = func_0x82904660(local_180 + 0x10);
  if (cVar5 != '\0') {
    if ((iVar4 != 0) && (*(short *)(iVar4 + 10) == 3)) {
      local_180[0x1a] = 0;
      local_180[0x17] = *(undefined4 *)(*(int *)(*(int *)(iVar2 + 0x5c) + 0x6ee4) + 0x30);
    }
    func_0x82b975c8(*(undefined4 *)(iVar2 + 0x5c));
    FUN_82efcac0(puVar3,local_180 + 0x10,0x50);
    return puVar3;
  }
  puVar3[4] = (float)dVar7;
  puVar3[1] = 2;
  puVar3[7] = (float)dVar7;
  puVar3[8] = 8;
  puVar3[9] = 1;
LAB_82e93b70:
  puVar3[0x13] = 0;
  puVar3[0x12] = 0;
  puVar3[0x11] = 0xffffffff;
  puVar3[0x10] = 0xffffffff;
  puVar3[0xf] = 0xffffffff;
  puVar3[0xe] = 0;
  puVar3[0xd] = 0;
  puVar3[0xc] = 0;
  puVar3[0xb] = 0xffffffff;
  puVar3[10] = 0;
  puVar3[6] = 0;
  puVar3[5] = 0;
  puVar3[3] = 0xffffffff;
  puVar3[2] = 0;
  *puVar3 = 0xffffffff;
  return puVar3;
}

