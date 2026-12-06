// rea decompile_all
// name: FUN_82e16c08
// address: 0x82e16c08
// body: available
// range: 0x82e16c08-0x82e16eab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82e16e4c) */

void FUN_82e16c08(undefined8 param_1,undefined8 param_2,undefined4 param_3,undefined8 param_4,
                 undefined8 param_5,int param_6)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  uint uVar4;
  int in_r0;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  undefined4 uVar11;
  int *in_r13;
  undefined8 extraout_f1;
  undefined8 uVar12;
  undefined1 in_vs32 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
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
  undefined1 auStack_a0 [16];
  undefined1 auStack_90 [16];
  undefined1 auStack_80 [16];
  undefined4 *local_70;
  int local_6c;
  
  puVar5 = (undefined4 *)FUN_82efc8f4();
  if (((param_6 < 0) || (1 < param_6)) || (param_6 == 0)) {
    local_6c = puVar5[0xc];
  }
  else {
    if (param_6 != 1) {
      return;
    }
    if (puVar5[6] != 2) {
      return;
    }
    local_6c = puVar5[0xf];
  }
  if (local_6c != 0) {
    iVar8 = puVar5[4];
    altv207_13(in_vs32,in_vs38);
    iVar1 = puVar5[7];
    puVar6 = (undefined4 *)((uint)(auStack_a0 + in_r0) & 0xfffffff0);
    *puVar6 = in_register_000103f0;
    puVar6[1] = in_register_000103f4;
    puVar6[2] = in_register_000103f8;
    puVar6[3] = in_vr63;
    altv207_13(in_vs38,in_vs59);
    altv207_13(in_vs38,in_vs60);
    puVar6 = (undefined4 *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
    *puVar6 = in_register_000103e0;
    puVar6[1] = in_register_000103e4;
    puVar6[2] = in_register_000103e8;
    puVar6[3] = in_vr62;
    puVar6 = (undefined4 *)((uint)(auStack_80 + in_r0) & 0xfffffff0);
    *puVar6 = in_register_000103d0;
    puVar6[1] = in_register_000103d4;
    puVar6[2] = in_register_000103d8;
    puVar6[3] = in_vr61;
    if (iVar8 == iVar1) {
      uVar11 = puVar5[3];
    }
    else {
      uVar11 = 0;
    }
    puVar5[10] = uVar11;
    if (*(int *)(puVar5[0x12] + 0xc) == *(int *)(*(int *)(puVar5[0x12] + 0x2c) + 0x1c)) {
      local_70 = (undefined4 *)param_3;
      entry(extraout_f1,puVar5,auStack_a0,puVar5 + 7,*puVar5,param_5);
    }
    else {
      uVar12 = extraout_f1;
      if (iVar1 == 0) {
        puVar6 = (undefined4 *)0x0;
        puVar7 = puVar5;
      }
      else {
        puVar7 = *(undefined4 **)(*in_r13 + 8);
        uVar4 = iVar1 * 0x30 + 0x7fU & 0xffffff80;
        puVar6 = (undefined4 *)puVar7[3];
        uVar10 = (int)puVar6 + uVar4;
        if (((int)puVar7[2] < (int)uVar4) || ((uint)puVar7[4] < uVar10)) {
          puVar6 = (undefined4 *)func_0x824be8c8();
          puVar7 = puVar6;
        }
        else {
          puVar7[3] = uVar10;
        }
      }
      iVar8 = 0;
      if (0 < *(int *)(*(int *)(puVar5[0x12] + 0x2c) + 0x1c)) {
        iVar9 = 0;
        do {
          iVar2 = *(int *)(*(int *)(puVar5[0x12] + 0x20) + iVar9);
          if (-1 < iVar2) {
            altv207_13(in_vs42,in_vs39);
            puVar3 = (undefined4 *)((int)puVar6 + in_r0 + iVar2 * 0x30 & 0xfffffff0);
            *puVar3 = in_register_000103c0;
            puVar3[1] = in_register_000103c4;
            puVar3[2] = in_register_000103c8;
            puVar3[3] = in_vr60;
            altv207_13(in_vs42,in_vs40);
            puVar3 = (undefined4 *)((uint)(puVar6 + iVar2 * 0xc + 4) & 0xfffffff0);
            *puVar3 = in_register_000103b0;
            puVar3[1] = in_register_000103b4;
            puVar3[2] = in_register_000103b8;
            puVar3[3] = in_vr59;
            altv207_13(in_vs32,in_vs42);
            puVar3 = (undefined4 *)((uint)(puVar6 + iVar2 * 0xc + 8) & 0xfffffff0);
            *puVar3 = in_register_000103a0;
            puVar3[1] = in_register_000103a4;
            puVar3[2] = in_register_000103a8;
            puVar3[3] = in_vr58;
          }
          iVar8 = iVar8 + 1;
          iVar9 = iVar9 + 4;
        } while (iVar8 < *(int *)(*(int *)(puVar5[0x12] + 0x2c) + 0x1c));
      }
      local_70 = puVar6;
      entry(uVar12,puVar7,auStack_a0,puVar5 + 7,*puVar5,param_5);
      iVar8 = *(int *)(*in_r13 + 8);
      uVar4 = iVar1 * 0x30 + 0x7fU & 0xffffff80;
      if (((*(int *)(iVar8 + 8) < (int)uVar4) || (uVar4 + (int)puVar6 != *(int *)(iVar8 + 0xc))) ||
         (*(undefined4 **)(iVar8 + 0x14) == puVar6)) {
        func_0x824bebf0(iVar8,puVar6);
      }
      else {
        *(undefined4 **)(iVar8 + 0xc) = puVar6;
      }
    }
  }
  return;
}

