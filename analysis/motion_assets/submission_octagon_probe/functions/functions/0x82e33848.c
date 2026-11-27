// rea decompile_all
// name: FUN_82e33848
// address: 0x82e33848
// body: available
// range: 0x82e33848-0x82e341e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa8a32a9fc50091bd66ac2f4487f92f104820d3b5b1fd9ed4aba0f3b1f18e3b0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e341e4 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_octagon_probe/seeds.tsv (sha256 6de7f5b0ea2f9c11c5e4042694f7949d48f2e92d561597adb0313b3501aec78e: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e33848(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  uint uVar1;
  int *piVar2;
  undefined4 *puVar6;
  char cVar13;
  int iVar7;
  int iVar8;
  undefined8 uVar3;
  undefined8 uVar4;
  int iVar9;
  undefined4 uVar10;
  int iVar11;
  ulonglong uVar5;
  undefined2 uVar12;
  undefined4 *puVar14;
  float *pfVar15;
  longlong lVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  undefined8 in_stack_00000020;
  undefined8 in_stack_00000028;
  undefined8 in_stack_00000030;
  undefined8 in_stack_00000038;
  undefined8 in_stack_00000040;
  undefined8 in_stack_00000048;
  undefined8 in_stack_00000050;
  undefined4 in_stack_0000006c;
  undefined1 auStack_228 [28];
  undefined4 local_20c;
  ulonglong local_1f0;
  float local_1e8 [2];
  undefined4 local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined2 local_1d4;
  ushort uStack_1d2;
  uint local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined8 local_160;
  undefined4 local_158;
  undefined4 uStack_154;
  undefined8 local_150;
  undefined8 local_148;
  undefined8 local_140;
  undefined8 local_138;
  undefined8 local_130;
  undefined1 auStack_128 [24];
  undefined1 auStack_110 [80];
  undefined1 auStack_c0 [192];
  
  puVar6 = (undefined4 *)FUN_82efc8f0();
  in_stack_00000020 = param_3;
  in_stack_00000028 = param_4;
  in_stack_00000030 = param_5;
  in_stack_00000038 = param_6;
  in_stack_00000040 = param_7;
  in_stack_00000048 = param_8;
  cVar13 = func_0x82b6f5d8(&stack0x00000020);
  if (cVar13 != '\0') {
    puVar6[4] = 0;
    puVar6[7] = 0;
    puVar6[2] = 0;
    *puVar6 = 0xffffffff;
    puVar6[1] = 2;
    puVar6[3] = 0xffffffff;
    puVar6[5] = 0;
    puVar6[6] = 0;
    puVar6[8] = 8;
    puVar6[9] = 1;
    puVar6[10] = 0;
    puVar6[0xb] = 0xffffffff;
    puVar6[0xc] = 0;
    puVar6[0xd] = 0;
    puVar6[0xe] = 0;
    puVar6[0xf] = 0xffffffff;
    puVar6[0x10] = 0xffffffff;
    puVar6[0x11] = 0xffffffff;
    puVar6[0x12] = 0;
    puVar6[0x13] = 0;
    goto LAB_82e341d0;
  }
  dVar19 = 0.0;
  piVar2 = (int *)param_2;
  local_1a0 = 0;
  local_194 = 0;
  local_1a8 = 0;
  local_1b0 = 0xffffffff;
  local_1ac = 2;
  local_1a4 = 0xffffffff;
  local_19c = 0;
  local_198 = 0;
  local_190 = 8;
  local_18c = 1;
  local_188 = 0;
  local_184 = 0xffffffff;
  local_180 = 0;
  local_17c = 0;
  local_178 = 0;
  local_174 = 0xffffffff;
  local_170 = 0xffffffff;
  local_16c = 0xffffffff;
  local_168 = 0;
  local_164 = 0;
  iVar7 = func_0x82ea1808(piVar2[1]);
  FUN_82efcac0(&local_160,&stack0x00000020,0x50);
  iVar8 = func_0x82b9d0a8(piVar2[1],&local_160,0,0);
  if (iVar8 == 0) {
    iVar8 = func_0x822c1278(piVar2[1],&stack0x00000020);
    if ((iVar8 != 0) && (*(short *)(iVar8 + 6) == 0x44d)) {
      dVar17 = (double)*(float *)(iVar7 + 0x210);
      iVar9 = *(int *)(piVar2[1] + 0x3040);
      FUN_82efcac0(&local_160,&stack0x00000020,0x50);
      local_158 = 1;
      if (dVar17 < dVar19) {
        local_158 = 2;
      }
      local_1f0 = CONCAT44((float)ABS(dVar17),local_1f0._4_4_);
      pfVar15 = local_1e8;
      local_1e8[0] = 1.0;
      if (ABS(dVar17) <= 1.0) {
        pfVar15 = (float *)&local_1f0;
      }
      dVar17 = (double)*pfVar15;
      func_0x82e30d10(param_2,&stack0x00000020);
      if (iVar9 != 0) {
        func_0x82c06cc0(dVar17,*(undefined4 *)(piVar2[1] + 0x6ecc),&stack0x00000020,2,iVar9,10,0xc);
        in_stack_0000006c = 1;
      }
      iVar11 = piVar2[1];
      *(undefined4 *)(iVar11 + 0x5160) = *(undefined4 *)(iVar11 + 0x5158);
      FUN_82efcac0(iVar11 + 0x5164,&stack0x00000020,0x50);
      iVar11 = func_0x82ba53c0(piVar2[1]);
      if ((iVar11 != 0) && ((*(int *)(iVar11 + 0x580) != 0 || (*(int *)(iVar11 + 0x57c) != 0)))) {
        dVar19 = (double)func_0x82b98d58(piVar2[1],10);
      }
      if (iVar9 != 0) {
        lVar16 = func_0x82efa230(iVar9);
        iVar9 = (uint)(lVar16 != 0) * 0x10 + *(int *)(piVar2[1] + 0x6f14);
        *(undefined4 *)(iVar9 + 0x10a8) = 0;
        *(undefined4 *)(iVar9 + 0x10ac) = 0;
      }
      iVar9 = *piVar2;
      FUN_82efcac0(auStack_228,&stack0x00000058,0x18);
      uVar3 = 0x4020000000000000;
      (**(code **)(iVar9 + 0xf8))
                (dVar19,0x4020000000000000,param_2,in_stack_00000020,in_stack_00000028,
                 in_stack_00000030,in_stack_00000038,in_stack_00000040,in_stack_00000048,
                 in_stack_00000050);
      local_20c = 0xc;
      *(undefined4 *)(piVar2[1] + 0x5d5c) = 0;
      iVar9 = *piVar2;
      FUN_82efcac0(auStack_228,auStack_128,0x18);
      (**(code **)(iVar9 + 0xfc))
                (dVar19,uVar3,param_2,local_160,CONCAT44(local_158,uStack_154),local_150,local_148,
                 local_140,local_138,local_130);
      *(float *)(piVar2[1] + 0x3cb8) = (float)dVar17;
      uVar5 = func_0x82b9c870(piVar2[1],&stack0x00000020);
      uVar10 = DAT_83576fd8;
      if ((uVar5 & 0xffffffff) != 0) {
        uVar12 = func_0x82c5d490(piVar2[1]);
        iVar9 = piVar2[1];
        uVar3 = func_0x82b9a478(iVar9,0);
        dVar19 = (double)func_0x82eddc80(uVar10,4,0x1e,uVar12,uVar3,iVar9,0);
        iVar9 = piVar2[1];
        lVar16 = func_0x82b9a478(iVar9,0);
        dVar17 = (double)func_0x82eddc80(uVar10,4,0x1e,uVar12,lVar16 + 2,iVar9,0);
        iVar9 = func_0x82c8be68(piVar2[1]);
        if (*(int *)(iVar9 + 0x130) == 0) {
          *(undefined4 *)(iVar7 + 0x138) = 1;
          iVar9 = (**(code **)(*(int *)piVar2[1] + 0xbc))();
          if ((iVar9 < 0) || (9 < iVar9)) {
            uVar10 = 0;
          }
          else {
            uVar10 = *(undefined4 *)((iVar9 + 0x5f) * 4 + DAT_83574a08);
          }
          iVar9 = func_0x82c8be68(uVar10);
          *(undefined4 *)(iVar9 + 0x138) = 1;
          if (*(short *)(iVar8 + 8) != 0x44c) {
            uVar3 = 0x290;
            goto LAB_82e34168;
          }
          dVar17 = (double)func_0x82edbfd8(DAT_83576fd0,0x28e);
          dVar18 = (double)func_0x82ef22f8(uVar5);
          *(float *)(iVar7 + 0x4c) =
               (float)(dVar18 * (double)(float)(dVar17 + dVar19)) + *(float *)(iVar7 + 0x4c);
        }
        else {
          *(undefined4 *)(iVar7 + 0x134) = 1;
          if (*(short *)(iVar8 + 8) == 0x44c) {
            dVar17 = (double)func_0x82edbfd8(DAT_83576fd0,0x28d);
            dVar18 = (double)func_0x82ef22f8(uVar5);
            *(float *)(iVar7 + 0x30) =
                 *(float *)(iVar7 + 0x30) + (float)(dVar18 * (double)(float)(dVar17 + dVar19));
          }
          else {
            uVar3 = 0x28f;
LAB_82e34168:
            dVar19 = (double)func_0x82edbfd8(DAT_83576fd0,uVar3);
            dVar18 = (double)func_0x82ef22f8(uVar5);
            *(float *)(iVar7 + 0x48) =
                 *(float *)(iVar7 + 0x48) + (float)(dVar18 * (double)(float)(dVar19 + dVar17));
          }
        }
      }
      FUN_82efcac0(auStack_228,&stack0x00000058,0x18);
      func_0x82cf3058(piVar2[1],in_stack_00000020,in_stack_00000028,in_stack_00000030,
                      in_stack_00000038,in_stack_00000040,in_stack_00000048,in_stack_00000050);
    }
  }
  else {
    iVar8 = func_0x822c1278(piVar2[1],&stack0x00000020);
    if ((iVar8 == 0) || (*(short *)(iVar8 + 6) != 0x451)) {
      local_1ac = 0;
      local_1a4 = 0xffffffff;
      iVar9 = func_0x82e335a0(param_2,piVar2[1]);
      if (iVar9 != 0) {
        uVar3 = func_0x82d86578(&local_160,*(undefined4 *)(piVar2[1] + 0x552c),piVar2[1],
                                0xffffffff82157880);
        FUN_82efcac0(&local_1b0,uVar3,0x50);
        func_0x82cf88c8(iVar7,6,0);
      }
      cVar13 = func_0x82b6f5d8(&local_1b0);
      if (cVar13 != '\0') {
        FUN_82efcac0(&local_1b0,&stack0x00000020,0x50);
        func_0x82cf88c8(iVar7,5,0);
      }
      func_0x82e31050(piVar2[1]);
      iVar9 = (**(code **)(*(int *)piVar2[1] + 0xbc))();
      if ((iVar9 < 0) || (9 < iVar9)) {
        uVar10 = 0;
      }
      else {
        uVar10 = *(undefined4 *)((iVar9 + 0x5f) * 4 + DAT_83574a08);
      }
      func_0x82e31050(uVar10);
      FUN_82efcac0(auStack_228,&stack0x00000058,0x18);
      func_0x82cf31c0(piVar2[1],in_stack_00000020,in_stack_00000028,in_stack_00000030,
                      in_stack_00000038,in_stack_00000040,in_stack_00000048,in_stack_00000050);
      uVar10 = func_0x82edbf90(DAT_83576fd0,0x2b1);
      *(undefined4 *)(iVar7 + 0x20c) = uVar10;
      if ((iVar8 != 0) && (*(short *)(iVar8 + 6) == 0x44e)) {
        iVar8 = (**(code **)(*(int *)piVar2[1] + 0xbc))();
        if ((iVar8 < 0) || (9 < iVar8)) {
          uVar10 = 0;
        }
        else {
          uVar10 = *(undefined4 *)((iVar8 + 0x5f) * 4 + DAT_83574a08);
        }
        func_0x82cf3330(piVar2[1],uVar10);
        if (DAT_8344ac98 != 0) {
          func_0x82e30f08(DAT_8344ac98,*(undefined4 *)(piVar2[1] + 0x664));
        }
        iVar8 = DAT_835329a0;
        if (DAT_835329a0 != 0) {
          puVar14 = &local_1d8;
          local_1d8 = 0;
          lVar16 = 8;
          do {
            puVar14 = puVar14 + 1;
            *puVar14 = 0;
            lVar16 = lVar16 + -1;
          } while (lVar16 != 0);
          iVar9 = piVar2[1];
          local_1e0 = 0x15;
          local_1dc = *(undefined4 *)(iVar9 + 0x664);
          FUN_82efcac0(auStack_110,iVar7 + 0x158,0x50);
          iVar9 = func_0x82b994e8(iVar9,auStack_110);
          if ((iVar9 != 0) && (*(undefined4 **)(iVar9 + 0x14) != (undefined4 *)0x0)) {
            local_1d8 = **(undefined4 **)(iVar9 + 0x14);
          }
          local_1d4 = 0;
          uStack_1d2 = 0;
          local_1d0 = 0;
          local_1cc = 0;
          local_1c4 = 0;
          local_1c0 = 0;
          local_1bc = 0;
          local_1b8 = 0;
          FUN_82efcac0(auStack_c0,iVar7 + 0x158,0x50);
          iVar7 = func_0x82b994e8(piVar2[1],auStack_c0);
          if ((iVar7 != 0) && (*(int *)(iVar7 + 0x14) != 0)) {
            uVar1 = *(uint *)(*(int *)(iVar7 + 0x14) + 0x3c);
            if ((uVar1 & 0xfc000000) == 0x10000000) {
              uStack_1d2 = (ushort)(uVar1 >> 0x14) & 0x3f;
            }
            local_1d0 = (*(uint *)(*(int *)(iVar7 + 0x14) + 0x1c) & 0x100) << 0x17 |
                        local_1d0 & 0x7fffffff;
          }
          func_0x82d53c70(iVar8,&local_1e0);
        }
      }
    }
    else {
      iVar8 = func_0x82cf3c08(iVar7,piVar2[1]);
      if (iVar8 != 0) {
        FUN_82efcac0(&local_160,&stack0x00000020,0x50);
        FUN_82efcac0(iVar7 + 0x1a8,&local_160,0x50);
        func_0x82cf88c8(iVar7,7,0);
        local_1f0 = (ulonglong)*(int *)(iVar7 + 0x94);
        piVar2[0x35] = (int)(float)(longlong)local_1f0;
        iVar8 = func_0x82edbf90(DAT_83576fd0,0x29f);
        local_1f0 = (ulonglong)iVar8;
        piVar2[0x36] = (int)(float)(longlong)local_1f0;
        FUN_82efcac0(auStack_228,&stack0x00000058,0x18);
        func_0x82cf31c0(piVar2[1],in_stack_00000020,in_stack_00000028,in_stack_00000030,
                        in_stack_00000038,in_stack_00000040,in_stack_00000048,in_stack_00000050);
        *(int *)(iVar7 + 0x154) = *(int *)(iVar7 + 0x154) + 1;
        iVar8 = func_0x82b9c8a8(piVar2[1],&stack0x00000020);
        if (iVar8 != 0) {
          dVar19 = (double)func_0x82ef2470();
          dVar17 = (double)func_0x82edbfd8(DAT_83576fd0,0x2a2);
          local_1f0 = (ulonglong)*(ushort *)(iVar8 + 0x28) & 0x7f;
          func_0x82c79db8((double)(-(float)(dVar17 * dVar19) *
                                  (float)(longlong)*(int *)(iVar7 + 0x154)),
                          (double)((float)local_1f0 * 0.01),piVar2[1]);
        }
        if (*(int *)(piVar2[1] + 0x39f4) != 0) {
          func_0x82df8598(*(int *)(piVar2[1] + 0x39f4),0,0,0x14,0);
        }
        uVar3 = func_0x82b9c8a8(piVar2[1],&stack0x00000020);
        uVar3 = func_0x82ccf5d8(uVar3,*(undefined4 *)(piVar2[1] + 0x664));
        uVar4 = func_0x82b33760();
        func_0x82c3d910(uVar4,uVar3);
      }
    }
  }
  FUN_82efcac0(puVar6,&local_1b0,0x50);
LAB_82e341d0:
  FUN_82efc940(puVar6);
  return;
}

