// rea decompile_all
// name: FUN_82e9ba58
// address: 0x82e9ba58
// body: available
// range: 0x82e9ba58-0x82e9bddf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f9e449f45f1bf6a48c896e9ee782add0d5696af803c63becbc2ebd0dff84b838
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_start_probe/seeds.tsv (sha256 65ec5b98343352bc572fae4db2d2628c8aa18f1605fb9a2fc734f5bf25241171: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e9ba58(void)

{
  short sVar1;
  bool bVar2;
  bool bVar3;
  int *piVar5;
  int iVar6;
  undefined8 uVar4;
  undefined4 uVar7;
  char cVar8;
  undefined8 extraout_f1;
  undefined8 uVar9;
  double dVar10;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  float local_140;
  undefined4 local_13c;
  undefined4 local_138;
  float local_134;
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
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  float local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  float local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined1 auStack_b0 [176];
  
  piVar5 = (int *)FUN_82efc8f4();
  uVar9 = extraout_f1;
  iVar6 = func_0x82b44780(DAT_83574a08);
  if (iVar6 == 0) {
    iVar6 = func_0x822c2840(piVar5[1]);
    bVar2 = false;
    bVar3 = false;
    func_0x82b975c8(piVar5[1]);
    if ((iVar6 == 0) ||
       (((sVar1 = *(short *)(iVar6 + 6), sVar1 != 0x192 && (sVar1 != 0x19e)) && (sVar1 != 0x19f))))
    {
      iVar6 = func_0x82b8f880(piVar5[1],8);
      if ((iVar6 != 0) &&
         ((((sVar1 = *(short *)(iVar6 + 6), sVar1 == 0x192 || (sVar1 == 0x19e)) || (sVar1 == 0x19f))
          && ((*(int *)(*(int *)(piVar5[1] + 0x6f0c) + 0x88) == 0 &&
              (*(int *)(piVar5[1] + 0x5dd4) == 0)))))) {
        bVar2 = true;
        bVar3 = true;
      }
    }
    else {
      bVar2 = true;
    }
    local_150 = 0;
    local_14c = 0;
    local_148 = 0;
    local_144 = 0xffffffff;
    local_13c = 0;
    dVar10 = 0.0;
    local_138 = 0;
    local_140 = 0.0;
    local_130 = 8;
    local_134 = 0.0;
    local_12c = 1;
    local_128 = 0;
    local_124 = 0xffffffff;
    local_120 = 0;
    local_11c = 0;
    local_118 = 0;
    local_114 = 0xffffffff;
    local_110 = 0xffffffff;
    local_10c = 0xffffffff;
    local_108 = 0;
    local_104 = 0;
    if (bVar2) {
      uVar4 = (**(code **)(*(int *)piVar5[1] + 0x20c))(auStack_b0);
      FUN_82efcac0(&local_150,uVar4,0x50);
    }
    else {
      local_150 = func_0x82e9b5f0(piVar5);
      local_140 = (float)dVar10;
      local_148 = 0;
      local_134 = (float)dVar10;
      local_14c = 2;
      local_144 = 0xffffffff;
      local_128 = 0;
      local_11c = 0;
      local_124 = 0xffffffff;
      local_120 = 0;
      local_118 = 0;
      local_114 = 0xffffffff;
      local_110 = 0xffffffff;
      local_10c = 0xffffffff;
    }
    local_138 = (**(code **)(*(int *)piVar5[1] + 0x180))();
    (**(code **)(*(int *)piVar5[1] + 0x1fc))((int *)piVar5[1],&local_150);
    uVar7 = (**(code **)(*piVar5 + 0x194))(piVar5,iVar6);
    *(undefined4 *)(piVar5[1] + 0x39e0) = uVar7;
    iVar6 = piVar5[1];
    *(undefined4 *)(iVar6 + 0x68dc) = 0x3f800000;
    func_0x82c8f0e8(dVar10,dVar10,iVar6,1);
    func_0x82c8be48(piVar5[1]);
    func_0x82dd48d8();
    func_0x82c8be58(piVar5[1]);
    func_0x82c8b8a0();
    func_0x82c8be68(piVar5[1]);
    func_0x82cf9268(uVar9);
    if ((bVar2) && (!bVar3)) {
      iVar6 = piVar5[1];
      if ((*(int *)(iVar6 + 0x39e0) == 0) &&
         ((*(int *)(iVar6 + 0x3d04) == 0 || (*(int *)(iVar6 + 0x3d0c) == -1)))) {
        local_f0 = (float)dVar10;
        local_100 = 0;
        local_e4 = (float)dVar10;
        local_fc = 0;
        local_f8 = 0;
        local_f4 = 0xffffffff;
        local_ec = 0;
        local_e8 = 0;
        local_e0 = 8;
        local_dc = 1;
        local_d8 = 0;
        local_d4 = 0xffffffff;
        local_d0 = 0;
        local_cc = 0;
        local_c8 = 0;
        local_c4 = 0xffffffff;
        local_c0 = 0xffffffff;
        local_bc = 0xffffffff;
        local_b8 = 0;
        local_b4 = 0;
        iVar6 = func_0x82c642a8(iVar6,&local_100,0);
        if ((iVar6 != 0) && (cVar8 = func_0x82904660(&local_100), cVar8 != '\0')) {
          func_0x82c5f948(piVar5[1],&local_100,0);
          iVar6 = (**(code **)(*(int *)piVar5[1] + 0xbc))();
          if ((-1 < iVar6) && (iVar6 < 10)) {
            iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
            if ((iVar6 != 0) &&
               (((*(int *)(iVar6 + 0x3044) == 0x18 && (iVar6 = func_0x82ba4bd8(), iVar6 != 0)) &&
                (*(int *)(iVar6 + 0xc2c) != 0)))) {
              *(undefined4 *)(iVar6 + 0xc2c) = 0;
            }
          }
        }
      }
    }
  }
  return;
}

