// rea decompile_all
// name: FUN_82be5b08
// address: 0x82be5b08
// body: available
// range: 0x82be5b08-0x82be5d3b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be5b08(undefined8 param_1,undefined8 param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  float *pfVar3;
  float *pfVar4;
  undefined8 in_r0;
  int iVar5;
  int iVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  longlong lVar9;
  int *piVar10;
  int iVar11;
  undefined1 *puVar12;
  undefined4 *puVar13;
  int iVar14;
  longlong lVar15;
  undefined1 in_vs32 [16];
  undefined1 auVar16 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs58 [16];
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  float in_vr62;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  int local_1b0 [2];
  undefined8 uStack_1a8;
  undefined1 local_1a0 [16];
  undefined1 auStack_190 [32];
  undefined1 auStack_170 [16];
  undefined1 auStack_160 [16];
  undefined1 auStack_150 [16];
  undefined1 auStack_140 [16];
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [16];
  undefined1 auStack_110 [16];
  undefined1 auStack_100 [56];
  undefined8 auStack_c8 [25];
  
  iVar5 = FUN_82efc8f0();
  lVar9 = 2;
  local_1b0[0] = 2;
  local_1b0[1] = 3;
  piVar10 = local_1b0;
  do {
    iVar11 = (*piVar10 + 0x34fc) * 4;
    iVar6 = *(int *)(iVar11 + iVar5);
    if ((iVar6 != 0) && (*(int *)(iVar6 + 8) != 0)) {
      iVar14 = 0;
      puVar12 = auStack_100;
      puVar13 = (undefined4 *)(*(int *)(iVar6 + 0xc) + 0x14);
      do {
        iVar6 = func_0x82be2c50(iVar5,*puVar13);
        if ((iVar6 < 0) || (iVar6 = *(int *)((iVar6 + 0x45) * 4 + iVar5), iVar6 < 0)) {
          if (iVar14 < 2) goto LAB_82be5d18;
          break;
        }
        if ((*(uint *)(iVar6 * 4 + *(int *)((int)param_2 + 0x1c)) & 2) != 0) {
          func_0x8262c118(param_2);
        }
        altv207_13(in_vs32,in_vs43);
        iVar6 = (int)in_r0;
        puVar2 = (undefined4 *)((uint)(auStack_130 + iVar6) & 0xfffffff0);
        *puVar2 = in_register_000103f0;
        puVar2[1] = in_register_000103f4;
        puVar2[2] = in_register_000103f8;
        puVar2[3] = in_vr63;
        altv207_13(in_vs43,in_vs57);
        puVar2 = (undefined4 *)((uint)(auStack_120 + iVar6) & 0xfffffff0);
        *puVar2 = in_register_000103e0;
        puVar2[1] = in_register_000103e4;
        puVar2[2] = in_register_000103e8;
        puVar2[3] = in_vr62;
        altv207_13(in_vs43,in_vs58);
        puVar2 = (undefined4 *)((uint)(auStack_110 + iVar6) & 0xfffffff0);
        *puVar2 = in_register_000103d0;
        puVar2[1] = in_register_000103d4;
        puVar2[2] = in_register_000103d8;
        puVar2[3] = in_vr61;
        func_0x824b47d8(auStack_130,puVar12);
        iVar14 = iVar14 + 1;
        puVar13 = puVar13 + 1;
        puVar12 = puVar12 + 0x40;
      } while (iVar14 < 2);
      puVar7 = &uStack_1a8;
      puVar8 = auStack_c8;
      lVar15 = 8;
      do {
        puVar8 = puVar8 + 1;
        puVar7 = puVar7 + 1;
        *puVar7 = *puVar8;
        lVar15 = lVar15 + -1;
      } while (lVar15 != 0);
      func_0x8279e918(local_1a0,local_1a0);
      altv207_13(in_vs32,in_vs43);
      altv207_13(in_vs32,in_vs42);
      altv207_13(in_vs32,in_vs41);
      pfVar3 = (float *)((uint)(auStack_190 + (int)in_r0) & 0xfffffff0);
      pfVar4 = (float *)((uint)(auStack_170 + (int)in_r0) & 0xfffffff0);
      in_vs37 = vectorMultiplyAddFloatingPoint(in_vs36,in_vs32,in_vs37);
      auVar16 = vectorMultiplyAddFloatingPoint(in_vs38,in_vs32,in_vs39);
      in_vs40 = vectorMultiplyAddFloatingPoint(in_vs40,in_vs45,in_vs37);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs41,in_vs45,auVar16);
      fVar17 = in_vr63 * *pfVar4 + in_register_000103f8;
      fVar18 = in_vr63 * pfVar4[1] + in_register_000103f8;
      fVar19 = in_vr63 * pfVar4[2] + in_register_000103f8;
      fVar20 = in_vr63 * pfVar4[3] + in_register_000103f8;
      fVar21 = in_vr62 * *pfVar4 + *pfVar3;
      fVar22 = in_vr62 * pfVar4[1] + pfVar3[1];
      fVar23 = in_vr62 * pfVar4[2] + pfVar3[2];
      fVar24 = in_vr62 * pfVar4[3] + pfVar3[3];
      (**(code **)(**(int **)(iVar11 + iVar5) + 0x20))(*(int **)(iVar11 + iVar5),1,auStack_160);
      piVar1 = *(int **)(iVar11 + iVar5);
      pfVar3 = (float *)((uint)(auStack_150 + (int)in_r0) & 0xfffffff0);
      *pfVar3 = fVar21;
      pfVar3[1] = fVar22;
      pfVar3[2] = fVar23;
      pfVar3[3] = fVar24;
      pfVar3 = (float *)((uint)(auStack_140 + (int)in_r0) & 0xfffffff0);
      *pfVar3 = fVar17;
      pfVar3[1] = fVar18;
      pfVar3[2] = fVar19;
      pfVar3[3] = fVar20;
      (**(code **)(*piVar1 + 0x1c))(piVar1,1,auStack_160);
    }
LAB_82be5d18:
    lVar9 = lVar9 + -1;
    piVar10 = piVar10 + 1;
    if (lVar9 == 0) {
      return;
    }
  } while( true );
}

