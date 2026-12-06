// rea decompile_all
// name: FUN_82e15f60
// address: 0x82e15f60
// body: available
// range: 0x82e15f60-0x82e16053 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e15f60(double param_1,int param_2,int param_3,int param_4)

{
  *(float *)(param_2 + 8) =
       (float)((double)(float)((double)*(float *)(param_4 + 8) - (double)*(float *)(param_3 + 8)) *
               param_1 + (double)*(float *)(param_3 + 8));
  *(float *)(param_2 + 0xc) =
       (float)((double)(float)((double)*(float *)(param_4 + 0xc) - (double)*(float *)(param_3 + 0xc)
                              ) * param_1 + (double)*(float *)(param_3 + 0xc));
  *(float *)(param_2 + 0x10) =
       (float)((double)(float)((double)*(float *)(param_4 + 0x10) -
                              (double)*(float *)(param_3 + 0x10)) * param_1 +
              (double)*(float *)(param_3 + 0x10));
  *(float *)(param_2 + 0x14) =
       (float)((double)(float)((double)*(float *)(param_4 + 0x14) -
                              (double)*(float *)(param_3 + 0x14)) * param_1 +
              (double)*(float *)(param_3 + 0x14));
  *(float *)(param_2 + 0x18) =
       (float)((double)(float)((double)*(float *)(param_4 + 0x18) -
                              (double)*(float *)(param_3 + 0x18)) * param_1 +
              (double)*(float *)(param_3 + 0x18));
  *(float *)(param_2 + 0x1c) =
       (float)((double)(float)((double)*(float *)(param_4 + 0x1c) -
                              (double)*(float *)(param_3 + 0x1c)) * param_1 +
              (double)*(float *)(param_3 + 0x1c));
  *(float *)(param_2 + 0x20) =
       (float)((double)(float)((double)*(float *)(param_4 + 0x20) -
                              (double)*(float *)(param_3 + 0x20)) * param_1 +
              (double)*(float *)(param_3 + 0x20));
  *(float *)(param_2 + 0x24) =
       (float)((double)(float)((double)*(float *)(param_4 + 0x24) -
                              (double)*(float *)(param_3 + 0x24)) * param_1 +
              (double)*(float *)(param_3 + 0x24));
  *(float *)(param_2 + 0x28) =
       (float)((double)(float)((double)*(float *)(param_4 + 0x28) -
                              (double)*(float *)(param_3 + 0x28)) * param_1 +
              (double)*(float *)(param_3 + 0x28));
  *(float *)(param_2 + 0x2c) =
       (float)((double)(float)((double)*(float *)(param_4 + 0x2c) -
                              (double)*(float *)(param_3 + 0x2c)) * param_1 +
              (double)*(float *)(param_3 + 0x2c));
  *(float *)(param_2 + 0x30) =
       (float)((double)(float)((double)*(float *)(param_4 + 0x30) -
                              (double)*(float *)(param_3 + 0x30)) * param_1 +
              (double)*(float *)(param_3 + 0x30));
  *(float *)(param_2 + 0x34) =
       (float)((double)(float)((double)*(float *)(param_4 + 0x34) -
                              (double)*(float *)(param_3 + 0x34)) * param_1 +
              (double)*(float *)(param_3 + 0x34));
  return;
}

