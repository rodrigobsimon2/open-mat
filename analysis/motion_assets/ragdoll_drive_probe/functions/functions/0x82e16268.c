// rea decompile_all
// name: FUN_82e16268
// address: 0x82e16268
// body: available
// range: 0x82e16268-0x82e1642f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e16268(void)

{
  float fVar1;
  int iVar2;
  float fVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  int *piVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  float *pfVar13;
  double extraout_f1;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  
  lVar4 = FUN_82efc90c();
  dVar17 = 0.0;
  if (0.0 <= extraout_f1) {
    iVar2 = (int)lVar4;
    dVar16 = extraout_f1;
    if ((double)*(float *)(iVar2 + 0xa10) <= 0.0) {
      FUN_82efcac0(lVar4,lVar4 + 0x508,0x508);
    }
    else {
      dVar14 = (double)(float)(extraout_f1 / (double)*(float *)(iVar2 + 0xa10));
      dVar15 = dVar17;
      if ((0.0 <= dVar14) && (dVar15 = dVar14, 1.0 < dVar14)) {
        dVar15 = 1.0;
      }
      FUN_82e16148(dVar15,lVar4,lVar4,lVar4 + 0x508);
      fVar1 = (float)((double)*(float *)(iVar2 + 0xa10) - dVar16);
      *(float *)(iVar2 + 0xa10) = fVar1;
      if ((double)fVar1 < dVar17) {
        *(float *)(iVar2 + 0xa10) = (float)dVar17;
      }
    }
    lVar6 = 0x3c7;
    lVar12 = lVar4 + 0x3078;
    lVar8 = lVar4 + 0xf7c;
    do {
      pfVar13 = (float *)lVar12;
      dVar15 = (double)*pfVar13;
      if (dVar17 < dVar15) {
        piVar9 = (int *)lVar8;
        fVar3 = (float)(longlong)*piVar9;
        fVar1 = (float)((double)(longlong)(piVar9[1] + *piVar9) - dVar15);
        if (fVar3 <= fVar1) {
          fVar1 = ((fVar1 - fVar3) / (float)(longlong)piVar9[1]) *
                  ((float)piVar9[4] - (float)piVar9[3]) + (float)piVar9[3];
        }
        else {
          fVar1 = ((float)piVar9[3] - (float)piVar9[2]) * (fVar1 / fVar3) + (float)piVar9[2];
        }
        *pfVar13 = (float)(dVar15 - dVar16);
        if ((double)(float)(dVar15 - dVar16) < dVar17) {
          *pfVar13 = (float)dVar17;
        }
        if ((dVar17 < (double)fVar1) && (lVar10 = 0, 0 < piVar9[-1])) {
          lVar7 = (-0xf7c - lVar4) + lVar8;
          do {
            lVar11 = (ulonglong)*(uint *)((int)((lVar6 + lVar10 & 0xffffffffU) << 2) + iVar2) * 0x38
            ;
            lVar5 = lVar11 + lVar4;
            FUN_82e15f60(lVar5,lVar5,lVar7 + lVar11 + lVar4 + 0xa14);
            lVar10 = lVar10 + 1;
          } while ((int)lVar10 < *(int *)((int)lVar8 + -4));
        }
      }
      lVar6 = lVar6 + 0x15f;
      lVar12 = lVar12 + 4;
      lVar8 = lVar8 + 0x57c;
    } while ((int)lVar6 < 0xd60);
  }
  return;
}

