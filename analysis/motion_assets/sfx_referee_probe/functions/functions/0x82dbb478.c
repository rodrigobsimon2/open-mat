// rea decompile_all
// name: FUN_82dbb478
// address: 0x82dbb478
// body: available
// range: 0x82dbb478-0x82dbbb4f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82dbb478(void)

{
  float fVar1;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined8 uVar2;
  int iVar6;
  int iVar7;
  char cVar8;
  float *pfVar9;
  float *pfVar10;
  double dVar11;
  double dVar12;
  undefined1 auStack_290 [32];
  undefined4 local_270;
  undefined4 local_26c;
  int local_268;
  undefined4 local_264;
  float local_260;
  undefined4 local_25c;
  undefined4 local_258;
  float local_254;
  undefined4 local_250;
  undefined4 local_24c;
  undefined4 local_248;
  undefined4 local_244;
  undefined4 local_240;
  undefined4 local_23c;
  undefined4 local_238;
  undefined4 local_234;
  undefined4 local_230;
  undefined4 local_22c;
  undefined4 local_228;
  undefined4 local_224;
  longlong local_220 [2];
  undefined1 auStack_210 [8];
  int local_208;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 local_1b0;
  undefined8 local_1a8;
  undefined8 local_1a0;
  undefined8 local_198;
  undefined1 auStack_190 [32];
  undefined1 auStack_170 [80];
  undefined4 local_120;
  float local_11c;
  undefined4 local_114;
  float local_110;
  undefined4 local_10c;
  undefined1 auStack_100 [8];
  int local_f8;
  undefined1 auStack_b0 [176];
  
  piVar3 = (int *)FUN_82efc8f8();
  iVar4 = (**(code **)(*piVar3 + 0xfc))();
  if (iVar4 == 0) {
    return;
  }
  iVar5 = func_0x82db0998(piVar3,piVar3[1]);
  iVar4 = piVar3[1];
  if (iVar5 == 0) {
    func_0x82baa568(iVar4,8,0);
    func_0x82baa568(piVar3[1],0,0);
    return;
  }
  uVar2 = func_0x82dbb110();
  iVar5 = *(int *)(iVar4 + 0x3c10);
  iVar6 = func_0x82db8ec8(piVar3[1]);
  if (iVar6 == 0) {
    iVar6 = func_0x82db1518(piVar3[1]);
    iVar7 = 0;
    if (iVar6 != 0) goto LAB_82dbb530;
  }
  else {
LAB_82dbb530:
    iVar7 = 1;
  }
  *(int *)(iVar4 + 0x3c10) = iVar7;
  iVar6 = (int)uVar2;
  dVar12 = 0.0;
  if (*(int *)(iVar4 + 0x3c14) == iVar6) {
LAB_82dbb56c:
    *(int *)(iVar4 + 0x3c14) = iVar6;
    dVar11 = (double)func_0x82db1490(uVar2);
    *(float *)(iVar4 + 0x3c18) = (float)dVar11;
  }
  else {
    if (iVar6 != 0) {
      if (((iVar6 != 1) || (iVar7 != 0)) || (iVar5 == 0)) goto LAB_82dbb604;
      goto LAB_82dbb56c;
    }
    if ((iVar7 == 1) || (iVar5 = func_0x82db1518(piVar3[1]), iVar5 != 0)) goto LAB_82dbb56c;
LAB_82dbb604:
    pfVar10 = (float *)(iVar4 + 0x3c18);
    if ((double)*(float *)(iVar4 + 0x3c18) <= dVar12) goto LAB_82dbb56c;
    local_220[0] = CONCAT44((float)dVar12,local_220[0]._4_4_);
    dVar11 = -(double)(float)((double)DAT_833c80f0 * (double)DAT_8333a044 -
                             (double)*(float *)(iVar4 + 0x3c18));
    *pfVar10 = (float)dVar11;
    pfVar9 = (float *)local_220;
    if (dVar12 <= dVar11) {
      pfVar9 = pfVar10;
    }
    *pfVar10 = *pfVar9;
  }
  local_260 = (float)dVar12;
  local_254 = (float)dVar12;
  local_270 = 0xffffffff;
  local_268 = 0;
  local_26c = 2;
  local_264 = 0xffffffff;
  local_25c = 0;
  local_258 = 0;
  local_250 = 8;
  local_24c = 1;
  local_248 = 0;
  local_244 = 0xffffffff;
  local_240 = 0;
  local_23c = 0;
  local_238 = 0;
  local_234 = 0xffffffff;
  local_230 = 0xffffffff;
  local_22c = 0xffffffff;
  local_228 = 0;
  local_224 = 0;
  if (*(int *)(iVar4 + 0x3c0c) == 0) {
    *(int *)(iVar4 + 0x3c0c) = 1;
  }
  else {
    if (*(int *)(iVar4 + 0x3c1c) != 0) {
      FUN_82efcac0(&local_270,iVar4 + 0x3c20,0x50);
      iVar5 = *(int *)(iVar4 + 0x3c28);
      iVar6 = iVar5 / 10 + (iVar5 >> 0x1f);
      iVar6 = iVar5 + (iVar6 - (iVar6 >> 0x1f)) * -10;
      if ((iVar6 != 3) && (iVar6 != 4)) {
        local_268 = (iVar5 / 10) * 10 + *(int *)(iVar4 + 0x3c14);
      }
      goto LAB_82dbba3c;
    }
    iVar5 = func_0x82b9a478(piVar3[1],0);
    if (iVar5 == 0) {
      uVar2 = func_0x82b98d40(piVar3[1],8);
      FUN_82efcac0(&local_270,uVar2,0x50);
      iVar5 = func_0x822c1278(piVar3[1],&local_270);
      if ((iVar5 != 0) && (*(short *)(iVar5 + 10) == 600)) {
        local_268 = (local_268 / 10) * 10 + *(int *)(iVar4 + 0x3c14);
      }
      iVar5 = func_0x82db4388(piVar3[1],0,1);
      if (iVar5 != 0) {
        iVar5 = piVar3[1];
        iVar6 = (**(code **)(*piVar3 + 0x110))(piVar3);
        if (iVar6 == 0) {
          iVar6 = func_0x82edbf90(DAT_83576fd0,0x3b2);
          local_220[0] = (longlong)iVar6;
          fVar1 = *(float *)(iVar5 + 0x3c84) + 1.0;
          *(float *)(iVar5 + 0x3c84) = fVar1;
          if ((float)local_220[0] <= fVar1) {
            *(float *)(iVar5 + 0x3c84) = (float)dVar12;
            iVar5 = func_0x82b9ed88(piVar3[1],10,1,1);
            if (iVar5 == 0) {
              iVar5 = piVar3[1];
              FUN_82efcac0(auStack_b0,(ulonglong)*(uint *)(iVar5 + 0x6f0c) + 0x330,0x50);
              iVar5 = func_0x82ba1240(iVar5,auStack_b0,4);
              if (iVar5 == 0) {
                func_0x82b7fe00(&local_1c0,&local_270,0xffffffffffffffff);
              }
              else {
                FUN_82efcac0(&local_270,auStack_b0,0x50);
                local_268 = 4;
              }
            }
          }
        }
        else {
          *(float *)(iVar5 + 0x3c84) = (float)dVar12;
        }
      }
    }
    else {
      iVar6 = func_0x82ec55c0(piVar3);
      iVar5 = piVar3[1];
      iVar7 = func_0x82b9ed88(iVar6,8,0,1);
      if (((iVar7 != 0) && (iVar7 = func_0x82b8f880(iVar6,8), iVar7 != 0)) &&
         ((*(short *)(iVar7 + 10) == 0x25b || (*(short *)(iVar7 + 10) == 600)))) {
        FUN_82efcac0(auStack_210,(ulonglong)*(uint *)(iVar6 + 0x6f0c) + 0x330,0x50);
        iVar7 = func_0x82b9d0a8(iVar6,auStack_210,0,0);
        if ((iVar7 == 0) ||
           ((iVar7 = local_208 / 10 + (local_208 >> 0x1f),
            iVar7 = local_208 + (iVar7 - (iVar7 >> 0x1f)) * -10, iVar7 != 3 && (iVar7 != 4)))) {
          local_208 = (local_208 / 10) * 10 + *(int *)(iVar4 + 0x3c14);
          iVar7 = func_0x82b9d0a8(iVar6,auStack_210,0,0);
          if (iVar7 != 0) goto LAB_82dbb810;
          if (local_208 / 10 != 0) {
            local_208 = *(int *)(iVar4 + 0x3c14);
            iVar6 = func_0x82b9d0a8(iVar6,auStack_210,0,0);
            if (iVar6 != 0) goto LAB_82dbb810;
          }
        }
        else {
LAB_82dbb810:
          FUN_82efcac0(&local_270,auStack_210,0x50);
        }
        cVar8 = func_0x82b6f5d8(&local_270);
        if (cVar8 != '\0') {
          FUN_82efcac0(auStack_100,(ulonglong)*(uint *)(iVar5 + 0x6f0c) + 0x330,0x50);
          local_f8 = (local_f8 / 10) * 10 + *(int *)(iVar4 + 0x3c14);
          iVar6 = func_0x82ba1240(iVar5,auStack_100);
          if ((iVar6 != 0) && (iVar5 = func_0x82b9d0a8(iVar5,auStack_100,0,0), iVar5 != 0)) {
            FUN_82efcac0(&local_270,auStack_100,0x50);
          }
        }
      }
    }
    cVar8 = func_0x82b6f5d8(&local_270);
    if (cVar8 == '\0') goto LAB_82dbba3c;
  }
  FUN_82efcac0(&local_270,(ulonglong)(uint)piVar3[1] + 0x6130,0x50);
  local_268 = *(int *)(iVar4 + 0x3c14);
LAB_82dbba3c:
  cVar8 = func_0x82904660(&local_270);
  if (((cVar8 != '\0') && (iVar4 = func_0x82b9f008(piVar3[1],8,&local_270,1,0), iVar4 == 0)) &&
     (iVar4 = func_0x82ba1240(piVar3[1],&local_270,local_268), iVar4 != 0)) {
    iVar4 = piVar3[1];
    FUN_82efcac0(&local_1c0,&local_270,0x50);
    uVar2 = func_0x82ec55c0(piVar3);
    FUN_82efcac0(auStack_290,auStack_190,0x20);
    dVar11 = (double)func_0x82db4260(iVar4,uVar2,local_1c0,local_1b8,local_1b0,local_1a8,local_1a0,
                                     local_198);
    if (dVar12 < dVar11) {
      local_254 = (float)dVar11;
      local_248 = 6;
    }
    func_0x82db47d8(auStack_170);
    local_120 = 8;
    FUN_82efcac0(auStack_170,&local_270,0x50);
    local_11c = (float)dVar11;
    dVar12 = (double)func_0x82b98d58(piVar3[1],8);
    local_110 = (float)dVar12;
    local_114 = 0;
    local_10c = 0;
    func_0x82db3680(&local_1c0,piVar3,auStack_170,0);
  }
  return;
}

