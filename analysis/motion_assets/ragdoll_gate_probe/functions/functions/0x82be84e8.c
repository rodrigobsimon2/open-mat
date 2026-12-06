// rea decompile_all
// name: FUN_82be84e8
// address: 0x82be84e8
// body: available
// range: 0x82be84e8-0x82be888f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be84e8(undefined8 param_1,undefined8 param_2)

{
  float fVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined8 in_r0;
  int iVar6;
  undefined4 *puVar7;
  ulonglong uVar8;
  undefined4 *puVar9;
  int iVar10;
  int *piVar11;
  int iVar12;
  int iVar13;
  longlong lVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs59 [16];
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  undefined4 uStack_1b4;
  float local_1b0;
  float local_1ac;
  undefined4 local_1a8;
  float local_1a4;
  float local_1a0;
  float local_19c;
  float local_198;
  float local_194;
  float local_190;
  float local_18c;
  int local_188;
  float local_184;
  float local_180;
  float local_17c;
  float local_178;
  float local_174;
  undefined1 auStack_170 [16];
  undefined1 auStack_160 [16];
  undefined1 auStack_150 [16];
  undefined1 auStack_140 [16];
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [16];
  undefined1 auStack_110 [64];
  undefined1 auStack_d0 [208];
  
  iVar6 = FUN_82efc8e0();
  dVar18 = 0.01745329238474369;
  dVar16 = 0.0872664600610733;
  dVar17 = 0.0;
  iVar10 = 0;
  iVar12 = iVar6 + 0xe778;
  piVar11 = (int *)(iVar6 + 0x114);
  do {
    iVar2 = *piVar11;
    if (iVar2 != -1) {
      iVar3 = *(int *)(iVar6 + 0xc);
      uVar8 = (ulonglong)*(uint *)(iVar2 * 4 + *(int *)(iVar3 + 0x20)) - 1;
      if ((-1 < (longlong)uVar8) &&
         (*(int *)((int)((uVar8 & 0xffffffff) << 2) + *(int *)(iVar3 + 0x14)) != 0)) {
        iVar4 = iVar2 * 4;
        uVar8 = (ulonglong)*(uint *)(*(int *)(iVar3 + 0x20) + iVar4) - 1;
        if ((longlong)uVar8 < 0) {
          iVar13 = 0;
        }
        else {
          iVar13 = *(int *)((int)((uVar8 & 0xffffffff) << 2) + *(int *)(iVar3 + 0x14));
        }
        if ((*(uint *)(*(short *)(*(int *)(*(int *)(iVar3 + 0x2c) + 0xc) + iVar2 * 2) * 4 +
                      *(int *)((int)param_2 + 0x1c)) & 2) != 0) {
          func_0x8262c118(param_2);
        }
        altv207_13(in_vs32,in_vs35);
        iVar3 = *(int *)((int)param_2 + 0x1c);
        iVar5 = (int)in_r0;
        puVar7 = (undefined4 *)((uint)(auStack_170 + iVar5) & 0xfffffff0);
        *puVar7 = in_register_000103f0;
        puVar7[1] = in_register_000103f4;
        puVar7[2] = in_register_000103f8;
        puVar7[3] = in_vr63;
        altv207_13(in_vs35,in_vs58);
        puVar7 = (undefined4 *)((uint)(auStack_160 + iVar5) & 0xfffffff0);
        *puVar7 = in_register_000103e0;
        puVar7[1] = in_register_000103e4;
        puVar7[2] = in_register_000103e8;
        puVar7[3] = in_vr62;
        altv207_13(in_vs35,in_vs59);
        puVar7 = (undefined4 *)((uint)(auStack_150 + iVar5) & 0xfffffff0);
        *puVar7 = in_register_000103d0;
        puVar7[1] = in_register_000103d4;
        puVar7[2] = in_register_000103d8;
        puVar7[3] = in_vr61;
        if ((*(uint *)(iVar3 + iVar4) & 2) != 0) {
          func_0x8262c118(param_2,iVar2);
        }
        altv207_13(in_vs32,in_vs43);
        iVar2 = (int)in_r0;
        puVar7 = (undefined4 *)((uint)(auStack_140 + iVar2) & 0xfffffff0);
        *puVar7 = in_register_000103c0;
        puVar7[1] = in_register_000103c4;
        puVar7[2] = in_register_000103c8;
        puVar7[3] = in_vr60;
        in_vs59 = altv207_13(in_vs43,in_vs58);
        puVar7 = (undefined4 *)((uint)(auStack_130 + iVar2) & 0xfffffff0);
        *puVar7 = in_register_000103b0;
        puVar7[1] = in_register_000103b4;
        puVar7[2] = in_register_000103b8;
        puVar7[3] = in_vr59;
        in_vs58 = altv207_13(in_vs43,in_vs59);
        local_1a8 = 0xffffffff;
        local_1b0 = (float)dVar17;
        local_1ac = (float)dVar17;
        puVar7 = (undefined4 *)((uint)(auStack_120 + iVar2) & 0xfffffff0);
        *puVar7 = in_register_000103a0;
        puVar7[1] = in_register_000103a4;
        puVar7[2] = in_register_000103a8;
        puVar7[3] = in_vr58;
        func_0x824b47d8(auStack_170,auStack_d0);
        func_0x824b47d8(auStack_140,auStack_110);
        puVar9 = &uStack_1b4;
        puVar7 = (undefined4 *)(iVar12 + -4);
        lVar14 = 8;
        do {
          puVar7 = puVar7 + 1;
          puVar9 = puVar9 + 1;
          *puVar9 = *puVar7;
          lVar14 = lVar14 + -1;
        } while (lVar14 != 0);
        if ((((iVar10 == 1) || (iVar10 == 10)) || (iVar10 == 0xb)) ||
           (dVar15 = dVar17, iVar10 == 0xc)) {
          dVar15 = dVar16;
        }
        func_0x82e17c50(dVar15,&local_1b0,*(undefined4 *)(iVar13 + 0xc),auStack_d0,auStack_110);
        local_190 = (float)dVar17;
        local_18c = (float)dVar17;
        local_188 = -1;
        func_0x82e17110(&local_190,*(undefined4 *)(iVar13 + 0xc));
        if (local_188 == 2) {
          if (((double)local_1a0 < (double)local_180) &&
             (dVar15 = -(double)(float)((double)(DAT_833c80f0 * DAT_8333a044) * dVar18 -
                                       (double)local_180), (double)local_1a0 <= dVar15)) {
            local_1a0 = (float)dVar15;
          }
          if ((double)local_184 < (double)local_1a4) {
            dVar15 = (double)(DAT_833c80f0 * DAT_8333a044) * dVar18 + (double)local_184;
LAB_82be8820:
            if ((float)dVar15 <= local_1a4) {
              local_1a4 = (float)dVar15;
            }
          }
        }
        else if (local_188 == 7) {
          if (((double)local_194 < (double)local_174) &&
             (dVar15 = -(double)(float)((double)(DAT_833c80f0 * DAT_8333a044) * dVar18 -
                                       (double)local_174), (double)local_194 <= dVar15)) {
            local_194 = (float)dVar15;
          }
          if (((double)local_198 < (double)local_178) &&
             (dVar15 = -(double)(float)((double)(DAT_833c80f0 * DAT_8333a044) * dVar18 -
                                       (double)local_178), (double)local_198 <= dVar15)) {
            local_198 = (float)dVar15;
          }
          if (((double)local_17c < (double)local_19c) &&
             (fVar1 = (float)((double)(DAT_833c80f0 * DAT_8333a044) * dVar18 + (double)local_17c),
             (double)fVar1 <= (double)local_19c)) {
            local_19c = fVar1;
          }
          if (((double)local_1a0 < (double)local_180) &&
             (dVar15 = -(double)(float)((double)(DAT_833c80f0 * DAT_8333a044) * dVar18 -
                                       (double)local_180), (double)local_1a0 <= dVar15)) {
            local_1a0 = (float)dVar15;
          }
          if ((double)local_184 < (double)local_1a4) {
            dVar15 = (double)(DAT_833c80f0 * DAT_8333a044) * dVar18 + (double)local_184;
            goto LAB_82be8820;
          }
        }
        local_1ac = (float)piVar11[0x397d];
        uVar8 = (ulonglong)*(uint *)(*(int *)(*(int *)(iVar6 + 0xc) + 0x20) + iVar4) - 1;
        if ((-1 < (longlong)uVar8) &&
           (iVar2 = *(int *)((int)((uVar8 & 0xffffffff) << 2) +
                            *(int *)(*(int *)(iVar6 + 0xc) + 0x14)), iVar2 != 0)) {
          func_0x82e171d8(&local_1b0,*(undefined4 *)(iVar2 + 0xc));
        }
      }
    }
    iVar10 = iVar10 + 1;
    piVar11 = piVar11 + 1;
    iVar12 = iVar12 + 0x20;
    if (0x1a < iVar10) {
      return;
    }
  } while( true );
}

