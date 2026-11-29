// rea decompile_all
// name: FUN_827a46c8
// address: 0x827a46c8
// body: available
// range: 0x827a46c8-0x827a47e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6c44eab37c2dee01acfce773da5ba586597ab25a888effc73941977a22fd4c18
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/yanm_refine_probe/seeds.tsv (sha256 9f111a933462ae1d92d8a7f59b428e9cab6ccd99a7f33b0364a199212393312a: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827a46c8(double param_1,double param_2,double param_3,undefined8 param_4)

{
  undefined8 uVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  longlong local_40;
  undefined8 local_38;
  
  dVar5 = (double)(float)(param_1 * 0.5);
  dVar4 = (double)(float)(param_2 * 0.5);
  dVar3 = (double)(float)(param_3 * 0.5);
  dVar2 = (double)FUN_82efdb78(dVar5);
  dVar6 = 0.0;
  local_60 = (ulonglong)(uint)(float)dVar2 << 0x20;
  local_58 = (ulonglong)local_58._4_4_;
  dVar2 = (double)FUN_82efdc58(dVar5);
  local_58 = CONCAT44(local_58._0_4_,(float)dVar2);
  local_38 = local_58;
  local_40 = local_60;
  local_60._0_4_ = (float)dVar6;
  dVar2 = (double)FUN_82efdb78(dVar4);
  local_60 = CONCAT44(local_60._0_4_,(float)dVar2);
  local_58._0_4_ = (float)dVar6;
  dVar2 = (double)FUN_82efdc58(dVar4);
  local_50 = local_60;
  local_58 = CONCAT44(local_58._0_4_,(float)dVar2);
  local_48 = local_58;
  local_60 = CONCAT44((float)dVar6,(float)dVar6);
  dVar2 = (double)FUN_82efdb78(dVar3);
  local_58._0_4_ = (float)dVar2;
  dVar2 = (double)FUN_82efdc58(dVar3);
  local_58 = CONCAT44(local_58._0_4_,(float)dVar2);
  uVar1 = FUN_827a43c0(param_4,&local_60,&local_50);
  FUN_827a43c0(uVar1,param_4,&local_40);
  return;
}

