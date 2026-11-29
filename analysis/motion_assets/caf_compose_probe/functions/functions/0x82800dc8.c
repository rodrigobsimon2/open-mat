// rea decompile_all
// name: FUN_82800dc8
// address: 0x82800dc8
// body: available
// range: 0x82800dc8-0x82801beb inclusive
// range: 0x82801c1c-0x82801e43 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4bc9be980707dbf9bb6e596ba9f06803705a1bfaa22e34cd07294929d6c76a92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82801e40 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_compose_probe/seeds.tsv (sha256 f1ef0f699bb8e740dc7306f490589f81a5bb0110cdb2966e174258f0778e86fd: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82800dc8(undefined8 param_1,ulonglong param_2,int param_3)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  float fVar8;
  int iVar9;
  int iVar10;
  longlong lVar11;
  int *piVar13;
  int iVar14;
  undefined8 uVar12;
  undefined2 uVar15;
  ushort uVar16;
  int iVar19;
  longlong lVar17;
  longlong lVar18;
  uint uVar20;
  ushort uVar21;
  bool bVar22;
  ulonglong uVar23;
  int iVar25;
  undefined4 *puVar26;
  ulonglong uVar24;
  uint uVar27;
  int iVar28;
  bool bVar29;
  int iVar30;
  ushort uVar33;
  longlong lVar31;
  int *piVar32;
  int *piVar34;
  double dVar35;
  double dVar36;
  double dVar37;
  double dVar38;
  double dVar39;
  double dVar40;
  double dVar41;
  double dVar42;
  double dVar43;
  double dVar44;
  double dVar45;
  double dVar46;
  double dVar47;
  double dVar48;
  double dVar49;
  double dVar50;
  double dVar51;
  double dVar52;
  double dVar53;
  double dVar54;
  uint local_35c;
  undefined4 local_340;
  float local_33c;
  float local_338;
  undefined4 local_320;
  float local_31c;
  float local_318;
  undefined2 local_310;
  undefined2 local_30e;
  undefined2 local_30c;
  undefined2 local_30a;
  float local_308;
  undefined4 local_300;
  float local_2fc;
  undefined4 local_2f8;
  undefined4 local_2f4;
  int local_2f0;
  int local_2ec;
  int local_2e8;
  int local_2e4;
  float local_2e0;
  float local_2dc;
  float local_2d8;
  float local_2d4;
  float local_2d0;
  float local_2cc;
  float local_2c8;
  float local_2c4;
  float local_2c0;
  float local_2bc;
  float local_2b8;
  float local_2b4;
  float local_2b0;
  float local_2ac;
  float local_2a8;
  float local_2a4;
  float local_2a0;
  float local_29c;
  float local_298;
  float local_294;
  float local_290;
  float local_28c;
  float local_288;
  float local_284;
  longlong local_280;
  longlong local_278;
  ulonglong local_270;
  longlong local_268;
  longlong local_260;
  longlong local_258;
  longlong local_250;
  longlong local_248;
  longlong local_240;
  longlong local_238;
  longlong local_230;
  longlong local_228;
  longlong local_220;
  longlong local_218;
  longlong local_210;
  longlong local_208;
  longlong local_200;
  longlong local_1f8;
  longlong local_1f0;
  longlong local_1e8;
  longlong local_1e0;
  int local_1d0;
  int local_1cc;
  int local_1c8;
  int local_1c4;
  undefined1 auStack_1c0 [4];
  int *local_1bc;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined1 auStack_1a0 [4];
  int *local_19c;
  undefined1 auStack_170 [4];
  int *local_16c;
  
  FUN_82efc8d0();
  lVar11 = FUN_82efd180();
  iVar19 = (int)param_2;
  piVar13 = (int *)lVar11;
  if ((iVar19 == 0) && (DAT_833e0418 != 0)) {
    iVar4 = piVar13[1];
    if (iVar4 == 10) {
      if (*(ushort *)(*(int *)(*(int *)(*piVar13 + 4) + 0x38) + 0x44) < 20000) {
        func_0x827dd0f8(DAT_833e0418,2);
      }
      else {
        func_0x827deee8();
      }
    }
    else if (iVar4 == 0x12) {
      func_0x827dd0f8(DAT_833e0418,1);
    }
    else if (iVar4 == 0x14) {
      func_0x827dd0f8(DAT_833e0418,3);
    }
  }
  iVar4 = piVar13[0xc];
  dVar39 = (double)(float)((double)(longlong)param_3 / (double)(longlong)*(short *)(*piVar13 + 0x4c)
                          );
  if (*(uint *)(DAT_833c80b4 + 0x18) < 6) {
    piVar34 = (int *)0x0;
  }
  else {
    piVar34 = *(int **)(*(int *)(DAT_833c80b4 + 0x1c) + 0x14);
  }
  iVar5 = *(int *)(*piVar13 + 8);
  lVar17 = lVar11 + 0x80;
  if (iVar19 != 0) {
    lVar17 = lVar11 + 0x8c;
  }
  func_0x82352fa8(piVar34,lVar17,0);
  uVar23 = 0;
  local_35c = 0;
  if (0 < piVar13[0xb]) {
    dVar54 = 0.5;
    dVar47 = 0.0;
    dVar46 = 1.0;
    local_308 = 0.75;
    do {
      iVar14 = (int)uVar23 * 0x30;
      iVar10 = iVar14 + piVar13[0xc];
      uVar16 = *(ushort *)(iVar14 + piVar13[0xc]);
      if ((uVar16 & 0x40) != 0) {
        if (iVar19 == 0) {
          uVar21 = uVar16 & 0x400;
LAB_82800f90:
          if (uVar21 == 0) goto switchD_82801be8_caseD_2;
        }
        else if (iVar19 == 1) {
          uVar21 = uVar16 & 0x100;
          goto LAB_82800f90;
        }
        iVar14 = piVar13[0x15];
        lVar17 = (uVar23 & 0x3fffffff) * 4;
        iVar28 = 0;
        iVar30 = 0;
        uVar21 = 0;
        uVar33 = 0;
        iVar9 = (int)lVar17;
        iVar25 = *(int *)(*(int *)(iVar14 + 8) + iVar9);
        uVar7 = *(undefined4 *)((int)((param_2 & 0xffffffff) << 2) + iVar25);
        if (((iVar5 == 9) || (iVar5 == 0xb)) || (iVar5 == 0xc)) {
          uVar33 = uVar16 >> 5 & 1;
          iVar30 = *(int *)(*(int *)(iVar14 + 0x10) + iVar9);
        }
        else {
          if (iVar5 == 0) {
            uVar33 = uVar16 >> 5 & 1;
            iVar30 = *(int *)(*(int *)(iVar14 + 0x10) + iVar9);
            iVar28 = *(int *)(*(int *)(*(int *)(iVar14 + 8) + iVar9) + 8);
          }
          else {
            iVar28 = *(int *)(iVar25 + 8);
          }
          uVar21 = uVar16 >> 7 & 1;
        }
        if ((uVar21 == 0) || (iVar28 == 0)) {
LAB_82801058:
          bVar29 = false;
        }
        else {
          iVar14 = func_0x82801fa8(iVar28);
          bVar29 = true;
          if (iVar14 == 0) goto LAB_82801058;
        }
        uVar6 = *(undefined4 *)(*piVar13 + 8);
        func_0x827ff110(lVar11,piVar34,
                        (int)(*(uint *)(iVar10 + 4) << 0x11 | *(uint *)(iVar10 + 4) >> 0xf) >> 0x11,
                        uVar6,param_2,piVar13[1],local_35c,*(undefined4 *)(iVar10 + 0x14));
        if (bVar29) {
          uVar12 = func_0x828d5820(iVar28);
          func_0x82352fa8(piVar34,uVar12,2);
        }
        if ((uVar33 != 0) && (iVar30 != 0)) {
          uVar12 = func_0x828d5820(iVar30);
          func_0x82352fa8(piVar34,uVar12,3);
        }
        uVar12 = func_0x828d5820(uVar7);
        func_0x82352fa8(piVar34,uVar12,1);
        (**(code **)(*piVar34 + 0x88))(piVar34,1,2,1);
        (**(code **)(*piVar34 + 0x88))(piVar34,2,2,1);
        local_208 = (longlong)*(int *)(iVar4 + 0x20);
        local_230 = (longlong)*(int *)(iVar10 + 0x2c);
        local_220 = (longlong)*(int *)(iVar10 + 0x24);
        local_240 = (longlong)*(int *)(iVar10 + 0x28);
        local_210 = (longlong)*(int *)(iVar10 + 0x20);
        local_1f8 = (longlong)*(int *)(iVar4 + 0x28);
        local_218 = (longlong)*(int *)(iVar4 + 0x2c);
        local_268 = (longlong)*(int *)(iVar4 + 0x24);
        dVar44 = (double)(float)((double)local_230 * dVar39);
        dVar45 = (double)(float)((double)local_240 * dVar39);
        dVar52 = (double)(float)((double)local_210 * dVar39 -
                                (double)(float)((double)local_208 * dVar39));
        dVar53 = (double)(float)((double)local_220 * dVar39 -
                                (double)(float)((double)local_268 * dVar39));
        dVar51 = (double)(float)((double)local_1f8 * dVar39);
        dVar50 = (double)(float)((double)local_218 * dVar39);
        dVar48 = (double)(float)(dVar52 + dVar44);
        dVar49 = (double)(float)(dVar53 + dVar45);
        dVar41 = (double)(float)((double)(float)(dVar51 - dVar49) * (double)(float)(dVar46 / dVar45)
                                + dVar46);
        dVar40 = (double)(float)((double)(float)(dVar50 - dVar48) * (double)(float)(dVar46 / dVar44)
                                + dVar46);
        dVar43 = -(double)(float)(dVar53 * (double)(float)(dVar46 / dVar45));
        dVar42 = -(double)(float)(dVar52 * (double)(float)(dVar46 / dVar44));
        if (iVar19 == 0) {
          iVar14 = piVar13[0x19];
          iVar25 = piVar13[0x1a];
        }
        else {
          iVar14 = piVar13[0x1d];
          iVar25 = piVar13[0x1e];
        }
        local_200 = (longlong)iVar25;
        local_258 = (longlong)iVar14;
        iVar25 = (int)(*(uint *)(iVar10 + 4) << 0x11 | *(uint *)(iVar10 + 4) >> 0xf) >> 0x11;
        uVar23 = (longlong)iVar25 / 3 + ((longlong)iVar25 >> 0x3f);
        iVar14 = *(int *)(*(int *)(*(int *)(*piVar13 + 4) + 0x34) + 0xe8);
        uVar23 = (uVar23 & 0xffffffff) + ((uVar23 & 0xffffffff) >> 0x1f);
        uVar2 = iVar25 / 3;
        lVar18 = (longlong)iVar25 - (uVar23 + (uVar23 & 0x7fffffff) * 2);
        uVar16 = *(ushort *)
                  ((int)(((longlong)(int)uVar2 + ((ulonglong)uVar2 & 0x7fffffff) * 2 + lVar18 + 2 &
                         0xffffffff) << 2) + iVar14);
        dVar37 = (double)(float)(dVar50 / (double)local_200);
        dVar38 = (double)(float)(dVar51 / (double)local_258);
        if (iVar5 == 0xc) {
          uVar15 = func_0x827f2640((longlong)(int)uVar2,lVar18,uVar16);
          uVar16 = func_0x827f23a0(uVar16,uVar15);
        }
        bVar22 = false;
        iVar25 = (*(int *)(iVar10 + 4) << 0x11) >> 0x11;
        if (iVar25 < 0x25) {
          if (iVar25 != 0x24) {
            if ((iVar25 != 0xc) && (iVar25 != 0xf)) {
              bVar1 = iVar25 == 0x12;
              goto LAB_82801380;
            }
            goto LAB_82801384;
          }
          bVar1 = 1000 < uVar16;
LAB_8280138c:
          if (bVar1) {
            bVar22 = true;
          }
        }
        else {
          if (iVar25 == 0x34) {
LAB_82801384:
            bVar1 = 20000 < uVar16;
            goto LAB_8280138c;
          }
          bVar1 = iVar25 == 0x35;
LAB_82801380:
          if (bVar1) goto LAB_82801384;
        }
        if (*(char *)(iVar10 + 2) != -1) {
          if (bVar22) {
            local_33c = (float)dVar47;
            dVar35 = dVar54;
            dVar36 = dVar47;
          }
          else {
            local_280 = (longlong)(*(int *)((*(char *)(iVar10 + 2) + 0x60) * 4 + iVar14) >> 0x16);
            dVar36 = (double)((float)local_280 * 0.0027777778);
            uVar2 = *(uint *)((*(char *)(iVar10 + 2) + 0x60) * 4 + iVar14);
            local_248 = (longlong)((int)(uVar2 << 10 | uVar2 >> 0x16) >> 0x18);
            local_33c = (float)local_248 * 0.01;
            uVar2 = *(uint *)((*(char *)(iVar10 + 2) + 0x60) * 4 + iVar14);
            local_1f0 = (longlong)((int)(uVar2 << 0x12 | uVar2 >> 0xe) >> 0x18);
            dVar35 = (double)((float)local_1f0 * 0.01);
          }
          iVar25 = (int)(*(uint *)(iVar10 + 4) << 0x11 | *(uint *)(iVar10 + 4) >> 0xf) >> 0x11;
          if ((iVar25 == 0x35) || (iVar25 == 0x34)) {
            dVar35 = dVar35 * (double)local_308;
          }
          local_338 = (float)dVar35;
          iVar25 = piVar34[0x72];
          if (iVar25 == *(int *)(DAT_833b98b8 + 0x90)) {
            puVar26 = (undefined4 *)
                      (piVar34[*(int *)(DAT_833c80b4 + 0x28) + 0x7b] + piVar34[0x7a] * 0x10);
            puVar26[2] = 2;
            *puVar26 = 0x1f;
            puVar26[4] = 1;
            puVar26[5] = 1;
            puVar26[8] = local_340;
            puVar26[9] = local_33c;
            puVar26[10] = local_338;
            puVar26[0xb] = (float)dVar47;
            iVar25 = puVar26[2];
            iVar30 = *(int *)(DAT_833c80b4 + 0x28) + 0x7d;
            piVar34[iVar30] = piVar34[iVar30] + 1;
            piVar34[0x7a] = piVar34[0x7a] + iVar25 + 1;
          }
          else {
            *(float *)(iVar25 + 0x1790) = (float)dVar36;
            *(float *)(iVar25 + 0x1794) = local_33c;
            *(float *)(iVar25 + 0x1798) = local_338;
            *(float *)(iVar25 + 0x179c) = (float)dVar47;
            *(ulonglong *)(iVar25 + 8) = *(ulonglong *)(iVar25 + 8) | 0x8000000000000000;
          }
          if (*(char *)(iVar10 + 3) != -1) {
            if (bVar22) {
              local_31c = (float)dVar47;
              local_318 = (float)dVar54;
              dVar35 = dVar47;
            }
            else {
              local_238 = (longlong)(*(int *)((*(char *)(iVar10 + 3) + 0x60) * 4 + iVar14) >> 0x16);
              dVar35 = (double)((float)local_238 * 0.0027777778);
              uVar2 = *(uint *)((*(char *)(iVar10 + 3) + 0x60) * 4 + iVar14);
              local_1e0 = (longlong)((int)(uVar2 << 10 | uVar2 >> 0x16) >> 0x18);
              local_31c = (float)local_1e0 * 0.01;
              uVar2 = *(uint *)((*(char *)(iVar10 + 3) + 0x60) * 4 + iVar14);
              local_228 = (longlong)((int)(uVar2 << 0x12 | uVar2 >> 0xe) >> 0x18);
              local_318 = (float)local_228 * 0.01;
            }
            iVar14 = piVar34[0x72];
            if (iVar14 == *(int *)(DAT_833b98b8 + 0x90)) {
              puVar26 = (undefined4 *)
                        (piVar34[*(int *)(DAT_833c80b4 + 0x28) + 0x7b] + piVar34[0x7a] * 0x10);
              puVar26[2] = 2;
              *puVar26 = 0x1f;
              puVar26[4] = 2;
              puVar26[5] = 1;
              puVar26[8] = local_320;
              puVar26[9] = local_31c;
              puVar26[10] = local_318;
              puVar26[0xb] = (float)dVar47;
              iVar14 = puVar26[2];
              iVar25 = *(int *)(DAT_833c80b4 + 0x28) + 0x7d;
              piVar34[iVar25] = piVar34[iVar25] + 1;
              piVar34[0x7a] = piVar34[0x7a] + iVar14 + 1;
            }
            else {
              *(float *)(iVar14 + 0x17a0) = (float)dVar35;
              *(float *)(iVar14 + 0x17a4) = local_31c;
              *(float *)(iVar14 + 0x17a8) = local_318;
              *(float *)(iVar14 + 0x17ac) = (float)dVar47;
              *(ulonglong *)(iVar14 + 8) = *(ulonglong *)(iVar14 + 8) | 0x8000000000000000;
            }
          }
        }
        if ((bVar29) && (iVar14 = func_0x830f3ab0(iVar28), iVar14 != 0)) {
          dVar53 = (double)(float)((double)*(float *)(iVar14 + 4) * dVar45 + dVar53);
          dVar52 = (double)(float)((double)*(float *)(iVar14 + 8) * dVar44 + dVar52);
          dVar43 = (double)(float)((double)(float)((double)*(float *)(iVar14 + 0xc) -
                                                  (double)*(float *)(iVar14 + 4)) * dVar45);
          dVar42 = (double)(float)((double)(float)((double)*(float *)(iVar14 + 0x10) -
                                                  (double)*(float *)(iVar14 + 8)) * dVar44);
          dVar41 = (double)(float)(dVar46 / dVar43);
          dVar40 = (double)(float)(dVar46 / dVar42);
          dVar49 = (double)(float)(dVar43 + dVar53);
          dVar48 = (double)(float)(dVar42 + dVar52);
          dVar43 = -(double)(float)(dVar41 * dVar53);
          dVar42 = -(double)(float)(dVar40 * dVar52);
          dVar41 = (double)(float)((double)(float)(dVar51 - dVar49) * dVar41 + dVar46);
          dVar40 = (double)(float)((double)(float)(dVar50 - dVar48) * dVar40 + dVar46);
        }
        uVar23 = func_0x8299dbf8(*(undefined4 *)(*(int *)(*piVar13 + 4) + 0x34));
        if ((int)uVar23 != 0) {
          local_1e8 = (longlong)(int)((uVar23 & 0xffffffff) << 1);
          dVar44 = (double)(float)(dVar46 / (double)local_1e8);
          dVar51 = (double)(float)(dVar44 * dVar51);
          dVar50 = (double)(float)(dVar44 * dVar50);
          dVar53 = (double)(float)(dVar44 * dVar53);
          dVar52 = (double)(float)(dVar44 * dVar52);
          dVar49 = (double)(float)(dVar44 * dVar49);
          dVar48 = (double)(float)(dVar44 * dVar48);
        }
        if ((int)uVar23 < piVar13[0x16]) {
          dVar45 = -0.5;
          dVar44 = 0.009999999776482582;
          do {
            local_278 = (longlong)(int)uVar23;
            fVar8 = (float)local_278;
            local_270 = FUN_827fddc8(lVar11,(*(int *)(iVar10 + 4) << 0x11) >> 0x11);
            local_270 = local_270 & 0xff;
            local_2fc = (float)((double)local_270 * dVar44);
            iVar14 = piVar34[0x72];
            if (iVar14 == *(int *)(DAT_833b98b8 + 0x90)) {
              puVar26 = (undefined4 *)
                        (piVar34[*(int *)(DAT_833c80b4 + 0x28) + 0x7b] + piVar34[0x7a] * 0x10);
              puVar26[2] = 2;
              *puVar26 = 0x1f;
              puVar26[4] = 0;
              puVar26[5] = 1;
              puVar26[8] = local_300;
              puVar26[9] = local_2fc;
              puVar26[10] = local_2f8;
              puVar26[0xb] = local_2f4;
              iVar14 = puVar26[2];
              iVar28 = *(int *)(DAT_833c80b4 + 0x28) + 0x7d;
              piVar34[iVar28] = piVar34[iVar28] + 1;
              piVar34[0x7a] = piVar34[0x7a] + iVar14 + 1;
            }
            else {
              *(float *)(iVar14 + 0x1780) = fVar8;
              *(float *)(iVar14 + 0x1784) = local_2fc;
              *(undefined4 *)(iVar14 + 0x1788) = local_2f8;
              *(undefined4 *)(iVar14 + 0x178c) = local_2f4;
              *(ulonglong *)(iVar14 + 8) = *(ulonglong *)(iVar14 + 8) | 0x8000000000000000;
            }
            local_2c8 = (float)(dVar51 - dVar54);
            local_2e0 = (float)dVar45;
            local_30a = 3;
            uVar24 = uVar23 + lVar17;
            local_2dc = (float)dVar54;
            local_310 = 0;
            local_2d8 = (float)dVar43;
            local_2d4 = (float)dVar42;
            local_30e = 1;
            local_2d0 = (float)dVar47;
            local_30c = 2;
            local_2cc = (float)dVar47;
            local_2c4 = (float)dVar54;
            lVar18 = (uVar24 & 0x1fffffff) * 8 + lVar11;
            local_2c0 = (float)dVar41;
            local_2ac = -(float)(dVar50 - dVar54);
            local_294 = -(float)(dVar50 - dVar54);
            local_2bc = (float)dVar42;
            local_2b8 = (float)dVar38;
            local_2b4 = (float)dVar47;
            local_2a8 = (float)dVar41;
            local_2a4 = (float)dVar40;
            local_2a0 = (float)dVar38;
            local_29c = (float)dVar37;
            local_298 = (float)dVar45;
            local_290 = (float)dVar43;
            local_28c = (float)dVar40;
            local_288 = (float)dVar47;
            local_284 = (float)dVar37;
            if (iVar19 == 0) {
              lVar18 = lVar18 + 0x41c;
              lVar31 = (uVar24 & 0xfffffff) * 0x10 + lVar11 + 0x11c;
            }
            else {
              lVar18 = lVar18 + 0x89c;
              lVar31 = (uVar24 & 0xfffffff) * 0x10 + lVar11 + 0x59c;
            }
            local_1d0 = piVar34[0x2f];
            local_1cc = piVar34[0x30];
            local_1c8 = piVar34[0x31];
            local_1c4 = piVar34[0x32];
            iVar14 = piVar34[0x2e];
            local_2b0 = local_2c8;
            (**(code **)(*piVar34 + 0x78))(piVar34,1,0);
            local_260 = (longlong)(int)dVar49;
            local_250 = (longlong)(int)dVar48;
            uVar2 = (uint)dVar52;
            uVar3 = (uint)dVar53;
            uVar20 = (int)dVar49 + 0x1f;
            uVar27 = (int)dVar48 + 0x1f;
            iVar28 = (((int)uVar3 >> 5) + (uint)((int)uVar3 < 0 && (uVar3 & 0x1f) != 0)) * 0x20;
            piVar32 = (int *)lVar31;
            *piVar32 = iVar28;
            piVar32[1] = (((int)uVar2 >> 5) + (uint)((int)uVar2 < 0 && (uVar2 & 0x1f) != 0)) * 0x20;
            piVar32[3] = (((int)uVar27 >> 5) + (uint)((int)uVar27 < 0 && (uVar27 & 0x1f) != 0)) *
                         0x20;
            piVar32[2] = (((int)uVar20 >> 5) + (uint)((int)uVar20 < 0 && (uVar20 & 0x1f) != 0)) *
                         0x20;
            *(int *)lVar18 = iVar28;
            ((int *)lVar18)[1] = piVar32[1];
            local_2e4 = piVar32[3];
            local_2e8 = piVar32[2];
            local_2f0 = *piVar32;
            local_2ec = piVar32[1];
            (**(code **)(*piVar34 + 0x80))(piVar34,&local_2f0,0);
            local_19c = piVar34;
            func_0x82785c18(auStack_1a0,0xd,0,4,4,&local_310,1,&local_2e0);
            (**(code **)(*piVar34 + 0x78))(piVar34,iVar14,0);
            (**(code **)(*piVar34 + 0x80))(piVar34,&local_1d0,0);
            piVar32 = piVar13 + 0x20;
            if (iVar19 != 0) {
              piVar32 = piVar13 + 0x23;
            }
            local_16c = piVar34;
            uVar12 = (**(code **)(*(int *)piVar32[1] + 0x14))();
            func_0x827619a8(dVar47,auStack_170,0,lVar31,uVar12,lVar18,uVar23,0,0xffffffffffffffff);
            uVar23 = uVar23 + 1;
            dVar53 = (double)(float)(dVar53 * dVar54);
            dVar52 = (double)(float)(dVar52 * dVar54);
            dVar49 = (double)(float)(dVar49 * dVar54);
            dVar48 = (double)(float)(dVar48 * dVar54);
            dVar51 = (double)(float)(dVar51 * dVar54);
            dVar50 = (double)(float)(dVar50 * dVar54);
          } while ((int)uVar23 < piVar13[0x16]);
        }
        local_1b0 = 0xffff;
        local_1ac = 0;
        local_1bc = piVar34;
        func_0x8277ee88(auStack_1c0,(ulonglong)*(uint *)(*(int *)(*piVar13 + 4) + 0x34) + 0x330);
        switch(uVar6) {
        case 0:
          iVar10 = (*(int *)(iVar10 + 4) << 0x11) >> 0x11;
          if (iVar10 == 0) {
            uVar2 = piVar13[1];
            if (iVar19 == 0) {
              if (uVar2 < 8) {
                if (uVar2 == 1) {
                  func_0x82800b30(lVar11,piVar34,1,0,iVar4);
                }
                else if (uVar2 == 2) {
                  func_0x82800b30(lVar11,piVar34,2,0,iVar4);
                }
                else if (uVar2 == 3) {
                  func_0x82800b30(lVar11,piVar34,3,0,iVar4);
                }
                else if ((uVar2 != 4) && (uVar2 != 5)) {
                  if (uVar2 == 6) {
                    func_0x82800b30(lVar11,piVar34,4,0,iVar4);
                  }
                  else if (uVar2 == 0) {
                    func_0x82800b30(lVar11,piVar34,0,0,iVar4);
                  }
                  else {
                    func_0x82800b30(lVar11,piVar34,5,0,iVar4);
                  }
                }
              }
            }
            else if (uVar2 == 0) {
              func_0x82800b30(lVar11,piVar34,0,param_2,iVar4);
            }
          }
          else if (((iVar10 == 3) && (iVar19 == 1)) && (iVar10 = piVar13[1], iVar10 - 1U < 7)) {
            if (iVar10 == 2) {
              func_0x82800b30(lVar11,piVar34,2,1,iVar4);
            }
            else if (iVar10 == 3) {
              func_0x82800b30(lVar11,piVar34,3,1,iVar4);
            }
            else if ((iVar10 != 4) && (iVar10 != 5)) {
              if (iVar10 == 6) {
                func_0x82800b30(lVar11,piVar34,4,1,iVar4);
              }
              else if (iVar10 == 1) {
                func_0x82800b30(lVar11,piVar34,1,1,iVar4);
              }
              else {
                func_0x82800b30(lVar11,piVar34,5,1,iVar4);
              }
            }
          }
          break;
        case 1:
        case 9:
        case 0xb:
          if (iVar19 == 0) {
            func_0x82800c40(lVar11,piVar34,uVar6,0,iVar4);
          }
        }
      }
switchD_82801be8_caseD_2:
      uVar23 = (ulonglong)local_35c + 1;
      local_35c = (uint)uVar23;
    } while ((int)local_35c < piVar13[0xb]);
  }
  FUN_82efd1cc();
  FUN_82efc920();
  return;
}

