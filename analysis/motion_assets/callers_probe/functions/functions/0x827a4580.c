// rea decompile_all
// name: FUN_827a4580
// address: 0x827a4580
// body: available
// range: 0x827a4580-0x827a46c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827a4580(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  double dVar2;
  double dVar3;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  
  uVar1 = FUN_82efc90c();
  dVar3 = 0.0;
  dVar2 = 1.0;
  fStack_60 = 0.0;
  fStack_5c = 0.0;
  fStack_58 = 0.0;
  fStack_54 = 1.0;
  fStack_50 = 0.0;
  fStack_4c = 0.0;
  fStack_48 = 0.0;
  fStack_44 = 1.0;
  fStack_40 = 0.0;
  fStack_3c = 0.0;
  fStack_38 = 0.0;
  fStack_34 = 1.0;
  FUN_827a4248(&fStack_40,param_3);
  FUN_827a43c0(&fStack_60,&fStack_40,param_2);
  FUN_827a42c0(&fStack_60,&fStack_60);
  fStack_40 = (float)dVar3;
  fStack_3c = (float)dVar3;
  fStack_38 = (float)dVar3;
  fStack_34 = (float)dVar2;
  FUN_827a4248(&fStack_40,param_3);
  FUN_827a43c0(&fStack_50,&fStack_40,param_4);
  FUN_827a42c0(&fStack_50,&fStack_50);
  fStack_40 = (fStack_50 + fStack_60) * -0.25;
  fStack_3c = (fStack_4c + fStack_5c) * -0.25;
  fStack_38 = (fStack_48 + fStack_58) * -0.25;
  fStack_34 = (fStack_44 + fStack_54) * -0.25;
  FUN_827a4198(&fStack_40,&fStack_40);
  FUN_827a43c0(uVar1,param_3,&fStack_40);
  return;
}

