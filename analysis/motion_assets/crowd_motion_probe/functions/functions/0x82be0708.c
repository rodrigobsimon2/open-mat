// rea decompile_all
// name: FUN_82be0708
// address: 0x82be0708
// body: available
// range: 0x82be0708-0x82be08ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be0708(undefined8 param_1,longlong param_2,undefined8 param_3,int param_4,
                 ulonglong param_5)

{
  uint uVar1;
  int iVar2;
  undefined4 *puVar3;
  int in_r0;
  int *piVar4;
  undefined1 *puVar5;
  undefined8 *puVar6;
  ulonglong uVar7;
  longlong lVar8;
  double dVar9;
  undefined1 in_vs32 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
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
  longlong local_f0 [2];
  undefined8 local_e0;
  undefined8 local_d8;
  undefined1 local_d0 [32];
  undefined1 auStack_b0 [32];
  undefined1 auStack_90 [32];
  undefined1 auStack_70 [112];
  
  piVar4 = (int *)FUN_82efc8fc();
  if (param_4 < piVar4[0x56]) {
    iVar2 = (int)param_2;
    uVar1 = *(uint *)(iVar2 + 0x10);
    if (((((int)uVar1 < *piVar4) && (-1 < (int)uVar1)) &&
        (uVar7 = ((ulonglong)uVar1 + ((ulonglong)uVar1 & 0x7fffffff) * 2 & 0xffffff) * 0x100 +
                 (ulonglong)(uint)piVar4[1], (uVar7 & 0xffffffff) != 0)) &&
       (-1 < *(int *)(iVar2 + 0x20))) {
      dVar9 = (double)*(float *)(iVar2 + 0xc);
      uVar1 = (uint)*(float *)(iVar2 + 0xc);
      local_f0[0] = (longlong)(int)uVar1;
      if (param_4 < 0) {
        func_0x82237650(dVar9,uVar7);
      }
      else {
        func_0x82237650(dVar9,uVar7);
      }
      if (uVar1 != (((int)uVar1 >> 1) + (uint)((int)uVar1 < 0 && (uVar1 & 1) != 0)) * 2) {
        func_0x822389d8((double)(float)(dVar9 + 1.0),0x3fe0000000000000,uVar7);
      }
      local_e0 = *(undefined8 *)(iVar2 + 0x30);
      local_d8 = *(undefined8 *)(iVar2 + 0x38);
      puVar6 = &local_d8;
      param_2 = param_2 + 0x48;
      lVar8 = 8;
      do {
        param_2 = param_2 + 8;
        puVar6 = puVar6 + 1;
        *puVar6 = *(undefined8 *)param_2;
        lVar8 = lVar8 + -1;
      } while (lVar8 != 0);
      piVar4 = (int *)param_3;
      if ((param_5 & 0xffffffff) == 0) {
        puVar5 = auStack_b0;
        altv207_13(in_vs32,in_vs42);
        altv207_13(in_vs32,in_vs41);
        altv207_13(in_vs32,in_vs40);
        altv207_13(in_vs32,in_vs39);
        puVar3 = (undefined4 *)((int)piVar4 + in_r0 + 0x20 & 0xfffffff0);
        *puVar3 = in_register_000103b0;
        puVar3[1] = in_register_000103b4;
        puVar3[2] = in_register_000103b8;
        puVar3[3] = in_vr59;
        puVar3 = (undefined4 *)((uint)(piVar4 + 0xc) & 0xfffffff0);
        *puVar3 = in_register_000103a0;
        puVar3[1] = in_register_000103a4;
        puVar3[2] = in_register_000103a8;
        puVar3[3] = in_vr58;
        puVar3 = (undefined4 *)((uint)(piVar4 + 0x10) & 0xfffffff0);
        *puVar3 = in_register_00010390;
        puVar3[1] = in_register_00010394;
        puVar3[2] = in_register_00010398;
        puVar3[3] = in_vr57;
        puVar3 = (undefined4 *)((uint)(piVar4 + 0x14) & 0xfffffff0);
        *puVar3 = in_register_00010380;
        puVar3[1] = in_register_00010384;
        puVar3[2] = in_register_00010388;
        puVar3[3] = in_vr56;
      }
      else {
        func_0x82221ea8(auStack_90,param_5,local_d0);
        puVar5 = auStack_70;
        altv207_13(in_vs32,in_vs42);
        altv207_13(in_vs32,in_vs41);
        altv207_13(in_vs32,in_vs40);
        altv207_13(in_vs32,in_vs39);
        puVar3 = (undefined4 *)((int)piVar4 + in_r0 + 0x20 & 0xfffffff0);
        *puVar3 = in_register_000103f0;
        puVar3[1] = in_register_000103f4;
        puVar3[2] = in_register_000103f8;
        puVar3[3] = in_vr63;
        puVar3 = (undefined4 *)((uint)(piVar4 + 0xc) & 0xfffffff0);
        *puVar3 = in_register_000103e0;
        puVar3[1] = in_register_000103e4;
        puVar3[2] = in_register_000103e8;
        puVar3[3] = in_vr62;
        puVar3 = (undefined4 *)((uint)(piVar4 + 0x10) & 0xfffffff0);
        *puVar3 = in_register_000103d0;
        puVar3[1] = in_register_000103d4;
        puVar3[2] = in_register_000103d8;
        puVar3[3] = in_vr61;
        puVar3 = (undefined4 *)((uint)(piVar4 + 0x14) & 0xfffffff0);
        *puVar3 = in_register_000103c0;
        puVar3[1] = in_register_000103c4;
        puVar3[2] = in_register_000103c8;
        puVar3[3] = in_vr60;
      }
      local_f0[0] = CONCAT44(*(undefined4 *)(iVar2 + 0x90),local_f0[0]._4_4_);
      (**(code **)(*piVar4 + 0x94))
                (param_3,*(undefined4 *)(iVar2 + 0x20),&local_e0,local_f0,
                 *(undefined4 *)(iVar2 + 0x24),puVar5);
    }
  }
  return;
}

