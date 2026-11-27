// rea decompile_all
// name: FUN_82e41b60
// address: 0x82e41b60
// body: available
// range: 0x82e41b60-0x82e41f7f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f9e449f45f1bf6a48c896e9ee782add0d5696af803c63becbc2ebd0dff84b838
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_start_probe/seeds.tsv (sha256 65ec5b98343352bc572fae4db2d2628c8aa18f1605fb9a2fc734f5bf25241171: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e41b60(void)

{
  bool bVar1;
  int *piVar3;
  int iVar4;
  undefined8 uVar2;
  int iVar5;
  char cVar6;
  undefined4 uVar7;
  double extraout_f1;
  double dVar8;
  double dVar9;
  double dVar10;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  float local_150;
  undefined4 local_14c;
  undefined4 local_148;
  float local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  float local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  float local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  ulonglong local_c0;
  undefined1 auStack_b0 [24];
  undefined4 local_98;
  
  piVar3 = (int *)FUN_82efc8fc();
  dVar8 = extraout_f1;
  (**(code **)(*(int *)piVar3[1] + 0x20c))(auStack_b0);
  local_98 = (**(code **)(*(int *)piVar3[1] + 0x180))();
  (**(code **)(*(int *)piVar3[1] + 0x1fc))((int *)piVar3[1],auStack_b0);
  iVar4 = func_0x822c2840(piVar3[1]);
  if ((iVar4 == 0) || (*(short *)(iVar4 + 4) != 10)) {
    func_0x82b975c8(piVar3[1]);
  }
  dVar10 = 1.0;
  *(undefined4 *)(piVar3[1] + 0x68dc) = 0x3f800000;
  iVar4 = piVar3[1];
  if (*(int *)(*(int *)(iVar4 + 0x6ee4) + 0x334) == 3) {
    uVar2 = func_0x82b9c7e8(iVar4,*(int *)(iVar4 + 0x6ee4) + 0x330);
    iVar4 = func_0x82b97330(iVar4,uVar2);
  }
  else {
    uVar2 = func_0x82b994e8();
    iVar4 = func_0x82b99578(iVar4,uVar2);
  }
  dVar9 = 0.0;
  if (((iVar4 != 0) && (*(short *)(iVar4 + 4) == 1)) &&
     (iVar4 = piVar3[1], *(int *)(iVar4 + 0x5634) != 0)) {
    *(float *)(iVar4 + 0x2c9c) =
         -(float)((double)(float)(dVar10 / (double)DAT_833c80f8) * dVar8 -
                 (double)*(float *)(iVar4 + 0x2c9c));
    local_c0 = func_0x82ecf7e8(0xe,0);
    local_c0 = local_c0 & 0xffff;
    if ((double)*(float *)(iVar4 + 0x2c9c) <= dVar9) {
      *(float *)(iVar4 + 0x2c9c) =
           (float)((double)((float)local_c0 * 1.5259022e-05 - 0.5) + dVar10) + 5.0;
      piVar3[0x17] = 1;
    }
  }
  iVar4 = (**(code **)(*(int *)piVar3[1] + 0x124))();
  iVar5 = (**(code **)(*(int *)piVar3[1] + 0xbc))((int *)piVar3[1]);
  if ((iVar5 < 0) || (9 < iVar5)) {
    uVar7 = 0;
  }
  else {
    uVar7 = *(undefined4 *)((iVar5 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar5 = func_0x82e39328(piVar3[1]);
  if ((iVar5 == 0) &&
     ((iVar5 = func_0x82e39458(piVar3[1]), iVar5 == 0 ||
      (iVar5 = func_0x82e39458(uVar7), iVar5 == 0)))) {
    piVar3[0x48] = 0;
    *(undefined4 *)(iVar4 + 0x36c) = 0;
    func_0x82d51200(iVar4);
    local_100 = (float)dVar9;
    local_f4 = (float)dVar9;
    local_110 = 0;
    local_10c = 0;
    local_108 = 0;
    local_104 = 0xffffffff;
    local_fc = 0;
    local_f8 = 0;
    local_f0 = 8;
    local_ec = 1;
    local_e8 = 0;
    local_e4 = 0xffffffff;
    local_e0 = 0;
    local_dc = 0;
    local_d8 = 0;
    local_d4 = 0xffffffff;
    local_d0 = 0xffffffff;
    local_cc = 0xffffffff;
    local_c8 = 0;
    local_c4 = 0;
    piVar3[0x49] = 0;
    piVar3[0x4a] = 0;
    FUN_82efcac0(piVar3 + 0x34,&local_110,0x50);
    *(undefined4 *)(piVar3[1] + 0x41e0) = 0;
  }
  else {
    *(undefined4 *)(iVar4 + 0x36c) = 1;
  }
  uVar2 = (**(code **)(*piVar3 + 0xc4))(piVar3,1);
  func_0x82c8f0e8(dVar9,dVar9,piVar3[1],uVar2);
  func_0x82c8be48(piVar3[1]);
  func_0x82dd48d8();
  func_0x82c8be58(piVar3[1]);
  func_0x82c8b8a0();
  func_0x82c8be68(piVar3[1]);
  func_0x82cf9268(dVar8);
  func_0x82c5ee08(piVar3[1]);
  iVar4 = func_0x822c2840(piVar3[1]);
  if ((iVar4 != 0) &&
     (((*(short *)(iVar4 + 4) == 0x15 || (*(short *)(iVar4 + 10) == 0x25f)) ||
      (*(short *)(iVar4 + 10) == 0x26b)))) {
    iVar4 = piVar3[1];
    if ((*(int *)(iVar4 + 0x3d04) == 0) ||
       ((*(int *)(iVar4 + 0x3d04) != 0 &&
        ((*(int *)(iVar4 + 0x3d0c) == 1 || (*(int *)(iVar4 + 0x3d0c) == 7)))))) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if ((*(int *)(*(int *)(iVar4 + 0x6ee4) + 0xb64) == 2) || (bVar1)) {
      local_150 = (float)dVar9;
      local_160 = 0;
      local_144 = (float)dVar9;
      local_15c = 0;
      local_158 = 0;
      local_154 = 0xffffffff;
      local_14c = 0;
      local_148 = 0;
      local_140 = 8;
      local_13c = 1;
      local_138 = 0;
      local_134 = 0xffffffff;
      local_130 = 0;
      local_12c = 0;
      local_128 = 0;
      local_124 = 0xffffffff;
      local_120 = 0xffffffff;
      local_11c = 0xffffffff;
      local_118 = 0;
      local_114 = 0;
      iVar4 = func_0x82c642a8(iVar4,&local_160,0);
      if ((iVar4 != 0) && (cVar6 = func_0x82904660(&local_160), cVar6 != '\0')) {
        func_0x82c5f948(piVar3[1],&local_160,0);
      }
    }
  }
  return;
}

