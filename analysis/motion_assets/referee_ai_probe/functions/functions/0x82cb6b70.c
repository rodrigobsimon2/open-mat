// rea decompile_all
// name: FUN_82cb6b70
// address: 0x82cb6b70
// body: available
// range: 0x82cb6b70-0x82cb6c27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cb6b70(int param_1)

{
  int iVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  
  iVar1 = func_0x82b7b3a8(DAT_83574a08,*(undefined4 *)(param_1 + 0x2efc));
  dVar5 = (double)*(float *)(iVar1 + 0x274);
  dVar2 = (double)func_0x82d67938(*(undefined4 *)(param_1 + 0x7518));
  dVar4 = (double)(float)(dVar2 - 3.1415927410125732);
  dVar2 = (double)FUN_82efdb78(dVar4);
  dVar3 = (double)(float)dVar2;
  dVar2 = (double)FUN_82efdc58(dVar4);
  dVar2 = (double)FUN_82efda48(dVar3,-(double)(float)dVar2);
  dVar2 = (double)func_0x827a47f8((double)(float)(dVar5 - (double)(float)dVar2));
  *(uint *)(param_1 + 0x7698) = (uint)(dVar2 < 0.0);
  return;
}

