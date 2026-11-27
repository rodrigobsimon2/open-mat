// rea decompile_all
// name: FUN_82241828
// address: 0x82241828
// body: available
// range: 0x82241828-0x82241cd3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 77fa4e92cdb1c2e9e33cff14d99b878fe5a35717cfa72bf5a8e25cc8518516e2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_yanm_probe/seeds.tsv (sha256 086f1654ff798ccf01f417884ca15830f9df7b034d4cfb566641a87bbe79c1a9: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82241828(undefined8 param_1,ulonglong *param_2,short *param_3,undefined8 param_4,
                 ulonglong param_5)

{
  byte bVar1;
  float fVar2;
  uint uVar3;
  uint *puVar4;
  int iVar5;
  float *pfVar6;
  float fVar7;
  float fVar8;
  int in_r0;
  int iVar9;
  ulonglong *puVar10;
  longlong lVar11;
  ulonglong uVar12;
  int iVar13;
  ulonglong uVar14;
  longlong lVar15;
  longlong lVar16;
  undefined1 *puVar18;
  longlong lVar19;
  undefined1 in_vs32 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar20 [16];
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float in_register_00010380;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103e0;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  short sStack_b2;
  undefined1 local_b0 [8];
  undefined8 local_a8;
  float local_a0;
  float local_9c;
  float local_98;
  undefined4 local_94;
  undefined1 auStack_90 [12];
  undefined4 local_84;
  undefined1 auStack_80 [12];
  undefined4 local_74;
  ulonglong local_68;
  char *pcVar17;
  
  iVar9 = FUN_82efc8f0();
  puVar4 = (uint *)param_4;
  if ((float)puVar4[2] < 1e-07) {
    *(uint *)param_2 = puVar4[3];
    *(uint *)((int)param_2 + 4) = puVar4[4];
    *(uint *)(param_2 + 1) = puVar4[5];
    *(uint *)((int)param_2 + 0xc) = 0x3f800000;
  }
  else {
    fVar2 = *(float *)(iVar9 + 0x30);
    uVar12 = (ulonglong)*param_3;
    uVar3 = puVar4[1];
    lVar11 = (ulonglong)*(uint *)(iVar9 + 0x6c) + (param_5 & 0xfffffff) * 0x10;
    fVar7 = (float)(longlong)param_3[1];
    iVar13 = (int)*param_3;
    puVar10 = (ulonglong *)lVar11;
    if (fVar2 < fVar7) {
      if (iVar13 != 0) {
        uVar14 = *puVar10;
        local_a8 = puVar10[1];
        lVar19 = uVar12 - 1;
        if (lVar19 < 0) {
          return;
        }
        local_94 = 0;
        altv207_13(in_vs32,in_vs40);
        lVar16 = (uVar12 & 0x3fffffff) * 4 + (ulonglong)*puVar4;
        while( true ) {
          pcVar17 = (char *)lVar16;
          bVar1 = pcVar17[3];
          altv300_21(in_vs32,in_vs62);
          local_a0 = (float)(longlong)*pcVar17;
          local_9c = (float)(longlong)pcVar17[1];
          local_98 = (float)(longlong)pcVar17[2];
          altv207_13(in_vs32,in_vs40);
          pfVar6 = (float *)((uint)(auStack_80 + in_r0) & 0xfffffff0);
          *pfVar6 = in_register_00010360 * in_register_00010380;
          pfVar6[1] = in_register_00010364 * in_register_00010380;
          pfVar6[2] = in_register_00010368 * in_register_00010380;
          pfVar6[3] = in_vr54 * in_register_00010380;
          local_74 = 0;
          altv207_13(in_vs32,in_vs42);
          puVar18 = auStack_90;
          pfVar6 = (float *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
          *pfVar6 = in_register_000103f0 - in_register_00010340;
          pfVar6[1] = in_register_000103f4 - in_register_00010344;
          pfVar6[2] = in_register_000103f8 - in_register_00010348;
          pfVar6[3] = in_vr63 - in_vr52;
          fVar7 = fVar7 - (float)bVar1;
          local_84 = local_a8._4_4_;
          altv207_13(in_vs32,in_vs42);
          pfVar6 = (float *)((uint)(local_b0 + in_r0) & 0xfffffff0);
          *pfVar6 = in_register_000103f0;
          pfVar6[1] = in_register_000103f4;
          pfVar6[2] = in_register_000103f8;
          pfVar6[3] = in_vr63;
          if (fVar7 <= fVar2) {
            if (iVar13 != (int)lVar19) {
              puVar18 = local_b0;
              *param_3 = (short)lVar19;
              sStack_b2 = (short)(int)fVar7;
              param_3[1] = sStack_b2;
              *puVar10 = uVar14;
              puVar10[1] = local_a8;
              uVar12 = local_a8;
            }
            puVar10 = (ulonglong *)
                      func_0x822411f8((double)((fVar2 - fVar7) / (float)bVar1),auStack_80,param_4,
                                      *param_3,lVar11,uVar12,*(undefined4 *)(iVar9 + 0x14),
                                      lVar16 + -4,puVar18);
            uVar12 = *puVar10;
            param_2[1] = puVar10[1];
            *param_2 = uVar12;
            return;
          }
          if ((int)lVar19 == 0) break;
          lVar19 = lVar19 + -1;
          lVar16 = lVar16 + -4;
          if (lVar19 < 0) {
            return;
          }
        }
        if (iVar13 != 0) {
          sStack_b2 = (short)(int)fVar7;
          *param_3 = 0;
          param_3[1] = sStack_b2;
          *puVar10 = uVar14;
          puVar10[1] = local_a8;
        }
      }
    }
    else {
      lVar19 = uVar12 + 1;
      if ((uint)lVar19 != uVar3) {
        uVar14 = *puVar10;
        local_a8 = puVar10[1];
        if ((int)uVar3 <= (int)(uint)lVar19) {
          return;
        }
        lVar15 = uVar12 + 2;
        local_94 = 0;
        altv207_13(in_vs32,in_vs62);
        lVar16 = (uVar12 & 0x3fffffff) * 4 + (ulonglong)*puVar4;
        while( true ) {
          iVar5 = (int)lVar16;
          bVar1 = *(byte *)(iVar5 + 7);
          auVar20 = altv300_21(in_vs32,in_vs61);
          local_98 = (float)(longlong)*(char *)(iVar5 + 6);
          local_a0 = (float)(longlong)*(char *)(lVar16 + 4);
          local_9c = (float)(longlong)*(char *)(iVar5 + 5);
          altv207_13(in_vs32,in_vs61);
          pfVar6 = (float *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
          *pfVar6 = in_register_000103c0 * in_register_000103e0;
          pfVar6[1] = in_register_000103c4 * in_register_000103e0;
          pfVar6[2] = in_register_000103c8 * in_register_000103e0;
          pfVar6[3] = in_vr60 * in_register_000103e0;
          local_84 = 0;
          altv207_13(in_vs32,auVar20);
          fVar8 = (float)bVar1 + fVar7;
          pfVar6 = (float *)((uint)(auStack_80 + in_r0) & 0xfffffff0);
          *pfVar6 = in_register_000103f0 + in_register_000103a0;
          pfVar6[1] = in_register_000103f4 + in_register_000103a4;
          pfVar6[2] = in_register_000103f8 + in_register_000103a8;
          pfVar6[3] = in_vr63 + in_vr58;
          local_74 = local_a8._4_4_;
          altv207_13(in_vs32,in_vs57);
          pfVar6 = (float *)((uint)(local_b0 + in_r0) & 0xfffffff0);
          *pfVar6 = in_register_000103f0;
          pfVar6[1] = in_register_000103f4;
          pfVar6[2] = in_register_000103f8;
          pfVar6[3] = in_vr63;
          if (fVar2 <= fVar8) {
            if (iVar13 != (int)(lVar19 + -1)) {
              *param_3 = (short)(lVar19 + -1);
              sStack_b2 = (short)(int)fVar7;
              param_3[1] = sStack_b2;
              *puVar10 = uVar14;
              puVar10[1] = local_a8;
              uVar12 = uVar14;
            }
            local_68 = local_a8;
            puVar10 = (ulonglong *)
                      func_0x822411f8((double)((fVar2 - fVar7) / (float)bVar1),auStack_80,param_4,
                                      *param_3,lVar11,uVar12,*(undefined4 *)(iVar9 + 0x14));
            uVar12 = *puVar10;
            param_2[1] = puVar10[1];
            *param_2 = uVar12;
            return;
          }
          if ((uint)lVar15 == uVar3) break;
          lVar19 = lVar19 + 1;
          lVar15 = lVar15 + 1;
          lVar16 = lVar16 + 4;
          fVar7 = fVar8;
          if ((int)uVar3 <= (int)lVar19) {
            return;
          }
        }
        if (iVar13 != (int)lVar19) {
          *param_3 = (short)lVar19;
          sStack_b2 = (short)(int)fVar8;
          param_3[1] = sStack_b2;
          *puVar10 = uVar14;
          puVar10[1] = local_a8;
        }
      }
    }
    *param_2 = *puVar10;
    param_2[1] = puVar10[1];
  }
  return;
}

