// rea decompile_all
// name: FUN_82cf60e8
// address: 0x82cf60e8
// body: available
// range: 0x82cf60e8-0x82cf63cb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 28d819b569e59e221ebed1e04c31c6aa3e86e6dbf22372dfbf91b7c1ef699b0a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_playable_probe/seeds.tsv (sha256 c815bfbbed39760aa602cdb1d3f70214f3b22440a917b39ecfcd0bdb5d701feb: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf60e8(undefined8 param_1,double param_2,double param_3,double param_4,double param_5,
                 double param_6,double param_7)

{
  int iVar1;
  ulonglong in_r7;
  double dVar2;
  double extraout_f1;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  undefined4 in_stack_0000005c;
  int in_stack_00000064;
  float local_220;
  float local_21c;
  float local_218;
  float local_214;
  float local_210;
  float local_20c;
  float local_208;
  float local_204;
  float local_200;
  float local_1fc;
  float local_1f8;
  float local_1f4;
  float local_1f0;
  float local_1ec;
  float local_1e8;
  float local_1e4;
  float local_1e0;
  float local_1dc;
  undefined4 local_1d8;
  undefined4 local_1d4;
  float local_1d0;
  float local_1cc;
  float local_1c8;
  float local_1c4;
  float local_1c0;
  float local_1bc;
  float local_1b8;
  float local_1b4;
  float local_1b0;
  float local_1ac;
  float local_1a8;
  float local_1a4;
  float local_1a0;
  float local_19c;
  float local_198;
  float local_194;
  undefined **local_190 [42];
  undefined8 local_e8;
  undefined4 local_b0;
  undefined4 local_a8;
  
  FUN_82efc90c();
  iVar1 = FUN_82efd1a4();
  dVar3 = extraout_f1;
  func_0x8275a728(local_190);
  dVar2 = (double)(float)((double)DAT_83335ac4 * param_3);
  dVar11 = 0.0;
  local_190[0] = &PTR_FUN_82143d68;
  dVar10 = 1.0;
  dVar7 = 0.01745329238474369;
  dVar9 = (double)(float)(dVar2 * param_4);
  dVar6 = (double)(float)(dVar2 * param_5);
  local_1d8 = 0;
  local_1d4 = 0x3f800000;
  local_1dc = (float)(param_2 * dVar2 + (double)(*(uint *)(DAT_833b98b8 + 0xa8) >> 1));
  local_1e0 = (float)(dVar3 * dVar2 + (double)(*(uint *)(DAT_833b98b8 + 0xa4) >> 1));
  func_0x8275c1b8(0,0,(double)(*(float *)(&DAT_82143d24 + (int)((in_r7 & 0xffffffff) << 2)) *
                              0.017453292),local_190);
  func_0x8275c608(local_190,&local_1e0);
  if (*(undefined8 **)(iVar1 + 0x7c) != (undefined8 *)0x0) {
    func_0x82759f58(local_190,**(undefined8 **)(iVar1 + 0x7c));
    local_e8 = *(undefined8 *)(in_stack_00000064 + 8);
  }
  dVar2 = (double)(float)(param_7 - 22.5);
  dVar4 = (double)(float)((double)(float)(param_6 - 22.5) * dVar7);
  dVar3 = (double)FUN_82efdc58(dVar4);
  dVar8 = (double)(float)(dVar2 * dVar7);
  dVar5 = (double)(float)dVar3;
  dVar3 = (double)FUN_82efdc58(dVar8);
  dVar7 = (double)(float)dVar3;
  dVar3 = (double)FUN_82efdc58(dVar4);
  dVar2 = (double)(float)dVar3;
  dVar3 = (double)FUN_82efdc58(dVar8);
  local_200 = (float)dVar11;
  local_1f8 = (float)dVar11;
  local_1f4 = (float)dVar10;
  local_1f0 = (float)dVar11;
  local_1e8 = (float)dVar11;
  local_1e4 = (float)dVar10;
  local_220 = (float)dVar11;
  local_218 = (float)dVar11;
  local_214 = (float)dVar10;
  local_210 = (float)dVar11;
  local_208 = (float)dVar11;
  local_204 = (float)dVar10;
  local_21c = -(float)(dVar9 / dVar2);
  local_20c = -(float)(dVar9 / (double)(float)dVar3);
  local_1fc = -(float)((double)(float)(dVar10 / dVar5) * dVar6 -
                      -(double)(float)((double)(float)(dVar10 / dVar5) * dVar9));
  local_1ec = -(float)((double)(float)(dVar10 / dVar7) * dVar6 -
                      -(double)(float)((double)(float)(dVar10 / dVar7) * dVar9));
  func_0x8279e2a8(dVar4,&local_200);
  func_0x8279e2a8(dVar8,&local_1f0);
  func_0x8279e2a8(dVar4,&local_220);
  func_0x8279e2a8(dVar8,&local_210);
  local_1c8 = (float)dVar11;
  local_1c4 = (float)dVar10;
  local_1b8 = (float)dVar11;
  local_1b4 = (float)dVar10;
  local_1a8 = (float)dVar11;
  local_1a4 = (float)dVar10;
  local_198 = (float)dVar11;
  local_194 = (float)dVar10;
  local_1d0 = local_200;
  local_1cc = local_1fc;
  local_1c0 = local_1f0;
  local_1bc = local_1ec;
  local_1b0 = local_220;
  local_1ac = local_21c;
  local_1a0 = local_210;
  local_19c = local_20c;
  if (*(uint *)(DAT_833c80b4 + 0x18) < 0x34) {
    iVar1 = 0;
  }
  else {
    iVar1 = *(int *)(*(int *)(DAT_833c80b4 + 0x1c) + 0xcc);
  }
  local_b0 = *(undefined4 *)(iVar1 + 0x20);
  local_a8 = 0xffffffff;
  func_0x8275c890(local_190,&local_1d0);
  func_0x8275b070(local_190,iVar1,&local_1d0,in_stack_0000005c);
  local_190[0] = &PTR_FUN_82143d68;
  func_0x8275a3f8(local_190);
  FUN_82efd1f0();
  return;
}

