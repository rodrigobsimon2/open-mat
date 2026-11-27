// rea decompile_all
// name: FUN_82e80f68
// address: 0x82e80f68
// body: available
// range: 0x82e80f68-0x82e811d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1fad15869365f2b8afade26ed2202f9688443486c2303621e3c8da5a86a90038
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_brain_probe/seeds.tsv (sha256 480c2545935a63211de9ff8e92744455f773dbf84825e16df1373d80c178c738: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82e80f68(void)

{
  float *pfVar1;
  int in_r0;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined8 uVar2;
  undefined8 *puVar6;
  undefined4 uVar7;
  int iVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs43 [16];
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  undefined1 local_c0 [8];
  undefined8 local_b8;
  undefined1 local_b0 [12];
  undefined4 uStack_a4;
  undefined1 auStack_a0 [16];
  undefined8 local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined1 auStack_70 [112];
  
  iVar3 = FUN_82efc8f8();
  iVar4 = func_0x82b7b3a8(DAT_83574a08,*(undefined4 *)(*(int *)(iVar3 + 4) + 0x2efc));
  local_80 = *(undefined8 *)(iVar4 + 0x280);
  local_78 = *(undefined8 *)(iVar4 + 0x288);
  iVar4 = func_0x82cb66a0(*(undefined4 *)(iVar3 + 4),0);
  iVar4 = func_0x82cb66a0(*(undefined4 *)(iVar3 + 4),*(int *)(iVar4 + 0x6c60) != -1);
  iVar5 = func_0x82cb66a0(*(undefined4 *)(iVar3 + 4),0);
  uVar2 = func_0x82cb66a0(*(undefined4 *)(iVar3 + 4),*(int *)(iVar5 + 0x6c60) == -1);
  local_b8 = *(undefined8 *)(iVar4 + 0x58);
  altv300_21(in_vs32,in_vs39);
  altv207_13(in_vs32,in_vs38);
  altv207_13(in_vs35,in_vs37);
  pfVar1 = (float *)((uint)(local_c0 + in_r0) & 0xfffffff0);
  *pfVar1 = in_register_000103d0 + in_register_000103e0;
  pfVar1[1] = in_register_000103d4 + in_register_000103e4;
  pfVar1[2] = in_register_000103d8 + in_register_000103e8;
  pfVar1[3] = in_vr61 + in_vr62;
  altv207_13(in_vs32,in_vs43);
  pfVar1 = (float *)((uint)(local_b0 + in_r0) & 0xfffffff0);
  *pfVar1 = in_register_000103a0 * in_register_000103f0;
  pfVar1[1] = in_register_000103a4 * in_register_000103f0;
  pfVar1[2] = in_register_000103a8 * in_register_000103f0;
  pfVar1[3] = in_vr58 * in_register_000103f0;
  stack0xffffff58 = CONCAT44(local_b0._8_4_,local_b8._4_4_);
  func_0x82d68f60(auStack_a0,uVar2,iVar4 + 0x50);
  iVar4 = 0;
  dVar10 = (double)(6.2831855 / (float)(longlong)*(int *)(iVar3 + 0xc));
  dVar11 = (double)(longlong)*(short *)(*(int *)(iVar3 + 4) + 0x74fc);
  dVar9 = (double)(longlong)*(short *)(*(int *)(iVar3 + 4) + 0x74fe);
  if (0 < *(int *)(iVar3 + 0xc)) {
    iVar5 = 0;
    do {
      iVar8 = *(int *)(iVar3 + 8);
      *(float *)(iVar8 + iVar5) = DAT_833c80f0 * DAT_8333a044 + *(float *)(iVar8 + iVar5);
      iVar8 = iVar8 + iVar5;
      puVar6 = (undefined8 *)
               func_0x82e7ec60((double)(float)((double)(longlong)iVar4 * dVar10),dVar11,auStack_70,
                               local_b0,auStack_a0);
      local_90 = *puVar6;
      local_88 = puVar6[1];
      *(float *)(iVar8 + 0x20) = (float)dVar9;
      *(float *)(iVar8 + 0x30) = (float)dVar11;
      *(undefined4 *)(iVar8 + 0x24) = 0x7fffffff;
      *(undefined8 *)(iVar8 + 0x18) = local_88;
      *(undefined8 *)(iVar8 + 0x10) = local_90;
      uVar7 = func_0x82cbbcd8(*(undefined4 *)(iVar3 + 4),iVar8 + 0x10);
      *(undefined4 *)(iVar8 + 0x28) = uVar7;
      uVar7 = func_0x82e80770(local_b0,iVar8 + 0x10,&local_80);
      iVar4 = iVar4 + 1;
      *(undefined4 *)(iVar8 + 0x2c) = uVar7;
      iVar5 = iVar5 + 0x40;
    } while (iVar4 < *(int *)(iVar3 + 0xc));
  }
  return;
}

