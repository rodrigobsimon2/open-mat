// rea decompile_all
// name: FUN_827a3f78
// address: 0x827a3f78
// body: available
// range: 0x827a3f78-0x827a415f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7bb623cc2a825b2d05612cc9008058a2653ce900825780e17d109e4106715a94
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/chunk_probe/seeds.tsv (sha256 e2822244b32ac1f746e023128cf0eadbf962ef5db0f29cbc347cf45efab895e2: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827a3f78(undefined8 param_1,longlong param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  float fVar10;
  float fVar11;
  int iVar12;
  int iVar13;
  float *pfVar14;
  longlong lVar15;
  longlong lVar16;
  ulonglong uVar17;
  undefined8 *puVar18;
  ulonglong uVar19;
  longlong lVar20;
  undefined8 uStack_78;
  float local_70 [4];
  float local_60;
  float local_5c;
  float local_58;
  float local_50;
  float local_4c;
  float local_48;
  
  pfVar14 = (float *)FUN_82efc904();
  puVar18 = &uStack_78;
  param_2 = param_2 + -8;
  lVar20 = 8;
  do {
    param_2 = param_2 + 8;
    puVar18 = puVar18 + 1;
    *puVar18 = *(undefined8 *)param_2;
    lVar20 = lVar20 + -1;
  } while (lVar20 != 0);
  fVar1 = local_48 + local_5c + local_70[0];
  if (fVar1 <= 0.0) {
    uVar17 = (ulonglong)(local_70[0] < local_5c);
    if (local_70[(uint)(local_70[0] < local_5c) * 5] < local_48) {
      uVar17 = 2;
    }
    lVar15 = uVar17 * 4;
    iVar12 = (int)uVar17;
    uVar7 = *(uint *)(&DAT_83322418 + (int)lVar15);
    uVar19 = (ulonglong)uVar7;
    lVar16 = ((ulonglong)uVar7 & 0x3fffffff) * 4;
    iVar9 = (int)lVar16;
    uVar8 = *(uint *)(&DAT_83322418 + iVar9);
    uVar17 = (ulonglong)uVar8;
    lVar20 = ((ulonglong)uVar8 & 0x3fffffff) * 4;
    iVar13 = (int)lVar20;
    fVar1 = *(float *)((int)local_70 + (int)((lVar16 + uVar17 & 0xffffffff) << 2));
    fVar2 = *(float *)((int)local_70 + (int)((lVar20 + uVar19 & 0xffffffff) << 2));
    fVar3 = local_70[iVar9 + iVar12];
    fVar4 = *(float *)((int)local_70 + (int)((lVar15 + uVar19 & 0xffffffff) << 2));
    fVar5 = local_70[iVar13 + iVar12];
    fVar6 = *(float *)((int)local_70 + (int)((lVar15 + uVar17 & 0xffffffff) << 2));
    fVar11 = SQRT((local_70[iVar12 * 5] -
                  (*(float *)((int)local_70 +
                             (int)((uVar17 + ((ulonglong)uVar8 & 0x3fffffff) * 4 & 0xffffffff) << 2)
                             ) +
                  *(float *)((int)local_70 +
                            (int)((uVar19 + ((ulonglong)uVar7 & 0x3fffffff) * 4 & 0xffffffff) << 2))
                  )) + 1.0);
    fVar10 = 0.5 / fVar11;
    *(float *)((int)lVar15 + (int)pfVar14) = fVar11 * 0.5;
    pfVar14[3] = (fVar1 - fVar2) * fVar10;
    *(float *)(iVar9 + (int)pfVar14) = (fVar3 + fVar4) * fVar10;
    *(float *)(iVar13 + (int)pfVar14) = (fVar5 + fVar6) * fVar10;
  }
  else {
    fVar1 = SQRT(fVar1 + 1.0);
    fVar2 = 0.5 / fVar1;
    pfVar14[3] = fVar1 * 0.5;
    *pfVar14 = (local_58 - local_4c) * fVar2;
    pfVar14[1] = (local_50 - local_70[2]) * fVar2;
    pfVar14[2] = (local_70[1] - local_60) * fVar2;
  }
  return;
}

