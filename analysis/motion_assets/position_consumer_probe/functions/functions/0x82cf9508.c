// rea decompile_all
// name: FUN_82cf9508
// address: 0x82cf9508
// body: available
// range: 0x82cf9508-0x82cf99ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 9415767a20e9e73bb6e4e09125494ea92571c60cad617515901528904eec86bb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/position_consumer_probe/seeds.tsv (sha256 5faa5871d3c778d89d0bd42238f3e09d6e13a061cebe4a10963603d1dbcfefdb: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf9508(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  uint uVar1;
  int iVar2;
  int iVar5;
  undefined8 uVar3;
  int iVar6;
  int iVar7;
  int iVar8;
  longlong lVar4;
  undefined4 uVar9;
  double extraout_f1;
  double dVar10;
  double dVar11;
  double dVar12;
  undefined8 in_stack_00000020;
  undefined8 in_stack_00000028;
  undefined8 in_stack_00000030;
  undefined8 in_stack_00000038;
  undefined8 in_stack_00000040;
  undefined8 in_stack_00000048;
  int in_stack_00000074;
  int in_stack_00000084;
  
  iVar5 = FUN_82efc8f0();
  uVar9 = *(undefined4 *)(iVar5 + 0x128);
  in_stack_00000020._4_4_ = (int)param_3;
  dVar11 = extraout_f1;
  in_stack_00000020 = param_3;
  in_stack_00000028 = param_4;
  in_stack_00000030 = param_5;
  in_stack_00000038 = param_6;
  in_stack_00000040 = param_7;
  in_stack_00000048 = param_8;
  if (in_stack_00000020._4_4_ == 3) {
    uVar3 = func_0x82b9c7e8(uVar9,&stack0x00000020);
    iVar6 = func_0x82b97330(uVar9,uVar3);
  }
  else {
    uVar3 = func_0x82b994e8();
    iVar6 = func_0x82b99578(uVar9,uVar3);
  }
  if (((iVar6 == 0) || (*(short *)(iVar6 + 0xc) < 200)) || (0xfd < *(short *)(iVar6 + 0xc))) {
    iVar6 = (**(code **)(**(int **)(iVar5 + 0x128) + 0xbc))();
    if ((iVar6 < 0) || (9 < iVar6)) {
      iVar6 = 0;
    }
    else {
      iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
    }
    *(undefined4 *)(iVar5 + 0x230) = 0;
    *(undefined4 *)(iVar5 + 0x13c) = 0;
    *(undefined4 *)(iVar5 + 300) = 8;
    *(undefined4 *)(iVar5 + 0x160) = 0;
    dVar12 = 0.0;
    *(undefined4 *)(iVar5 + 0x168) = 0;
    *(undefined4 *)(iVar5 + 0x174) = 0;
    *(undefined4 *)(iVar5 + 0x158) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0x15c) = 2;
    *(undefined4 *)(iVar5 + 0x164) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0x180) = 0;
    *(undefined4 *)(iVar5 + 0x18c) = 0;
    *(undefined4 *)(iVar5 + 0x184) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0x188) = 0;
    *(undefined4 *)(iVar5 + 400) = 0;
    *(undefined4 *)(iVar5 + 0x194) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0x198) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0x19c) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0x1f8) = 0;
    *(undefined4 *)(iVar5 + 0x130) = 1;
    FUN_82efcac0(iVar5 + 0x158,&stack0x00000020,0x50);
    func_0x82cf88c8(iVar5,0,0);
    *(undefined4 *)(iVar5 + 0x220) = 0;
    iVar7 = func_0x82b9c8a8(*(undefined4 *)(iVar5 + 0x128),&stack0x00000020);
    if (iVar7 != 0) {
      dVar10 = (double)func_0x82ef2470();
      *(int *)(iVar5 + 0x140) = (int)dVar10;
      dVar10 = (double)func_0x82ef2560(iVar7);
      *(int *)(iVar5 + 0x144) = (int)dVar10;
      uVar1 = *(uint *)(iVar7 + 0x28);
      *(float *)(iVar5 + 0x14c) = (float)(uVar1 >> 9 & 0x7f) * 0.01;
      *(float *)(iVar5 + 0x148) = (float)(uVar1 >> 0x10 & 0x7f) * 0.01;
      if ((*(uint *)(iVar7 + 0x3c) & 0xfc000000) == 0x10000000) {
        uVar1 = *(uint *)(iVar7 + 0x3c) >> 0x14 & 0x3f;
        if ((uVar1 == 0) || ((0xd < uVar1 && (uVar1 < 0x11)))) {
          *(undefined4 *)(iVar5 + 0x220) = 1;
        }
        else {
          *(undefined4 *)(iVar5 + 0x220) = 0;
        }
      }
    }
    iVar8 = func_0x82c8be68(iVar6);
    *(undefined4 *)(iVar8 + 300) = 8;
    *(undefined4 *)(iVar8 + 0x130) = 0;
    *(undefined4 *)(iVar8 + 0x13c) = 0;
    *(float *)(iVar8 + 0x168) = (float)dVar12;
    *(float *)(iVar8 + 0x174) = (float)dVar12;
    *(undefined4 *)(iVar8 + 0x158) = 0xffffffff;
    *(undefined4 *)(iVar8 + 0x15c) = 2;
    *(undefined4 *)(iVar8 + 0x160) = 0;
    *(undefined4 *)(iVar8 + 0x164) = 0xffffffff;
    *(undefined4 *)(iVar8 + 0x180) = 0;
    *(undefined4 *)(iVar8 + 0x18c) = 0;
    *(undefined4 *)(iVar8 + 0x184) = 0xffffffff;
    *(undefined4 *)(iVar8 + 0x188) = 0;
    *(undefined4 *)(iVar8 + 400) = 0;
    *(undefined4 *)(iVar8 + 0x194) = 0xffffffff;
    *(undefined4 *)(iVar8 + 0x198) = 0xffffffff;
    *(undefined4 *)(iVar8 + 0x19c) = 0xffffffff;
    *(undefined4 *)(iVar8 + 0x1f8) = 0;
    if (DAT_8344ac98 != 0) {
      func_0x82b8c710();
    }
    if (*(int *)((int)param_2 + 0x552c) == 0) {
      *(undefined4 *)(iVar5 + 0x1fc) = 0;
    }
    else {
      func_0x82d847a8(param_2,iVar5 + 0x1fc);
    }
    iVar2 = in_stack_00000074;
    iVar8 = *(int *)(iVar5 + 0x128);
    *(int *)(iVar5 + 0x1f8) = in_stack_00000074;
    if ((*(int *)(iVar8 + 0x2c94) != 0) || (uVar9 = 0, *(int *)(iVar8 + 0x2c98) != 0)) {
      uVar9 = 1;
    }
    *(undefined4 *)(iVar5 + 0x98) = uVar9;
    if ((*(int *)(iVar6 + 0x2c94) != 0) || (uVar9 = 0, *(int *)(iVar6 + 0x2c98) != 0)) {
      uVar9 = 1;
    }
    *(undefined4 *)(iVar5 + 0x9c) = uVar9;
    *(undefined4 *)(iVar5 + 0xa0) = *(undefined4 *)(iVar8 + 0x2ca0);
    *(undefined4 *)(iVar5 + 0xa4) = *(undefined4 *)(iVar6 + 0x2ca0);
    if (in_stack_00000084 == 0) {
      uVar9 = *(undefined4 *)(iVar8 + 0x664);
    }
    else {
      iVar7 = func_0x82b9c8a8(iVar8);
      uVar9 = *(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x664);
    }
    uVar3 = func_0x82ccf5d8(iVar7,uVar9);
    lVar4 = func_0x82b33760();
    func_0x82cce158(lVar4 + 0x80,0,uVar3);
    lVar4 = func_0x82b33760();
    func_0x82cce190(lVar4 + 0x80,0,1);
    if (iVar2 == 5) {
      func_0x82b33760();
      func_0x82b38808();
    }
    *(undefined4 *)(iVar5 + 0x248) = 10;
    func_0x82cf3ff8(iVar5,*(undefined4 *)(iVar5 + 0x128),iVar6,*(undefined4 *)(iVar5 + 0x1f8),10);
    if (dVar11 <= dVar12) {
      if (dVar11 < dVar12) {
        *(float *)(iVar5 + 0x54) = (float)((double)*(float *)(iVar5 + 0x54) - dVar11);
      }
    }
    else {
      *(float *)(iVar5 + 0x38) = (float)((double)*(float *)(iVar5 + 0x38) + dVar11);
    }
    *(float *)(iVar5 + 0x21c) = (float)dVar12;
    *(undefined4 *)(iVar5 + 0x214) = 0;
    *(float *)(iVar5 + 0x218) = (float)dVar12;
    iVar7 = iVar5 + 0xa8;
    func_0x82cf4810(iVar7,*(undefined4 *)(iVar5 + 0x128),iVar6,*(undefined4 *)(iVar5 + 0x1f8),
                    *(undefined4 *)(iVar5 + 0x248));
    func_0x82cf5b58(dVar12,iVar7,*(undefined4 *)(iVar5 + 0x128));
    func_0x82cf7bd8(iVar7,iVar6);
    func_0x82cf45c0(iVar5);
    *(undefined4 *)(iVar5 + 0x224) = 1;
    *(undefined4 *)(iVar5 + 0x234) = 0;
    iVar5 = *(int *)(*(int *)(iVar5 + 0x128) + 0x664);
    if (((-1 < iVar5) && (iVar5 < 2)) &&
       (iVar5 = *(int *)((iVar5 + 1) * 4 + DAT_83574a68), iVar5 != 0)) {
      func_0x82bb59f8(iVar5,0x12,0);
    }
    iVar5 = *(int *)(iVar6 + 0x664);
    if (((-1 < iVar5) && (iVar5 < 2)) &&
       (iVar5 = *(int *)((iVar5 + 1) * 4 + DAT_83574a68), iVar5 != 0)) {
      func_0x82bb59f8(iVar5,0x12,0);
    }
  }
  else if (DAT_8344ac98 != 0) {
    iVar5 = *(int *)(*(int *)(iVar5 + 0x128) + 0x664);
    if (iVar5 == 0) {
      func_0x82b87d80(DAT_8344ac98,3,1);
    }
    else if (iVar5 == 1) {
      func_0x82b87d80(DAT_8344ac98,4,1);
    }
  }
  return;
}

