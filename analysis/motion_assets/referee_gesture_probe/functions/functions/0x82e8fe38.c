// rea decompile_all
// name: FUN_82e8fe38
// address: 0x82e8fe38
// body: available
// range: 0x82e8fe38-0x82e90003 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ccf8853d90cae5ebd958ffe6c3463930b1e15c02fff87796222b68db1cc9680
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_gesture_probe/seeds.tsv (sha256 dbd0ce61646c9d40f719b9bc303ca92ea289161b9161aad27ac56e4ec6bb279e: 34 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 33 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e8fe38(undefined8 param_1,int param_2,longlong param_3)

{
  bool bVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  ulonglong uVar6;
  undefined4 local_50 [20];
  
  puVar2 = (undefined4 *)FUN_82efc90c();
  iVar4 = (int)param_3;
  if (((((iVar4 == 0) || (iVar4 == 1)) || (iVar4 == 2)) || ((iVar4 == 3 || (iVar4 == 4)))) &&
     ((iVar3 = func_0x822c2840(*(undefined4 *)(param_2 + 0x5c)), iVar3 == 0 ||
      ((*(short *)(iVar3 + 10) != 3 && (*(short *)(iVar3 + 10) != 4)))))) {
    uVar5 = 0xffffffff;
    if (iVar4 == 0) {
      local_50[3] = 0x7a128;
      local_50[8] = 0x7a128;
      local_50[0] = 0x7a125;
      local_50[1] = 0x7a126;
      local_50[2] = 0x7a127;
      local_50[4] = 0x7a129;
      local_50[5] = 0x7a125;
      local_50[6] = 0x7a126;
      local_50[7] = 0x7a127;
      local_50[9] = 0x7a129;
      uVar5 = local_50[*(int *)(*(int *)(param_2 + 0x5c) + 0x775c)];
    }
    else {
      uVar6 = param_3 - 1;
      if ((uVar6 & 0xffffffff) < 4) {
        bVar1 = (int)uVar6 != 0;
        if (param_3 == 2 && bVar1) {
          uVar5 = 0x7a126;
        }
        else if (uVar6 == 2 && bVar1) {
          uVar5 = 0x7a127;
        }
        else if (bVar1) {
          uVar5 = 0x7a128;
        }
        else {
          uVar5 = 0x7a125;
        }
      }
    }
    *puVar2 = uVar5;
    puVar2[1] = 2;
    puVar2[8] = 8;
    puVar2[9] = 1;
  }
  else {
    *puVar2 = 0xffffffff;
    puVar2[1] = 2;
    puVar2[8] = 8;
    puVar2[9] = 1;
  }
  puVar2[4] = 0;
  puVar2[7] = 0;
  puVar2[3] = 0xffffffff;
  puVar2[0xb] = 0xffffffff;
  puVar2[2] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[10] = 0;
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

