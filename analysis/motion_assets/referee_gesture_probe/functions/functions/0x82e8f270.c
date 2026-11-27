// rea decompile_all
// name: FUN_82e8f270
// address: 0x82e8f270
// body: available
// range: 0x82e8f270-0x82e8f3eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ccf8853d90cae5ebd958ffe6c3463930b1e15c02fff87796222b68db1cc9680
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_gesture_probe/seeds.tsv (sha256 dbd0ce61646c9d40f719b9bc303ca92ea289161b9161aad27ac56e4ec6bb279e: 34 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 33 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e8f270(int param_1,undefined8 param_2)

{
  undefined4 *puVar1;
  int in_r0;
  int iVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  longlong lVar5;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  undefined4 local_f0;
  float local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined1 local_e0 [16];
  undefined1 auStack_d0 [16];
  undefined1 auStack_c0 [16];
  undefined1 auStack_b0 [16];
  float local_a0;
  float local_9c;
  undefined1 auStack_90 [16];
  undefined1 auStack_80 [16];
  undefined1 auStack_70 [16];
  undefined1 auStack_60 [16];
  undefined1 auStack_50 [64];
  
  if (*(int *)(param_1 + 8) != 0) {
    if (*(int *)(param_1 + 0x1c) == 0) {
      iVar2 = func_0x82e8e430(param_1,param_2,local_e0);
    }
    else {
      if (*(int *)(param_1 + 0x1c) != 1) {
        return;
      }
      iVar2 = func_0x82e8e818(param_1,param_2,local_e0);
    }
    if (iVar2 != 0) {
      altv207_13(in_vs32,in_vs40);
      puVar1 = (undefined4 *)(*(int *)(param_1 + 8) + 0x20U & 0xfffffff0);
      *puVar1 = in_register_000103f0;
      puVar1[1] = in_register_000103f4;
      puVar1[2] = in_register_000103f8;
      puVar1[3] = in_vr63;
      local_ec = local_9c * -0.01;
      local_f0 = 0;
      local_e8 = 0;
      local_e4 = 0;
      altv207_13(in_vs32,in_vs37);
      puVar1 = (undefined4 *)(*(int *)(param_1 + 8) + 0x30U & 0xfffffff0);
      *puVar1 = in_register_000103e0;
      puVar1[1] = in_register_000103e4;
      puVar1[2] = in_register_000103e8;
      puVar1[3] = in_vr62;
      func_0x825777c8((double)(local_a0 * 0.01),*(undefined4 *)(param_1 + 8),0x30,&local_f0,
                      0xffffffff82000000,0x20,&local_f0);
      (**(code **)(**(int **)(param_1 + 0xc) + 0xc))
                (*(int **)(param_1 + 0xc),*(undefined4 *)(param_1 + 8));
      altv207_13(in_vs32,in_vs41);
      altv207_13(in_vs32,in_vs40);
      altv207_13(in_vs32,in_vs39);
      altv207_13(in_vs32,in_vs38);
      puVar1 = (undefined4 *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
      *puVar1 = in_register_000103d0;
      puVar1[1] = in_register_000103d4;
      puVar1[2] = in_register_000103d8;
      puVar1[3] = in_vr61;
      puVar1 = (undefined4 *)((uint)(auStack_80 + in_r0) & 0xfffffff0);
      *puVar1 = in_register_000103c0;
      puVar1[1] = in_register_000103c4;
      puVar1[2] = in_register_000103c8;
      puVar1[3] = in_vr60;
      puVar1 = (undefined4 *)((uint)(auStack_70 + in_r0) & 0xfffffff0);
      *puVar1 = in_register_000103b0;
      puVar1[1] = in_register_000103b4;
      puVar1[2] = in_register_000103b8;
      puVar1[3] = in_vr59;
      puVar1 = (undefined4 *)((uint)(auStack_60 + in_r0) & 0xfffffff0);
      *puVar1 = in_register_000103a0;
      puVar1[1] = in_register_000103a4;
      puVar1[2] = in_register_000103a8;
      puVar1[3] = in_vr58;
      func_0x82254950(auStack_50,auStack_90,1,0,auStack_c0,auStack_d0,auStack_b0);
      func_0x825d8d58(*(undefined4 *)(param_1 + 0xc),auStack_50);
      puVar3 = (undefined8 *)(param_1 + 0x18);
      puVar4 = (undefined8 *)&local_e8;
      lVar5 = 10;
      do {
        puVar4 = puVar4 + 1;
        puVar3 = puVar3 + 1;
        *puVar3 = *puVar4;
        lVar5 = lVar5 + -1;
      } while (lVar5 != 0);
    }
  }
  return;
}

