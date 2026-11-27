// rea decompile_all
// name: FUN_82b77ae0
// address: 0x82b77ae0
// body: available
// range: 0x82b77ae0-0x82b77d4f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b77ae0(void)

{
  float fVar1;
  float *pfVar2;
  undefined8 in_r0;
  undefined1 *puVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint *puVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  uint *puVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs57 [16];
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  undefined1 auVar19 [16];
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined4 uStack_b4;
  undefined1 auStack_b0 [12];
  undefined4 local_a4;
  float local_a0 [40];
  
  FUN_82efc8e8();
  puVar3 = (undefined1 *)FUN_82efd1b4();
  iVar9 = 0;
  iVar11 = 0;
  *(undefined4 *)(puVar3 + 0x43948) = 100;
  if (0 < *(int *)(puVar3 + 0x1664)) {
    dVar14 = 360.0;
    dVar15 = 20.0;
    dVar16 = 0.0;
    dVar18 = 100.0;
    puVar12 = (uint *)(puVar3 + 0x12fb0);
    puVar4 = puVar3;
    do {
      dVar17 = dVar18;
      if (0 < iVar11) {
        dVar17 = (double)(float)((double)((float)(longlong)iVar9 / (float)(longlong)iVar11) * dVar18
                                );
      }
      puVar4 = (undefined1 *)func_0x827a87d0(puVar4);
      dVar13 = dVar15;
      if (dVar16 < (double)(float)(dVar18 - dVar17)) {
        dVar13 = dVar16;
      }
      dVar13 = (double)(float)((double)(float)(dVar18 - dVar17) * dVar13 + dVar18);
      dVar17 = dVar18;
      if ((dVar13 <= dVar18) && (dVar17 = dVar13, dVar13 < dVar16)) {
        dVar17 = dVar16;
      }
      iVar10 = 0;
      if ((double)(longlong)(int)((uint)puVar4 % 100) < dVar17) {
LAB_82b77c08:
        uVar5 = func_0x827a87d0(puVar4);
        uVar6 = *(uint *)(puVar3 + 0x364a4);
        trapWord(6,(ulonglong)uVar6,0);
        uVar5 = uVar5 - (uVar5 / uVar6) * uVar6;
        puVar4 = (undefined1 *)func_0x827a87d0();
        uVar6 = (uint)puVar4 & 3;
        if (((8 < (int)*(uint *)(puVar3 + 0x364a4)) && (-1 < (int)uVar5)) && (iVar7 = 0, 0 < iVar11)
           ) {
          puVar8 = (uint *)(puVar3 + 0x12fbc);
          do {
            if ((uVar5 == puVar8[-3]) && (uVar6 == *puVar8)) {
              altv207_13(in_vs43,in_vs57);
              auVar19 = vectorSplatImmediateSignedWord128(1);
              vectorSplatImmediateSignedWord128(0);
              uStack_b4 = (undefined4)*(undefined8 *)(puVar12 + 6);
              local_a4 = uStack_b4;
              altv207_13(in_vs32,in_vs37);
              pfVar2 = (float *)((uint)(auStack_b0 + (int)in_r0) & 0xfffffff0);
              *pfVar2 = in_register_000103c0 - in_register_000103f0;
              pfVar2[1] = in_register_000103c4 - in_register_000103f4;
              pfVar2[2] = in_register_000103c8 - in_register_000103f8;
              pfVar2[3] = in_vr60 - in_vr63;
              auVar19 = vectorConvertFromSignedFixedPoint128(auVar19,1);
              altv207_13(in_vs32,in_vs35);
              fVar1 = in_register_000103f0 * in_register_000103f0 +
                      in_register_000103f4 * in_register_000103f4 +
                      in_register_000103f8 * in_register_000103f8;
              in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
              in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
              in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
              pfVar2 = (float *)((int)local_a0 + (int)in_r0 & 0xfffffff0);
              *pfVar2 = fVar1 * auVar19._0_4_;
              pfVar2[1] = fVar1 * auVar19._4_4_;
              pfVar2[2] = fVar1 * auVar19._8_4_;
              pfVar2[3] = fVar1 * auVar19._12_4_;
              puVar4 = auStack_b0;
              if ((double)local_a0[0] < dVar14) goto LAB_82b77d00;
            }
            iVar7 = iVar7 + 1;
            puVar8 = puVar8 + 0x14;
            if (iVar11 <= iVar7) break;
          } while( true );
        }
        goto LAB_82b77d18;
      }
      uVar5 = 0xffffffff;
      uVar6 = 0;
LAB_82b77d18:
      *puVar12 = uVar5;
      puVar12[3] = uVar6;
      if (-1 < (int)uVar5) {
        iVar9 = iVar9 + 1;
      }
      iVar11 = iVar11 + 1;
      puVar12 = puVar12 + 0x14;
    } while (iVar11 < *(int *)(puVar3 + 0x1664));
  }
  FUN_82efd200();
  return;
LAB_82b77d00:
  iVar10 = iVar10 + 1;
  if (10000 < iVar10) goto LAB_82b77d18;
  goto LAB_82b77c08;
}

