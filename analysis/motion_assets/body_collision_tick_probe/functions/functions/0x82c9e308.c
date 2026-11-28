// rea decompile_all
// name: FUN_82c9e308
// address: 0x82c9e308
// body: available
// range: 0x82c9e308-0x82c9ecf3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c9e308(void)

{
  short sVar1;
  float fVar2;
  int *piVar5;
  int iVar6;
  undefined8 uVar3;
  int iVar7;
  int iVar8;
  char cVar11;
  int iVar9;
  uint *puVar10;
  longlong lVar4;
  ulonglong uVar12;
  float *pfVar13;
  int *piVar14;
  double dVar15;
  double dVar16;
  undefined1 auStack_1a8 [24];
  float local_190;
  float local_18c;
  int local_188;
  int local_184;
  float local_180;
  int iStack_17c;
  undefined4 local_170;
  int local_16c;
  undefined4 local_168;
  undefined4 local_164;
  float local_160;
  float local_154;
  int local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  longlong local_120 [2];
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
  undefined4 local_c0;
  int local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_a4;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  
  piVar5 = (int *)FUN_82efc8ec();
  local_180 = (float)((uint)local_180 & 0xffffff);
  iStack_17c = 0;
  if ((piVar5[0xf57] != 0) && (piVar5[0xfa3] != 0)) {
    piVar5[0xf57] = 0;
  }
  if (piVar5[4000] != 0) {
    piVar5[0xfa1] = (int)(DAT_833c80f0 * DAT_8333a044 + (float)piVar5[0xfa1]);
  }
  FUN_82efcac0(&local_c0,(ulonglong)(uint)piVar5[0x1bb9] + 0x330,0x50);
  FUN_82efcac0(&local_170,&local_c0,0x50);
  iVar6 = func_0x82ba0000(piVar5);
  dVar16 = 0.0;
  if ((iVar6 == 0) || (piVar5[0x1b0e] == 0)) {
    if (local_bc != 3) goto LAB_82c9e448;
    uVar3 = func_0x82b9c7e8(piVar5,&local_c0);
    iVar6 = func_0x82b97330(piVar5,uVar3);
  }
  else {
    local_b0 = 0;
    local_a4 = 0;
    local_bc = 2;
    local_160 = 0.0;
    local_c0 = 0xffffffff;
    local_154 = 0.0;
    local_b8 = 0;
    local_b4 = 0xffffffff;
    local_98 = 0;
    local_8c = 0;
    local_94 = 0xffffffff;
    local_90 = 0;
    local_88 = 0;
    local_84 = 0xffffffff;
    local_80 = 0xffffffff;
    local_7c = 0xffffffff;
    local_170 = 0xffffffff;
    local_16c = 2;
    local_168 = 0;
    local_164 = 0xffffffff;
    local_148 = 0;
    local_13c = 0;
    local_144 = 0xffffffff;
    local_140 = 0;
    local_138 = 0;
    local_134 = 0xffffffff;
    local_130 = 0xffffffff;
    local_12c = 0xffffffff;
LAB_82c9e448:
    uVar3 = func_0x82b994e8(piVar5,&local_c0);
    iVar6 = func_0x82b99578(piVar5,uVar3);
  }
  if (local_16c == 3) {
    uVar3 = func_0x82b9c7e8(piVar5,&local_170);
    iVar7 = func_0x82b97330(piVar5,uVar3);
  }
  else {
    uVar3 = func_0x82b994e8();
    iVar7 = func_0x82b99578(piVar5,uVar3);
  }
  iVar8 = piVar5[0xbb9];
  if ((iVar8 < 0) || (9 < iVar8)) {
    piVar14 = (int *)0x0;
  }
  else {
    piVar14 = *(int **)((iVar8 + 0x5f) * 4 + DAT_83574a08);
  }
  local_190 = 1.0;
  dVar15 = (double)*(float *)(piVar5[0x1bb9] + 0x210);
  if ((((piVar14 == (int *)0x0) || (piVar5[0x1b0e] != 0)) ||
      ((iVar8 = (**(code **)(*piVar14 + 0xb8))(piVar14), iVar8 == 0 &&
       ((piVar14[2999] == 0 || (DAT_83541ebc != '\0')))))) ||
     (cVar11 = func_0x82b6f5d8(piVar5 + 0x1837), cVar11 == '\0')) {
LAB_82c9e58c:
    piVar5[0xbbb] = -1;
  }
  else {
    if (piVar14[2999] == 0) {
      iVar8 = piVar5[0xbba];
      func_0x82c5e408(piVar5,iVar8);
      piVar5[0xbba] = iVar8;
      goto LAB_82c9e58c;
    }
    func_0x82c5e540();
  }
  if (iVar6 != 0) {
    if ((((*(short *)(iVar6 + 2) == 1) &&
         ((((sVar1 = *(short *)(iVar6 + 4), sVar1 == 1 || (sVar1 == 6)) || (sVar1 == 0xb)) ||
          ((sVar1 == 0x10 || (sVar1 == 0x16)))))) || (*(short *)(iVar6 + 2) == 2)) ||
       (((*(short *)(iVar6 + 10) == 600 || (*(short *)(iVar6 + 8) == 500)) &&
        (cVar11 = func_0x82b6f5d8(piVar5 + 0x1675), cVar11 != '\0')))) {
      piVar5[0xe4e] = 0;
    }
  }
  func_0x828d5820(piVar5);
  local_184 = 0;
  local_188 = -1;
  iVar6 = (**(code **)(*piVar5 + 0x194))
                    (piVar5,&local_170,CONCAT44(local_180,iStack_17c),0,&local_184);
  if (iVar6 == 0) {
    iVar8 = func_0x822c2840();
    iVar6 = (**(code **)(*piVar5 + 0x198))(piVar5,&local_170,&local_190,&local_188);
    if ((iVar6 != 0) && (cVar11 = func_0x82904660(&local_170), cVar11 != '\0')) {
      iVar9 = func_0x822c1278(piVar5,&local_170);
      if (((iVar8 != 0) && ((*(short *)(iVar8 + 8) == 0x1fa && (iVar9 != 0)))) &&
         ((sVar1 = *(short *)(iVar9 + 4), sVar1 == 4 ||
          (((sVar1 == 0x195 || (sVar1 == 0xd)) || (*(short *)(iVar9 + 10) == 0x1fb)))))) {
        dVar15 = (double)*(float *)(piVar5[0x1bb9] + 0x210);
      }
      local_160 = (float)((double)local_160 + dVar15);
    }
  }
  else {
    local_160 = (float)((double)local_160 + dVar15);
    local_100 = (float)dVar16;
    local_110 = 0xffffffff;
    local_f4 = (float)dVar16;
    local_10c = 2;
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
    func_0x82b961a8(piVar5,&local_110,0);
  }
  if (((iVar7 == 0) || (*(short *)(iVar7 + 2) != 1)) ||
     (((sVar1 = *(short *)(iVar7 + 4), sVar1 != 1 && ((sVar1 != 6 && (sVar1 != 0xb)))) &&
      ((sVar1 != 0x10 && (sVar1 != 0x16)))))) {
    piVar5[0xe4c] = (int)(float)dVar16;
  }
  else {
    piVar5[0xe4c] = (int)(DAT_833c80f0 * DAT_8333a044 + (float)piVar5[0xe4c]);
  }
  cVar11 = func_0x82b6f5d8(&local_170);
  if (cVar11 != '\0') {
    FUN_82efcac0(&local_170,&local_c0,0x50);
  }
  cVar11 = func_0x82b6f5d8(&local_170);
  if (cVar11 == '\0') {
    if (iVar6 == 0) {
      iVar6 = piVar5[0x1bb9];
      FUN_82efcac0(auStack_1a8,iVar6 + 0x368,0x18);
      cVar11 = func_0x82b7be60(&local_170,*(undefined8 *)(iVar6 + 0x330),
                               *(undefined8 *)(iVar6 + 0x338),*(undefined8 *)(iVar6 + 0x340),
                               *(undefined8 *)(iVar6 + 0x348),*(undefined8 *)(iVar6 + 0x350),
                               *(undefined8 *)(iVar6 + 0x358),*(undefined8 *)(iVar6 + 0x360));
      if (cVar11 == '\0') goto LAB_82c9e9d0;
    }
    if ((DAT_83574a08 != 0) && (*(int *)(DAT_83574a08 + 0x2a4) != 0)) {
      if ((DAT_8335645c & 1) == 0) {
        DAT_8335645c = DAT_8335645c | 1;
        DAT_83356458 = 0xffffffff;
      }
      uVar12 = (ulonglong)DAT_8335645c & 1;
      if ((DAT_8335645c & 1) == 0) {
        DAT_8335645c = DAT_8335645c | 1;
        DAT_83356458 = 0xffffffff;
        uVar12 = 0xffffffffffffffff;
      }
      puVar10 = (uint *)func_0x82b9cb50(local_120,piVar5,&local_170,&local_18c,0,uVar12);
      iVar6 = *(int *)(piVar5[0x1bb9] + 0x298);
      iVar7 = (int)local_18c / 10 + ((int)local_18c >> 0x1f);
      iVar8 = iVar6 / 10 + (iVar6 >> 0x1f);
      iVar6 = func_0x82cf9c50(*(undefined4 *)(DAT_83574a08 + 0x2a4),&local_180,
                              ((iVar6 + ((iVar8 - (iVar8 >> 0x1f)) * 5 & 0x7fffffffU) * -2 & 0xf) <<
                               4 | iVar6 / 10 & 0xfU) << 0x18 |
                              *(uint *)(piVar5[0x1bb9] + 0x294) & 0xffffff,
                              (((int)local_18c + ((iVar7 - (iVar7 >> 0x1f)) * 5 & 0x7fffffffU) * -2
                               & 0xf) << 4 | (int)local_18c / 10 & 0xfU) << 0x18 |
                              *puVar10 & 0xffffff);
      if (iVar6 != 0) {
        if (dVar16 <= (double)local_180) {
          local_154 = local_180;
          local_148 = 0;
        }
        if (-1 < iStack_17c) {
          local_150 = iStack_17c;
          local_14c = 0;
        }
      }
    }
    FUN_82efcac0(piVar5 + 0x1595,&local_170,0x50);
    piVar5[0x15aa] = local_184;
    if (local_188 == -1) {
      piVar5[0x15ab] = 0;
    }
    else {
      piVar5[0x15ac] = local_188;
      piVar5[0x15ab] = 1;
    }
  }
  else {
LAB_82c9e9d0:
    piVar5[0x1596] = 0;
    piVar5[0x1598] = -1;
  }
  if (*(int *)(piVar5[0x1bb9] + 0x88) != 0) {
    iVar6 = piVar5[0x1b18];
    if (iVar6 != -1) {
      if ((iVar6 < 0) || (9 < iVar6)) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
      }
      *(undefined4 *)(*(int *)(iVar6 + 0x6ee4) + 0x88) = 1;
    }
  }
  if (*(int *)(piVar5[0x1bb9] + 0x334) == 3) {
    uVar3 = func_0x82b9c7e8(piVar5,piVar5[0x1bb9] + 0x330);
    func_0x82b97330(piVar5,uVar3);
  }
  else {
    uVar3 = func_0x82b994e8();
    func_0x82b99578(piVar5,uVar3);
  }
  iVar6 = func_0x82b6dfa8();
  if (((iVar6 == 0) || (piVar5[0xf9c] != 0)) ||
     ((*(float *)(piVar5[0x1c8a] + 0x14) <= (float)piVar5[0xf73] + 30.0 &&
      ((float)piVar5[0xf9e] <= 10.0)))) {
    piVar5[0xfa2] = 0;
  }
  else {
    piVar5[0xfa2] = 1;
  }
  if (piVar5[0x1b0e] == 0) {
    if ((double)(float)piVar5[0x1b21] <= dVar16) {
      piVar5[0x1b23] = piVar5[0x199];
    }
    else {
      dVar15 = -(double)(float)((double)DAT_833c80f0 * (double)DAT_8333a044 -
                               (double)(float)piVar5[0x1b21]);
      piVar5[0x1b21] = (int)(float)dVar15;
      if (dVar15 < dVar16) {
        piVar5[0x1b21] = (int)(float)dVar16;
      }
    }
    if (((float)piVar5[0x1b22] < 32767.0) &&
       (fVar2 = DAT_833c80f0 * DAT_8333a044 + (float)piVar5[0x1b22], piVar5[0x1b22] = (int)fVar2,
       32767.0 < fVar2)) {
      piVar5[0x1b22] = 0x46fffe00;
    }
  }
  else {
    piVar5[0x1b22] = (int)(float)dVar16;
  }
  func_0x82c99970(piVar5[0x1c8a]);
  func_0x82d67408(piVar5);
  piVar5[0xf58] = (int)(float)dVar16;
  piVar5[0xf5c] = 0;
  piVar5[0xf59] = (int)(float)dVar16;
  piVar5[0xf5a] = (int)(float)dVar16;
  piVar5[0x1b2c] = (int)(float)dVar16;
  piVar5[0x1b2d] = (int)(float)dVar16;
  piVar5[0x1b2e] = (int)(float)dVar16;
  if ((piVar5[0xc61] != 0) && (piVar5[0xc62] == 0)) {
    piVar5[0xfd5] = (int)(float)dVar16;
    piVar5[0xfd6] = (int)(float)dVar16;
  }
  if ((dVar16 < (double)(float)piVar5[0xfd5]) &&
     (dVar15 = -(double)(float)((double)DAT_833c80f0 * (double)DAT_8333a044 -
                               (double)(float)piVar5[0xfd5]), piVar5[0xfd5] = (int)(float)dVar15,
     dVar15 < dVar16)) {
    piVar5[0xfd5] = (int)(float)dVar16;
  }
  if ((dVar16 < (double)(float)piVar5[0xfd6]) &&
     (dVar15 = -(double)(float)((double)DAT_833c80f0 * (double)DAT_8333a044 -
                               (double)(float)piVar5[0xfd6]), piVar5[0xfd6] = (int)(float)dVar15,
     dVar15 < dVar16)) {
    piVar5[0xfd6] = (int)(float)dVar16;
  }
  func_0x82d76870((double)(DAT_833c80f0 * DAT_8333a044),piVar5);
  if (piVar5[0x1bcd] != 0) {
    func_0x82e72698();
  }
  iVar7 = func_0x82b5fe78(piVar5);
  iVar6 = DAT_8344ac48;
  if ((iVar7 != 0) && (*(int *)(DAT_83574a08 + 0x3a74) == 0)) {
    if (DAT_8344ac48 != 0) {
      local_180 = DAT_8333b2fc;
      iStack_17c = DAT_8333b300;
      func_0x82b411b0(DAT_8344ac48,&local_180,piVar5);
      local_120[0] = (longlong)(int)*(float *)(DAT_83574a08 + 0x3dd8);
      func_0x82b3f290(iVar6,(int)*(float *)(DAT_83574a08 + 0x3dd8));
      func_0x82b3f2c0(iVar6,piVar5[0x199]);
    }
    lVar4 = func_0x82b33760();
    func_0x82cce190(lVar4 + 0x80,0x16,1);
    *(undefined4 *)(DAT_83574a08 + 0x3a74) = 1;
  }
  if (dVar16 < (double)(float)piVar5[0xee2]) {
    pfVar13 = &local_18c;
    dVar15 = -(double)(float)((double)DAT_833c80f0 * (double)DAT_8333a044 -
                             (double)(float)piVar5[0xee2]);
    local_190 = (float)dVar15;
    local_18c = (float)dVar16;
    if (dVar16 <= dVar15) {
      pfVar13 = &local_190;
    }
    piVar5[0xee2] = (int)*pfVar13;
  }
  iVar6 = func_0x82b3fa48(piVar5[0x199]);
  if (iVar6 != 0) {
    func_0x82b3ff78(DAT_8344ac48,2,piVar5);
  }
  return;
}

