// rea decompile_all
// name: FUN_82236550
// address: 0x82236550
// body: available
// range: 0x82236550-0x82236d27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 26390b7d8dd9a22cea7402cc93b1ef1b020d398c544655c0aa0e814b02c704ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_comp_probe/seeds.tsv (sha256 12fedae8044153aade6f35872d2f828df4cb6543bfaf9b7a06df61013e78bb86: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82236550(undefined8 param_1,undefined8 param_2,longlong param_3,longlong param_4,
                 longlong param_5,ulonglong param_6)

{
  float fVar1;
  int iVar2;
  uint uVar3;
  float *pfVar4;
  int iVar5;
  uint uVar6;
  char *pcVar7;
  char *pcVar10;
  ulonglong uVar8;
  char *pcVar11;
  longlong lVar9;
  uint uVar12;
  int iVar13;
  short *psVar14;
  double dVar15;
  double extraout_f1;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  float local_150;
  float local_14c;
  float local_148;
  longlong local_140;
  ulonglong local_138;
  longlong local_130;
  longlong local_128;
  longlong local_120;
  longlong local_118;
  ulonglong local_110;
  longlong local_108;
  ulonglong local_100;
  longlong local_f8;
  longlong local_f0;
  longlong local_e8;
  longlong local_e0;
  float local_d0;
  float local_cc;
  float local_c8;
  ulonglong local_c0;
  float local_ac;
  float local_a8;
  float local_a4;
  
  FUN_82efc8ec();
  pcVar7 = (char *)FUN_82efd1ac();
  iVar2 = *(int *)(pcVar7 + 0x2d8);
  if (0 < iVar2) {
    uVar12 = (uint)((double)*(float *)(pcVar7 + 0x2e8) * extraout_f1);
    local_140 = (longlong)(int)uVar12;
    if (iVar2 <= (int)uVar12) {
      uVar12 = iVar2 - 1;
    }
    uVar6 = uVar12 & 3;
    iVar2 = (int)uVar12 >> 2;
    if ((param_6 & 0xffffffff) == 0) {
      iVar13 = 0;
      if (0 < *(int *)(pcVar7 + 0x2e0)) {
        dVar17 = 1.9685039520263672;
        dVar16 = 1.1811023950576782;
        dVar20 = -3.1415927410125732;
        dVar22 = 6.2831854820251465;
        dVar21 = 3.1415927410125732;
        dVar19 = 0.049473900347948074;
        dVar18 = 0.003921568859368563;
        param_5 = param_5 + 0x10;
        psVar14 = (short *)(pcVar7 + 0x1f6);
        pcVar11 = pcVar7;
        do {
          if (*pcVar11 == '\x01') {
            pcVar10 = (char *)(psVar14[-1] * 0x10 + *(int *)(pcVar7 + 700));
          }
          else {
            pcVar10 = (char *)(((uint)*(byte *)(*(int *)(pcVar7 + 0x2dc) * iVar13 +
                                                *(int *)(pcVar7 + 0x2cc) + iVar2) + (int)psVar14[-1]
                               ) * 0x10 + *(int *)(pcVar7 + 700));
          }
          local_140 = (longlong)*pcVar10;
          local_100 = (ulonglong)pcVar10[5];
          local_e8 = (longlong)pcVar10[10];
          local_e0 = (longlong)pcVar10[uVar6 + 1];
          local_120 = (longlong)pcVar10[uVar6 + 6];
          local_f0 = (longlong)pcVar10[uVar6 + 0xb];
          local_110 = (ulonglong)(byte)pcVar10[0xf];
          fVar1 = (float)((double)(float)((double)local_110 * dVar18) * dVar19);
          local_14c = (float)local_120 * fVar1 + (float)((double)(longlong)local_100 * dVar19);
          local_148 = (float)local_f0 * fVar1 + (float)((double)local_e8 * dVar19);
          local_150 = (float)local_e0 * fVar1 + (float)((double)local_140 * dVar19);
          while (dVar15 = (double)local_150, dVar21 < dVar15) {
            local_150 = (float)(dVar15 - dVar22);
          }
          while (dVar15 < dVar20) {
            local_150 = (float)(dVar15 + dVar22);
            dVar15 = (double)local_150;
          }
          while (dVar15 = (double)local_14c, dVar21 < dVar15) {
            local_14c = (float)(dVar15 - dVar22);
          }
          while (dVar15 < dVar20) {
            local_14c = (float)(dVar15 + dVar22);
            dVar15 = (double)local_14c;
          }
          while (dVar15 = (double)local_148, dVar21 < dVar15) {
            local_148 = (float)(dVar15 - dVar22);
          }
          while (dVar15 < dVar20) {
            local_148 = (float)(dVar15 + dVar22);
            dVar15 = (double)local_148;
          }
          if (pcVar11[1] == '\x01') {
            pcVar10 = (char *)(*psVar14 * 0x10 + *(int *)(pcVar7 + 0x2c0));
          }
          else {
            pcVar10 = (char *)((iVar2 + *psVar14) * 0x10 + *(int *)(pcVar7 + 0x2c0));
          }
          local_c0 = (ulonglong)(byte)pcVar10[0xf];
          local_138 = (ulonglong)pcVar10[10];
          local_130 = (longlong)*pcVar10;
          local_128 = (longlong)pcVar10[uVar6 + 1];
          local_118 = (longlong)pcVar10[uVar6 + 6];
          local_f8 = (longlong)pcVar10[5];
          pfVar4 = (float *)param_5;
          local_ac = pfVar4[1];
          local_a8 = pfVar4[2];
          local_a4 = pfVar4[3];
          local_108 = (longlong)pcVar10[uVar6 + 0xb];
          fVar1 = (float)((double)(float)((double)local_c0 * dVar18) * dVar16);
          local_cc = local_ac + (float)local_118 * fVar1 + (float)((double)local_f8 * dVar17);
          local_d0 = *pfVar4 + (float)local_128 * fVar1 + (float)((double)local_130 * dVar17);
          local_c8 = local_a8 +
                     (float)local_108 * fVar1 + (float)((double)(longlong)local_138 * dVar17);
          func_0x82235f58(&local_150,&local_d0,param_3);
          iVar13 = iVar13 + 1;
          param_3 = param_3 + 0x40;
          pcVar11 = pcVar11 + 2;
          psVar14 = psVar14 + 2;
          param_5 = param_5 + 0x50;
        } while (iVar13 < *(int *)(pcVar7 + 0x2e0));
        FUN_82efd1f8();
        return;
      }
    }
    else {
      iVar13 = (int)param_4;
      if (0 < iVar13) {
        dVar17 = 1.9685039520263672;
        dVar16 = 1.1811023950576782;
        dVar20 = -3.1415927410125732;
        psVar14 = (short *)(pcVar7 + 500);
        dVar22 = 6.2831854820251465;
        dVar21 = 3.1415927410125732;
        dVar19 = 0.049473900347948074;
        dVar18 = 0.003921568859368563;
        do {
          uVar12 = *(uint *)param_6;
          if ((0 < (int)uVar12) && ((int)uVar12 < iVar13)) {
            if (pcVar7[uVar12 * 2] == '\x01') {
              pcVar11 = (char *)(*psVar14 * 0x10 + *(int *)(pcVar7 + 700));
            }
            else {
              uVar3 = *(uint *)param_6;
              pcVar11 = (char *)(((uint)*(byte *)(*(int *)(pcVar7 + 0x2dc) * uVar3 +
                                                  *(int *)(pcVar7 + 0x2cc) + iVar2) +
                                 (int)*(short *)(pcVar7 + (uVar3 + 0x7d) * 4)) * 0x10 +
                                *(int *)(pcVar7 + 700));
            }
            local_f8 = (longlong)*pcVar11;
            local_108 = (longlong)pcVar11[10];
            local_138 = (ulonglong)(byte)pcVar11[0xf];
            local_118 = (longlong)pcVar11[5];
            local_128 = (longlong)pcVar11[uVar6 + 1];
            local_130 = (longlong)pcVar11[uVar6 + 0xb];
            local_c0 = (ulonglong)pcVar11[uVar6 + 6];
            fVar1 = (float)((double)(float)((double)local_138 * dVar18) * dVar19);
            local_148 = (float)local_130 * fVar1 + (float)((double)local_108 * dVar19);
            local_14c = (float)(longlong)local_c0 * fVar1 + (float)((double)local_118 * dVar19);
            local_150 = (float)local_128 * fVar1 + (float)((double)local_f8 * dVar19);
            while (dVar15 = (double)local_150, dVar21 < dVar15) {
              local_150 = (float)(dVar15 - dVar22);
            }
            while (dVar15 < dVar20) {
              local_150 = (float)(dVar15 + dVar22);
              dVar15 = (double)local_150;
            }
            while (dVar15 = (double)local_14c, dVar21 < dVar15) {
              local_14c = (float)(dVar15 - dVar22);
            }
            while (dVar15 < dVar20) {
              local_14c = (float)(dVar15 + dVar22);
              dVar15 = (double)local_14c;
            }
            while (dVar15 = (double)local_148, dVar21 < dVar15) {
              local_148 = (float)(dVar15 - dVar22);
            }
            while (dVar15 < dVar20) {
              local_148 = (float)(dVar15 + dVar22);
              dVar15 = (double)local_148;
            }
            uVar8 = (ulonglong)uVar12 + 0xd;
            if (pcVar7[uVar12 * 2 + 1] == '\x01') {
              pcVar11 = *(char **)(pcVar7 + (int)((uVar8 & 0xffffffff) << 3));
            }
            else {
              pcVar11 = (char *)(*(int *)(pcVar7 + (int)((uVar8 & 0xffffffff) << 3)) + iVar2 * 0x10)
              ;
            }
            local_110 = (ulonglong)pcVar11[5];
            local_f0 = (longlong)*pcVar11;
            local_120 = (longlong)pcVar11[uVar6 + 1];
            local_e8 = (longlong)pcVar11[uVar6 + 0xb];
            local_e0 = (longlong)pcVar11[10];
            local_100 = (ulonglong)(byte)pcVar11[0xf];
            local_140 = (longlong)pcVar11[uVar6 + 6];
            lVar9 = ((ulonglong)uVar12 + ((ulonglong)uVar12 & 0x3fffffff) * 4 & 0xfffffff) * 0x10 +
                    param_5;
            iVar5 = (int)lVar9;
            local_a8 = *(float *)(iVar5 + 0x18);
            local_ac = *(float *)(iVar5 + 0x14);
            local_a4 = *(float *)(iVar5 + 0x1c);
            fVar1 = (float)((double)(float)((double)local_100 * dVar18) * dVar16);
            local_cc = local_ac +
                       (float)local_140 * fVar1 + (float)((double)(longlong)local_110 * dVar17);
            local_d0 = *(float *)(iVar5 + 0x10) +
                       (float)local_120 * fVar1 + (float)((double)local_f0 * dVar17);
            local_c8 = local_a8 + (float)local_e8 * fVar1 + (float)((double)local_e0 * dVar17);
            func_0x82235f58(&local_150,&local_d0,param_3,lVar9 + 0x10);
          }
          param_4 = param_4 + -1;
          param_3 = param_3 + 0x40;
          psVar14 = psVar14 + 2;
          param_6 = param_6 + 4;
        } while (param_4 != 0);
      }
    }
  }
  FUN_82efd1f8();
  return;
}

