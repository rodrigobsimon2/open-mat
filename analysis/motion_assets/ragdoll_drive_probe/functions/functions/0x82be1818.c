// rea decompile_all
// name: entry
// address: 0x82be1818
// body: available
// range: 0x82be1818-0x82be18ef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(int param_1)

{
  float fVar1;
  float *pfVar2;
  longlong lVar3;
  
  pfVar2 = (float *)(param_1 + 0x80);
  *(undefined4 *)(param_1 + 0x6c) = 0xbf800000;
  lVar3 = 5;
  *(undefined4 *)(param_1 + 0x80) = 0xbf800000;
  *(undefined4 *)(param_1 + 0x74) = 0x44610000;
  *(undefined4 *)(param_1 + 0x70) = 0x44610000;
  *(undefined4 *)(param_1 + 0x7c) = 0x44610000;
  *(undefined4 *)(param_1 + 0x78) = 0x44610000;
  *(undefined4 *)(param_1 + 0x88) = 0x42c80000;
  *(undefined4 *)(param_1 + 0x84) = 0x42c80000;
  *(undefined4 *)(param_1 + 0x90) = 0x42c80000;
  *(undefined4 *)(param_1 + 0x8c) = 0x42c80000;
  do {
    pfVar2[5] = 0.0;
    if (pfVar2[10] == 0.0) {
      if ((0.0 <= pfVar2[-5]) && (pfVar2[-5] < pfVar2[-0x1f])) {
        pfVar2[10] = 1.4013e-45;
LAB_82be18e0:
        pfVar2[5] = 1.0;
      }
    }
    else {
      fVar1 = *pfVar2;
      if ((fVar1 < 0.0) || (pfVar2[-0x1f] <= fVar1)) {
        pfVar2[10] = 0.0;
      }
      else {
        fVar1 = pfVar2[-0x1f] / fVar1 - 1.0;
        pfVar2[5] = fVar1;
        if (1.0 <= fVar1) goto LAB_82be18e0;
      }
    }
    pfVar2 = pfVar2 + 1;
    lVar3 = lVar3 + -1;
    if (lVar3 == 0) {
      return;
    }
  } while( true );
}

