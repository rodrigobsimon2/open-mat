// rea decompile_all
// name: FUN_82be0900
// address: 0x82be0900
// body: available
// range: 0x82be0900-0x82be0af7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be0900(undefined8 param_1,int param_2,undefined8 param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  int in_r0;
  int *piVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  undefined8 extraout_f1;
  undefined8 uVar7;
  double dVar8;
  double dVar9;
  undefined1 in_vs32 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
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
  longlong local_80 [2];
  undefined1 local_70 [8];
  undefined8 local_68;
  
  piVar4 = (int *)FUN_82efc8fc();
  if (param_4 < piVar4[0x56]) {
    uVar1 = *(uint *)(param_2 + 0x10);
    uVar2 = *(uint *)(param_2 + 0x18);
    if (((int)uVar1 < *piVar4) && (-1 < (int)uVar1)) {
      uVar6 = ((ulonglong)uVar1 + ((ulonglong)uVar1 & 0x7fffffff) * 2 & 0xffffff) * 0x100 +
              (ulonglong)(uint)piVar4[1];
    }
    else {
      uVar6 = 0;
    }
    if (((int)uVar2 < *piVar4) && (-1 < (int)uVar2)) {
      uVar5 = ((ulonglong)uVar2 + ((ulonglong)uVar2 & 0x7fffffff) * 2 & 0xffffff) * 0x100 +
              (ulonglong)(uint)piVar4[1];
    }
    else {
      uVar5 = 0;
    }
    if (((uVar6 & 0xffffffff) != 0) && ((uVar5 & 0xffffffff) != 0)) {
      dVar9 = (double)*(float *)(param_2 + 0xc);
      uVar1 = (uint)*(float *)(param_2 + 0xc);
      local_80[0] = (longlong)(int)uVar1;
      dVar8 = (double)*(float *)(param_2 + 0x14);
      uVar2 = (((int)uVar1 >> 1) + (uint)((int)uVar1 < 0 && (uVar1 & 1) != 0)) * 2;
      uVar7 = extraout_f1;
      if (param_4 < 0) {
        func_0x82237650(dVar9,uVar6);
        if (uVar1 != uVar2) {
          func_0x822389d8((double)(float)(dVar9 + 1.0),0x3fe0000000000000,uVar6);
        }
      }
      else {
        func_0x82237650(dVar9,uVar6);
        if (uVar1 != uVar2) {
          func_0x822389d8((double)(float)(dVar9 + 1.0),0x3fe0000000000000,uVar6);
        }
      }
      func_0x822389d8(dVar8,uVar7,uVar5);
      piVar4 = (int *)param_3;
      altv207_13(in_vs32,in_vs39);
      altv207_13(in_vs39,in_vs40);
      altv207_13(in_vs39,in_vs41);
      altv207_13(in_vs39,in_vs42);
      local_68 = *(undefined8 *)(param_2 + 0x38);
      puVar3 = (undefined4 *)((uint)(piVar4 + 0x10) & 0xfffffff0);
      *puVar3 = in_register_000103d0;
      puVar3[1] = in_register_000103d4;
      puVar3[2] = in_register_000103d8;
      puVar3[3] = in_vr61;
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
      puVar3 = (undefined4 *)((uint)(piVar4 + 0x14) & 0xfffffff0);
      *puVar3 = in_register_000103c0;
      puVar3[1] = in_register_000103c4;
      puVar3[2] = in_register_000103c8;
      puVar3[3] = in_vr60;
      local_80[0] = CONCAT44(*(undefined4 *)(param_2 + 0x90),local_80[0]._4_4_);
      (**(code **)(*piVar4 + 0x94))
                (param_3,*(undefined4 *)(param_2 + 0x20),local_70,local_80,
                 *(undefined4 *)(param_2 + 0x24));
    }
  }
  return;
}

