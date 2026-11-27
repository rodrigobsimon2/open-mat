// rea decompile_all
// name: FUN_82e749e8
// address: 0x82e749e8
// body: available
// range: 0x82e749e8-0x82e74edf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 51c90e607454e6e1c2aa41673657ca07efe5c92eeb320b030becc2fc75ceb184
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_weights_probe/seeds.tsv (sha256 0d29c2fc7e4289891e26c675512f04299e241d195f247e1a57e9ab2560a363fa: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82e749e8(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  int *piVar3;
  int iVar4;
  int iVar5;
  char cVar7;
  int iVar6;
  undefined8 uVar2;
  undefined8 uVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  undefined1 auStack_198 [36];
  int local_174;
  undefined4 local_160;
  undefined4 uStack_15c;
  undefined4 local_158;
  undefined4 uStack_154;
  undefined4 local_150;
  undefined4 uStack_14c;
  undefined4 local_148;
  undefined4 uStack_144;
  undefined4 local_140;
  undefined4 uStack_13c;
  undefined4 local_138;
  undefined4 uStack_134;
  undefined4 local_130;
  undefined4 uStack_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  int local_110;
  int local_10c;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_e8;
  int local_cc;
  undefined1 auStack_c0 [192];
  
  piVar3 = (int *)FUN_82efc8f4();
  FUN_82efcac0(&local_110);
  local_160 = 0;
  uStack_15c = 0;
  dVar11 = 0.0;
  local_158 = 0;
  local_150 = 0;
  uStack_154 = 0xffffffff;
  uStack_144 = 0;
  uStack_14c = 0;
  local_148 = 0;
  uVar8 = 0;
  local_140 = 8;
  uStack_13c = 1;
  local_138 = 0;
  uStack_134 = 0xffffffff;
  local_130 = 0;
  uStack_12c = 0;
  local_128 = 0;
  local_124 = 0xffffffff;
  local_120 = 0xffffffff;
  local_11c = 0xffffffff;
  local_118 = 0;
  local_114 = 0;
  dVar10 = (double)*(float *)(piVar3[0x1bb9] + 0x30);
  dVar9 = (double)func_0x822427c0();
  dVar9 = (double)(float)(dVar9 - dVar10);
  if (dVar9 < 1.0) {
    dVar9 = 1.0;
  }
  iVar6 = piVar3[0xc10];
  FUN_82efcac0(&local_160,(ulonglong)(uint)piVar3[0x1bb9] + 0x330,0x50);
  if ((piVar3[0x1b0e] == 0) || (piVar3[0x1b18] == -1)) {
    func_0x82c1d0d0(piVar3);
    piVar3[0x1456] = -1;
    piVar3[0x1455] = -2;
    if (((piVar3[0x1b0e] != 0) &&
        (((piVar3[0x1b18] == -1 && (iVar4 = (**(code **)(*piVar3 + 0xbc))(piVar3), -1 < iVar4)) &&
         (iVar4 < 10)))) && (iVar4 = *(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08), iVar4 != 0)) {
      func_0x82c1d0d0(iVar4);
      *(undefined4 *)(iVar4 + 0x5154) = 0xfffffffe;
      *(undefined4 *)(iVar4 + 0x5158) = 0xffffffff;
    }
  }
  if (piVar3[0x154a] != 0) {
    iVar4 = 0;
    if ((*(int *)(piVar3[0x1bb9] + 0x580) != 0) ||
       (bVar1 = false, *(int *)(piVar3[0x1bb9] + 0x57c) != 0)) {
      bVar1 = true;
    }
    iVar5 = func_0x82ba2f78(piVar3,&local_160);
    if ((((iVar5 != 0) || (iVar5 = func_0x82ba3030(piVar3,&local_160), iVar5 != 0)) &&
        (DAT_8333a284 == 1)) || (bVar1)) {
      local_174 = iVar6;
      FUN_82efcac0(auStack_198,&local_128,0x18);
      iVar4 = func_0x82e743b0(dVar10,dVar9,piVar3[0x154a],CONCAT44(local_160,uStack_15c),
                              CONCAT44(local_158,uStack_154),CONCAT44(local_150,uStack_14c),
                              CONCAT44(local_148,uStack_144),CONCAT44(local_140,uStack_13c),
                              CONCAT44(local_138,uStack_134),CONCAT44(local_130,uStack_12c));
    }
    if (*(int *)(piVar3[0x1bb9] + 0x588) != 0) {
      func_0x82ca0170(dVar9,piVar3);
    }
    if ((((((piVar3[0xe6a] != 0) && (piVar3[0xe6e] != 0)) &&
          (cVar7 = func_0x82904660(piVar3 + 0x1675), cVar7 != '\0')) &&
         ((dVar11 < (double)(float)piVar3[0x1727] &&
          (iVar6 = func_0x82b8f880(piVar3,10), iVar6 != 0)))) &&
        ((*(short *)(iVar6 + 4) == 0x17 || (*(short *)(iVar6 + 4) == 0x22)))) &&
       (piVar3[0x1777] == 0)) {
      func_0x82baa568(piVar3,10,0);
    }
    iVar6 = func_0x82d680d8(piVar3);
    piVar3[0xf2d] = iVar6;
    func_0x82dbc278((double)(DAT_833c80f0 * DAT_8333a044),piVar3[0x154a]);
    bVar1 = false;
    if (((DAT_83574a08 == 0) || (iVar6 = (**(code **)(*piVar3 + 0xbc))(piVar3), iVar6 < 0)) ||
       (9 < iVar6)) {
      iVar6 = 0;
    }
    else {
      iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
    }
    if ((iVar6 != 0) &&
       ((*(int *)(iVar6 + 0x6cc8) != 0 || (bVar1 = false, *(int *)(iVar6 + 0x6ccc) != 0)))) {
      bVar1 = true;
    }
    if (((piVar3[0x1b0e] == 0) || (piVar3[0x1b18] == -1)) && (!bVar1)) {
      uVar2 = func_0x82dbee28(auStack_c0,piVar3[0x154a]);
      FUN_82efcac0(&local_110,uVar2,0x50);
    }
    cVar7 = func_0x82904660(&local_110);
    if (cVar7 != '\0') {
      if (((local_10c == 2) &&
          (((0 < local_110 && (local_110 < 9)) ||
           ((((local_110 == 0x2b || ((local_110 == 0x2c || (local_110 == 0x2d)))) ||
             (local_110 == 0x30)) || (local_110 == 0x2f)))))) ||
         (((local_cc == 1 || (local_cc == 0x14)) || (local_cc == 0x1c)))) {
        uVar8 = func_0x82ba9f78(auStack_c0,piVar3,&local_110);
        FUN_82efcac0(&local_110,uVar8,0x50);
        local_f8 = (**(code **)(*piVar3 + 0x180))(piVar3);
      }
      FUN_82efcac0(auStack_198,&local_128,0x18);
      cVar7 = func_0x82b7be60(&local_110,CONCAT44(local_160,uStack_15c),
                              CONCAT44(local_158,uStack_154),CONCAT44(local_150,uStack_14c),
                              CONCAT44(local_148,uStack_144),CONCAT44(local_140,uStack_13c),
                              CONCAT44(local_138,uStack_134),CONCAT44(local_130,uStack_12c));
      if ((cVar7 == '\0') && (iVar4 == 0)) {
        uVar8 = 0;
      }
      else {
        uVar8 = 1;
        iVar6 = func_0x82b9e9a8(piVar3,&local_160,&local_110);
        if (iVar6 != 0) {
          local_f4 = *(undefined4 *)(piVar3[0x1bb9] + 0x30);
          local_e8 = 0;
        }
      }
    }
  }
  FUN_82efcac0(param_2,&local_110,0x50);
  return uVar8;
}

