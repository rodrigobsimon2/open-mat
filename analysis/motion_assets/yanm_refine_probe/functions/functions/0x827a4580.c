// rea decompile_all
// name: FUN_827a4580
// address: 0x827a4580
// body: available
// range: 0x827a4580-0x827a46c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6c44eab37c2dee01acfce773da5ba586597ab25a888effc73941977a22fd4c18
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/yanm_refine_probe/seeds.tsv (sha256 9f111a933462ae1d92d8a7f59b428e9cab6ccd99a7f33b0364a199212393312a: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827a4580(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  double dVar2;
  double dVar3;
  float local_60;
  float local_5c;
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  float local_34;
  
  uVar1 = FUN_82efc90c();
  dVar3 = 0.0;
  dVar2 = 1.0;
  local_60 = 0.0;
  local_5c = 0.0;
  local_58 = 0.0;
  local_54 = 1.0;
  local_50 = 0.0;
  local_4c = 0.0;
  local_48 = 0.0;
  local_44 = 1.0;
  local_40 = 0.0;
  local_3c = 0.0;
  local_38 = 0.0;
  local_34 = 1.0;
  func_0x827a4248(&local_40,param_3);
  FUN_827a43c0(&local_60,&local_40,param_2);
  func_0x827a42c0(&local_60,&local_60);
  local_40 = (float)dVar3;
  local_3c = (float)dVar3;
  local_38 = (float)dVar3;
  local_34 = (float)dVar2;
  func_0x827a4248(&local_40,param_3);
  FUN_827a43c0(&local_50,&local_40,param_4);
  func_0x827a42c0(&local_50,&local_50);
  local_40 = (local_50 + local_60) * -0.25;
  local_3c = (local_4c + local_5c) * -0.25;
  local_38 = (local_48 + local_58) * -0.25;
  local_34 = (local_44 + local_54) * -0.25;
  func_0x827a4198(&local_40,&local_40);
  FUN_827a43c0(uVar1,param_3,&local_40);
  return;
}

