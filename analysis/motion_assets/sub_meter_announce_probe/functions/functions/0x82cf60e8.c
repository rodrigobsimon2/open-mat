// rea decompile_all
// name: FUN_82cf60e8
// address: 0x82cf60e8
// body: available
// range: 0x82cf60e8-0x82cf63cb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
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
  float fStack_220;
  float fStack_21c;
  float fStack_218;
  float fStack_214;
  float fStack_210;
  float fStack_20c;
  float fStack_208;
  float fStack_204;
  float fStack_200;
  float fStack_1fc;
  float fStack_1f8;
  float fStack_1f4;
  float fStack_1f0;
  float fStack_1ec;
  float fStack_1e8;
  float fStack_1e4;
  float fStack_1e0;
  float fStack_1dc;
  undefined4 uStack_1d8;
  undefined4 uStack_1d4;
  float fStack_1d0;
  float fStack_1cc;
  float fStack_1c8;
  float fStack_1c4;
  float fStack_1c0;
  float fStack_1bc;
  float fStack_1b8;
  float fStack_1b4;
  float fStack_1b0;
  float fStack_1ac;
  float fStack_1a8;
  float fStack_1a4;
  float fStack_1a0;
  float fStack_19c;
  float fStack_198;
  float fStack_194;
  undefined *apuStack_190 [42];
  undefined8 uStack_e8;
  undefined4 uStack_b0;
  undefined4 uStack_a8;
  
  FUN_82efc90c();
  iVar1 = FUN_82efd1a4();
  dVar3 = extraout_f1;
  func_0x8275a728(apuStack_190);
  dVar2 = (double)(float)((double)fRam83335ac4 * param_3);
  dVar11 = 0.0;
  apuStack_190[0] = &UNK_82143d68;
  dVar10 = 1.0;
  dVar7 = 0.01745329238474369;
  dVar9 = (double)(float)(dVar2 * param_4);
  dVar6 = (double)(float)(dVar2 * param_5);
  uStack_1d8 = 0;
  uStack_1d4 = 0x3f800000;
  fStack_1dc = (float)(param_2 * dVar2 + (double)(*(uint *)(iRam833b98b8 + 0xa8) >> 1));
  fStack_1e0 = (float)(dVar3 * dVar2 + (double)(*(uint *)(iRam833b98b8 + 0xa4) >> 1));
  func_0x8275c1b8(0,0,(double)(*(float *)(&UNK_82143d24 + (int)((in_r7 & 0xffffffff) << 2)) *
                              0.017453292),apuStack_190);
  func_0x8275c608(apuStack_190,&fStack_1e0);
  if (*(undefined8 **)(iVar1 + 0x7c) != (undefined8 *)0x0) {
    func_0x82759f58(apuStack_190,**(undefined8 **)(iVar1 + 0x7c));
    uStack_e8 = *(undefined8 *)(in_stack_00000064 + 8);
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
  fStack_200 = (float)dVar11;
  fStack_1f8 = (float)dVar11;
  fStack_1f4 = (float)dVar10;
  fStack_1f0 = (float)dVar11;
  fStack_1e8 = (float)dVar11;
  fStack_1e4 = (float)dVar10;
  fStack_220 = (float)dVar11;
  fStack_218 = (float)dVar11;
  fStack_214 = (float)dVar10;
  fStack_210 = (float)dVar11;
  fStack_208 = (float)dVar11;
  fStack_204 = (float)dVar10;
  fStack_21c = -(float)(dVar9 / dVar2);
  fStack_20c = -(float)(dVar9 / (double)(float)dVar3);
  fStack_1fc = -(float)((double)(float)(dVar10 / dVar5) * dVar6 -
                       -(double)(float)((double)(float)(dVar10 / dVar5) * dVar9));
  fStack_1ec = -(float)((double)(float)(dVar10 / dVar7) * dVar6 -
                       -(double)(float)((double)(float)(dVar10 / dVar7) * dVar9));
  func_0x8279e2a8(dVar4,&fStack_200);
  func_0x8279e2a8(dVar8,&fStack_1f0);
  func_0x8279e2a8(dVar4,&fStack_220);
  func_0x8279e2a8(dVar8,&fStack_210);
  fStack_1c8 = (float)dVar11;
  fStack_1c4 = (float)dVar10;
  fStack_1b8 = (float)dVar11;
  fStack_1b4 = (float)dVar10;
  fStack_1a8 = (float)dVar11;
  fStack_1a4 = (float)dVar10;
  fStack_198 = (float)dVar11;
  fStack_194 = (float)dVar10;
  fStack_1d0 = fStack_200;
  fStack_1cc = fStack_1fc;
  fStack_1c0 = fStack_1f0;
  fStack_1bc = fStack_1ec;
  fStack_1b0 = fStack_220;
  fStack_1ac = fStack_21c;
  fStack_1a0 = fStack_210;
  fStack_19c = fStack_20c;
  if (*(uint *)(iRam833c80b4 + 0x18) < 0x34) {
    iVar1 = 0;
  }
  else {
    iVar1 = *(int *)(*(int *)(iRam833c80b4 + 0x1c) + 0xcc);
  }
  uStack_b0 = *(undefined4 *)(iVar1 + 0x20);
  uStack_a8 = 0xffffffff;
  func_0x8275c890(apuStack_190,&fStack_1d0);
  func_0x8275b070(apuStack_190,iVar1,&fStack_1d0,in_stack_0000005c);
  apuStack_190[0] = &UNK_82143d68;
  func_0x8275a3f8(apuStack_190);
  FUN_82efd1f0();
  return;
}

