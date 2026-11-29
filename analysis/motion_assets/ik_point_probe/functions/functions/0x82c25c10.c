// rea decompile_all
// name: FUN_82c25c10
// address: 0x82c25c10
// body: available
// range: 0x82c25c10-0x82c2611b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a7974c6e9d2d667f8a47b8b0462f53b85baa402a518c4780eac2b615622f132
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c26118 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ik_point_probe/seeds.tsv (sha256 54cca4d1847358f5d9e2b0e53c7b7d71db3b98f96db2ea614ed480a5352e0a35: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c25c10(undefined8 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  float *pfVar5;
  int iVar6;
  undefined8 in_r0;
  int iVar8;
  ulonglong uVar7;
  int iVar9;
  undefined8 uVar10;
  longlong lVar11;
  uint uVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  undefined1 in_vs32 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs58 [16];
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103f0;
  float local_270;
  float local_26c;
  float local_268;
  float local_264;
  float local_260;
  float local_25c;
  float local_258;
  float local_254;
  float local_250;
  float local_24c;
  float local_248;
  float local_244;
  float local_240;
  float local_23c;
  float local_238;
  float local_234;
  float local_230;
  float local_22c;
  float local_228;
  float local_224;
  float local_220;
  float local_21c;
  float local_218;
  float local_214;
  float local_210;
  float local_20c;
  float local_208;
  float local_204;
  float local_200;
  float local_1fc;
  float local_1f8;
  float local_1f4;
  float local_1f0;
  float local_1ec;
  float local_1e8;
  float local_1e4;
  float local_1e0;
  float local_1dc;
  float local_1d8;
  float local_1d4;
  float local_1d0;
  float local_1cc;
  float local_1c8;
  float local_1c4;
  float local_1c0;
  float local_1bc;
  float local_1b8;
  float local_1b4;
  float local_1b0;
  float local_1ac;
  float local_1a8;
  float local_1a4;
  float local_1a0;
  float local_19c;
  float local_198;
  float local_194;
  float local_190;
  float local_18c;
  float local_188;
  float local_184;
  float local_180;
  float local_17c;
  float local_178;
  float local_174;
  float local_170;
  float local_16c;
  float local_168;
  float local_164;
  float local_160;
  float local_15c;
  float local_158;
  float local_154;
  float local_150;
  float local_14c;
  float local_148;
  float local_144;
  float local_140;
  float local_13c;
  float local_138;
  float local_134;
  float local_130;
  float local_12c;
  float local_128;
  float local_124;
  float local_120;
  float local_11c;
  float local_118;
  float local_114;
  float local_110;
  float local_10c;
  float local_108;
  float local_104;
  float local_100;
  float local_fc;
  float local_f8;
  float local_f4;
  float local_f0;
  float local_ec;
  float local_e8;
  float local_e4;
  float local_e0;
  float local_dc;
  float local_d8;
  float local_d4;
  float local_d0;
  float local_cc;
  float local_c8;
  float local_c4;
  longlong local_c0;
  longlong local_b8;
  undefined8 local_b0;
  undefined4 local_a8;
  undefined4 uStack_a4;
  
  FUN_82efc8f0();
  iVar8 = FUN_82efd1a8();
  iVar1 = *(int *)(*(int *)(iVar8 + 0x20) + 0x130);
  iVar2 = *(int *)(iVar1 + 0xbb4);
  if (iVar2 != 0) {
    uVar3 = *(undefined4 *)(param_2 + 4);
    dVar13 = -1.0;
    dVar14 = 0.0;
    dVar15 = 0.009999999776482582;
    dVar16 = 1.2999999523162842;
    dVar19 = 0.699999988079071;
    lVar11 = 0;
    dVar17 = 1.2000000476837158;
    dVar18 = 0.800000011920929;
    dVar20 = 1.0;
    do {
      uVar7 = func_0x82c1d5b8(uVar3,lVar11);
      if ((int)uVar7 == -1) break;
      if (*(int *)(iVar8 + 0x4c) != 0) {
        uVar7 = func_0x82d62938();
      }
      iVar9 = func_0x82b57268(iVar1,2);
      uVar12 = (uint)uVar7;
      if (((iVar9 == 0) || ((uVar12 != 0x15 && (uVar12 != 0x16)))) && (uVar12 != 0xffffffff)) {
        local_270 = (float)dVar20;
        local_26c = (float)dVar20;
        iVar9 = ((int)uVar12 >> 5) * 4;
        local_268 = (float)dVar20;
        local_264 = (float)dVar20;
        local_260 = (float)dVar20;
        iVar6 = iVar8 + 0x10c0;
        local_25c = (float)dVar20;
        local_258 = (float)dVar20;
        local_254 = (float)dVar18;
        local_250 = (float)dVar17;
        local_24c = (float)dVar20;
        *(uint *)(iVar9 + iVar8 + 0x15e0) = 1 << (uVar12 & 0x1f) | *(uint *)(iVar9 + iVar8 + 0x15e0)
        ;
        local_248 = (float)dVar20;
        local_244 = (float)dVar19;
        local_240 = (float)dVar17;
        local_23c = (float)dVar20;
        local_238 = (float)dVar20;
        local_234 = (float)dVar19;
        local_230 = (float)dVar20;
        local_22c = (float)dVar20;
        local_228 = (float)dVar20;
        local_224 = (float)dVar18;
        local_220 = (float)dVar20;
        local_21c = (float)dVar20;
        local_218 = (float)dVar20;
        local_214 = (float)dVar18;
        local_210 = (float)dVar20;
        local_20c = (float)dVar16;
        local_208 = (float)dVar20;
        local_204 = (float)dVar19;
        local_200 = (float)dVar20;
        local_1fc = (float)dVar16;
        uVar4 = *(uint *)(param_2 + 8);
        local_1f8 = (float)dVar20;
        local_1f4 = (float)dVar19;
        local_1f0 = (float)dVar20;
        local_1ec = (float)dVar20;
        local_1e8 = (float)dVar20;
        local_1e4 = (float)dVar18;
        local_1e0 = (float)dVar20;
        local_1dc = (float)dVar20;
        local_1d8 = (float)dVar20;
        local_1d4 = (float)dVar18;
        local_1d0 = (float)dVar20;
        local_1cc = (float)dVar20;
        local_1c8 = (float)dVar20;
        local_1c4 = (float)dVar18;
        local_1c0 = (float)dVar20;
        local_1bc = (float)dVar20;
        local_1b8 = (float)dVar20;
        local_1b4 = (float)dVar18;
        local_1b0 = (float)dVar20;
        local_1ac = (float)dVar20;
        local_1a8 = (float)dVar20;
        local_1a4 = (float)dVar18;
        local_1a0 = (float)dVar20;
        local_19c = (float)dVar20;
        local_198 = (float)dVar20;
        local_194 = (float)dVar18;
        local_190 = (float)dVar20;
        local_18c = (float)dVar20;
        local_188 = (float)dVar20;
        local_184 = (float)dVar18;
        local_180 = (float)dVar20;
        local_17c = (float)dVar20;
        local_178 = (float)dVar20;
        local_174 = (float)dVar19;
        local_170 = (float)dVar20;
        local_16c = (float)dVar20;
        local_168 = (float)dVar20;
        local_164 = (float)dVar19;
        local_160 = (float)dVar20;
        local_15c = (float)dVar20;
        local_158 = (float)dVar20;
        local_154 = (float)dVar19;
        local_150 = (float)dVar20;
        local_14c = (float)dVar20;
        local_148 = (float)dVar20;
        local_144 = (float)dVar19;
        local_140 = (float)dVar20;
        local_13c = (float)dVar20;
        local_138 = (float)dVar20;
        local_134 = (float)dVar19;
        local_130 = (float)dVar20;
        local_12c = (float)dVar20;
        local_128 = (float)dVar20;
        local_124 = (float)dVar19;
        local_120 = (float)dVar20;
        local_11c = (float)dVar20;
        local_118 = (float)dVar20;
        local_114 = (float)dVar19;
        local_110 = (float)dVar20;
        local_10c = (float)dVar20;
        local_108 = (float)dVar20;
        local_104 = (float)dVar19;
        local_100 = (float)dVar20;
        local_fc = (float)dVar20;
        local_f8 = (float)dVar20;
        local_f4 = (float)dVar19;
        local_f0 = (float)dVar20;
        local_ec = (float)dVar20;
        local_e8 = (float)dVar20;
        local_e4 = (float)dVar19;
        local_e0 = (float)dVar20;
        local_dc = (float)dVar20;
        local_d8 = (float)dVar20;
        local_d4 = (float)dVar19;
        local_d0 = (float)dVar20;
        local_cc = (float)dVar20;
        local_c8 = (float)dVar20;
        local_c4 = (float)dVar19;
        if (uVar4 < 7) {
          if (uVar4 == 1) {
            iVar9 = (int)((uVar7 & 0xffffffff) << 4);
            iVar6 = (int)((uVar7 + (uVar7 & 0x7fffffff) * 2 & 0xffffffff) << 4) + iVar6;
            uVar10 = *(undefined8 *)((int)&local_268 + iVar9);
            *(undefined8 *)(iVar6 + 0x20) = *(undefined8 *)((int)&local_270 + iVar9);
            *(undefined8 *)(iVar6 + 0x28) = uVar10;
          }
          else if (uVar4 == 2) {
            local_b8 = (longlong)*(int *)(param_2 + 0xc);
            iVar6 = uVar12 * 0x30 + iVar6;
            *(float *)(iVar6 + 0x20) = (float)dVar20;
            *(float *)(iVar6 + 0x24) = (float)dVar20;
            *(float *)(iVar6 + 0x28) = (float)dVar20;
            *(float *)(iVar6 + 0x2c) = (float)((double)local_b8 * dVar15);
          }
          else if (uVar4 == 3) {
            if (uVar12 == 2) {
              *(undefined8 *)(iVar8 + 0x1130) = *(undefined8 *)(iVar1 + 0xbd0);
              *(undefined8 *)(iVar8 + 0x1138) = *(undefined8 *)(iVar1 + 0xbd8);
              *(undefined8 *)(iVar8 + 0x1140) = *(undefined8 *)(iVar1 + 0xbe0);
              *(undefined8 *)(iVar8 + 0x1148) = *(undefined8 *)(iVar1 + 0xbe8);
            }
            else if (uVar12 == 3) {
              *(undefined8 *)(iVar8 + 0x1160) = *(undefined8 *)(iVar1 + 0xbd0);
              *(undefined8 *)(iVar8 + 0x1168) = *(undefined8 *)(iVar1 + 0xbd8);
              *(undefined8 *)(iVar8 + 0x1170) = *(undefined8 *)(iVar1 + 0xbe0);
              uVar10 = *(undefined8 *)(iVar1 + 0xbe8);
              *(float *)(iVar8 + 0x1168) = (float)((double)*(float *)(iVar8 + 0x1168) * dVar13);
              *(undefined8 *)(iVar8 + 0x1178) = uVar10;
            }
          }
          else if (uVar4 == 4) {
            iVar6 = uVar12 * 0x30 + iVar6;
            *(float *)(iVar6 + 0x18) = (float)dVar14;
            *(float *)(iVar6 + 0x14) = (float)dVar14;
            *(float *)(iVar6 + 0x10) = (float)dVar14;
            *(float *)(iVar6 + 0x1c) = (float)dVar20;
            *(float *)(iVar6 + 0x20) = (float)dVar20;
            *(float *)(iVar6 + 0x24) = (float)dVar20;
            *(float *)(iVar6 + 0x28) = (float)dVar20;
            *(float *)(iVar6 + 0x2c) = (float)dVar20;
          }
          else if (uVar4 == 5) {
            altv300_21(in_vs32,in_vs58);
            iVar9 = uVar12 * 0x30 + iVar2 + 0xbf70;
            iVar6 = uVar12 * 0x30 + iVar6;
            uStack_a4 = *(undefined4 *)(iVar9 + 0x1c);
            altv207_13(in_vs32,in_vs40);
            pfVar5 = (float *)((int)&local_b0 + (int)in_r0 & 0xfffffff0);
            *pfVar5 = in_register_000103d0 * in_register_000103f0;
            pfVar5[1] = in_register_000103d4 * in_register_000103f0;
            pfVar5[2] = in_register_000103d8 * in_register_000103f0;
            pfVar5[3] = in_vr61 * in_register_000103f0;
            *(undefined8 *)(iVar6 + 0x10) = local_b0;
            *(ulonglong *)(iVar6 + 0x18) = CONCAT44(local_a8,uStack_a4);
            *(float *)(iVar6 + 0x20) = (float)(dVar20 / (double)*(float *)(iVar9 + 0x20));
            *(float *)(iVar6 + 0x24) = (float)(dVar20 / (double)*(float *)(iVar9 + 0x24));
            *(float *)(iVar6 + 0x28) = (float)(dVar20 / (double)*(float *)(iVar9 + 0x28));
            *(float *)(iVar6 + 0x2c) = (float)(dVar20 / (double)*(float *)(iVar9 + 0x2c));
          }
          else if (uVar4 == 0) {
            iVar6 = uVar12 * 0x30 + iVar6;
            *(float *)(iVar6 + 0x20) = (float)dVar20;
            *(float *)(iVar6 + 0x24) = (float)dVar20;
            *(float *)(iVar6 + 0x28) = (float)dVar20;
            *(float *)(iVar6 + 0x2c) = (float)dVar20;
          }
          else {
            local_c0 = (longlong)*(int *)(param_2 + 0xc);
            iVar6 = uVar12 * 0x30 + iVar6;
            *(float *)(iVar6 + 0x20) = (float)dVar20;
            *(float *)(iVar6 + 0x24) = (float)dVar20;
            *(float *)(iVar6 + 0x28) = (float)dVar20;
            *(float *)(iVar6 + 0x2c) = (float)((double)local_c0 * dVar15);
            *(undefined4 *)(iVar6 + 0x30) = 1;
          }
        }
      }
      lVar11 = lVar11 + 1;
    } while ((int)lVar11 < 10);
  }
  FUN_82efd1f4();
  FUN_82efc940();
  return;
}

