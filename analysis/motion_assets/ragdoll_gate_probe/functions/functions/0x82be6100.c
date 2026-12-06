// rea decompile_all
// name: FUN_82be6100
// address: 0x82be6100
// body: available
// range: 0x82be6100-0x82be6433 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be6100(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int in_r0;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  int *in_r13;
  double dVar8;
  double dVar9;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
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
  undefined4 local_140;
  undefined2 local_13c;
  undefined2 local_13a;
  undefined2 local_138;
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [16];
  undefined1 auStack_110 [16];
  undefined1 auStack_100 [16];
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  char local_d8 [24];
  undefined1 auStack_c0 [4];
  undefined2 local_bc;
  undefined2 local_ba;
  undefined2 local_b8;
  undefined4 local_6c;
  undefined4 local_68;
  float local_64;
  float local_60;
  undefined4 local_54;
  undefined4 local_50;
  
  iVar3 = FUN_82efc904();
  func_0x830de9d0(&local_140);
  func_0x830de9d0(auStack_c0);
  dVar9 = -0.10000000149011612;
  dVar8 = 2.0;
  local_f0 = 0;
  altv207_13(in_vs32,in_vs37);
  local_e0 = 0xbdcccccd;
  altv207_13(in_vs32,in_vs43);
  altv207_13(in_vs32,in_vs42);
  uVar7 = *(undefined4 *)(iVar3 + 0x24);
  local_e4 = 0x40000000;
  local_d8[0xc] = 1;
  local_ec = 0x3e0f5c29;
  local_e8 = 0x3e4ccccd;
  local_dc = 0xbf733333;
  builtin_strncpy(local_d8,"?s33?",6);
  local_d8[6] = '\0';
  local_d8[7] = '\0';
  local_d8[8] = '?';
  local_d8[9] = 'L';
  local_d8[10] = -0x34;
  local_d8[0xb] = -0x33;
  puVar2 = (undefined4 *)((uint)(auStack_130 + in_r0) & 0xfffffff0);
  *puVar2 = in_register_000103f0;
  puVar2[1] = in_register_000103f4;
  puVar2[2] = in_register_000103f8;
  puVar2[3] = in_vr63;
  puVar2 = (undefined4 *)((uint)(auStack_120 + in_r0) & 0xfffffff0);
  *puVar2 = in_register_000103e0;
  puVar2[1] = in_register_000103e4;
  puVar2[2] = in_register_000103e8;
  puVar2[3] = in_vr62;
  puVar2 = (undefined4 *)((uint)(auStack_110 + in_r0) & 0xfffffff0);
  *puVar2 = in_register_000103d0;
  puVar2[1] = in_register_000103d4;
  puVar2[2] = in_register_000103d8;
  puVar2[3] = in_vr61;
  puVar2 = (undefined4 *)((uint)(auStack_100 + in_r0) & 0xfffffff0);
  *puVar2 = in_register_000103d0;
  puVar2[1] = in_register_000103d4;
  puVar2[2] = in_register_000103d8;
  puVar2[3] = in_vr61;
  local_140 = uVar7;
  func_0x82be24c0(auStack_c0,&local_140,0xffffffff82002290);
  local_60 = (float)dVar9;
  local_64 = (float)dVar8;
  local_6c = 0x3d4ccccd;
  local_68 = 0x3d4ccccd;
  local_54 = 0x3e800000;
  local_50 = 0x3ecccccd;
  local_13c = func_0x8262a198(uVar7,0xffffffff820018e0,0);
  local_13a = func_0x8262a198(uVar7,0xffffffff820018d4,0);
  local_138 = func_0x8262a198(uVar7,0xffffffff820018c8,0);
  iVar6 = *in_r13;
  piVar1 = *(int **)(*(int *)(iVar6 + 8) + 0x2c);
  iVar4 = (**(code **)(*piVar1 + 4))(piVar1,0xf0);
  *(undefined2 *)(iVar4 + 4) = 0xf0;
  uVar5 = func_0x830de928(iVar4,&local_140);
  *(undefined4 *)(iVar3 + 0xbb58) = uVar5;
  local_13c = func_0x8262a198(uVar7,0xffffffff820018bc,0);
  local_13a = func_0x8262a198(uVar7,0xffffffff820018b0,0);
  local_138 = func_0x8262a198(uVar7,0xffffffff820018a4,0);
  piVar1 = *(int **)(*(int *)(iVar6 + 8) + 0x2c);
  iVar4 = (**(code **)(*piVar1 + 4))(piVar1,0xf0);
  *(undefined2 *)(iVar4 + 4) = 0xf0;
  uVar5 = func_0x830de928(iVar4,&local_140);
  *(undefined4 *)(iVar3 + 0xbb5c) = uVar5;
  local_bc = func_0x8262a198(uVar7,0xffffffff82001934,0);
  local_ba = func_0x8262a198(uVar7,0xffffffff82001924,0);
  local_b8 = func_0x8262a198(uVar7,0xffffffff82001918,0);
  piVar1 = *(int **)(*(int *)(iVar6 + 8) + 0x2c);
  iVar4 = (**(code **)(*piVar1 + 4))(piVar1,0xf0);
  *(undefined2 *)(iVar4 + 4) = 0xf0;
  uVar5 = func_0x830de928(iVar4,auStack_c0);
  *(undefined4 *)(iVar3 + 0xbb60) = uVar5;
  local_bc = func_0x8262a198(uVar7,0xffffffff82001908,0);
  local_ba = func_0x8262a198(uVar7,0xffffffff820018f8,0);
  local_b8 = func_0x8262a198(uVar7,0xffffffff820018ec,0);
  piVar1 = *(int **)(*(int *)(iVar6 + 8) + 0x2c);
  iVar6 = (**(code **)(*piVar1 + 4))(piVar1,0xf0);
  *(undefined2 *)(iVar6 + 4) = 0xf0;
  uVar7 = func_0x830de928(iVar6,auStack_c0);
  *(undefined4 *)(iVar3 + 0xbb64) = uVar7;
  return;
}

