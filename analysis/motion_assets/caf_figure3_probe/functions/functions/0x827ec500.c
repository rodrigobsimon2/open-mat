// rea decompile_all
// name: FUN_827ec500
// address: 0x827ec500
// body: available
// range: 0x827ec500-0x827ec5b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 318a9d9b83980b5f3718510ca55888d25f624cb818c80d32910f2e031e789892
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure3_probe/seeds.tsv (sha256 be93030cd18bfdd32853cd9e324ec0bdc49d3f34bff58ae7cfdd5b7a7fa6b14d: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_827ec500(undefined8 param_1,int param_2,undefined8 param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float *pfVar4;
  float *pfVar5;
  
  FUN_82efc8e4();
  FUN_82efd190();
  FUN_82efca20(param_3,0,0xe0);
  pfVar5 = (float *)(param_2 + 0xc);
  pfVar4 = (float *)param_3;
  fVar3 = *(float *)(param_2 + 8) + pfVar4[1];
  pfVar4[1] = fVar3;
  fVar1 = pfVar4[2];
  fVar2 = *pfVar5;
  pfVar4[2] = fVar2 + fVar1;
  *(float *)(((int)pfVar4 - param_2) + (int)pfVar5) =
       *(float *)(param_2 + 0x10) + *(float *)(((int)pfVar4 - param_2) + (int)pfVar5);
  *pfVar4 = *(float *)(param_2 + 4) + *pfVar4;
  pfVar4[1] = *(float *)(param_2 + 0xe8) + fVar3;
  pfVar4[2] = *(float *)(param_2 + 0xec) + fVar2 + fVar1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

