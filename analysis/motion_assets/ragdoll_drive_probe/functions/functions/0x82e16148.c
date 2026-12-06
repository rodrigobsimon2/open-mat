// rea decompile_all
// name: FUN_82e16148
// address: 0x82e16148
// body: available
// range: 0x82e16148-0x82e16267 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e16148(double param_1,int param_2,int param_3,int param_4)

{
  float *pfVar1;
  float *pfVar2;
  float *pfVar3;
  float *pfVar4;
  longlong lVar5;
  
  pfVar2 = (float *)(param_4 + -4);
  pfVar3 = (float *)(param_2 + 0xc);
  pfVar4 = (float *)(param_3 + 8);
  lVar5 = 0x17;
  do {
    *(float *)((int)pfVar4 + (param_2 - param_3)) =
         (float)((double)(float)((double)*(float *)((int)pfVar4 + (param_4 - param_3)) -
                                (double)*pfVar4) * param_1 + (double)*pfVar4);
    *pfVar3 = (float)((double)(float)((double)*(float *)((int)pfVar3 + (param_4 - param_2)) -
                                     (double)pfVar4[1]) * param_1 + (double)pfVar4[1]);
    pfVar3[1] = (float)((double)(float)((double)pfVar2[5] - (double)pfVar4[2]) * param_1 +
                       (double)pfVar4[2]);
    pfVar3[2] = (float)((double)(float)((double)pfVar2[6] - (double)pfVar4[3]) * param_1 +
                       (double)pfVar4[3]);
    pfVar3[3] = (float)((double)(float)((double)pfVar2[7] - (double)pfVar4[4]) * param_1 +
                       (double)pfVar4[4]);
    pfVar3[4] = (float)((double)(float)((double)pfVar2[8] - (double)pfVar4[5]) * param_1 +
                       (double)pfVar4[5]);
    pfVar3[5] = (float)((double)(float)((double)pfVar2[9] - (double)pfVar4[6]) * param_1 +
                       (double)pfVar4[6]);
    pfVar3[6] = (float)((double)(float)((double)pfVar2[10] - (double)pfVar4[7]) * param_1 +
                       (double)pfVar4[7]);
    pfVar3[7] = (float)((double)(float)((double)pfVar2[0xb] - (double)pfVar4[8]) * param_1 +
                       (double)pfVar4[8]);
    pfVar3[8] = (float)((double)(float)((double)pfVar2[0xc] - (double)pfVar4[9]) * param_1 +
                       (double)pfVar4[9]);
    pfVar3[9] = (float)((double)(float)((double)pfVar2[0xd] - (double)pfVar4[10]) * param_1 +
                       (double)pfVar4[10]);
    pfVar1 = pfVar4 + 0xb;
    pfVar4 = pfVar4 + 0xe;
    pfVar2 = pfVar2 + 0xe;
    pfVar3[10] = (float)((double)(float)((double)*pfVar2 - (double)*pfVar1) * param_1 +
                        (double)*pfVar1);
    pfVar3 = pfVar3 + 0xe;
    lVar5 = lVar5 + -1;
  } while (lVar5 != 0);
  return;
}

