// rea decompile_all
// name: FUN_827a48d0
// address: 0x827a48d0
// body: available
// range: 0x827a48d0-0x827a4983 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827a48d0(byte *param_1,int param_2,int *param_3)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte bVar5;
  int *piVar6;
  byte *pbVar7;
  undefined4 uStack_10;
  
  pbVar7 = param_1 + param_2;
  piVar6 = param_3;
  if (pbVar7 <= param_1) {
    return;
  }
  do {
    bVar1 = *param_1;
    bVar5 = bVar1 & 0xc0;
    if (bVar5 == 0x40) {
      piVar6 = piVar6 + (bVar1 & 0x3f);
      *piVar6 = *piVar6 + (int)param_3;
LAB_827a4974:
      param_1 = param_1 + 1;
    }
    else if (bVar5 == 0x80) {
      pbVar2 = param_1 + 1;
      param_1 = param_1 + 2;
      piVar6 = piVar6 + (CONCAT11(bVar1,*pbVar2) & 0x3fff);
      *piVar6 = *piVar6 + (int)param_3;
    }
    else {
      if (bVar5 != 0xc0) goto LAB_827a4974;
      pbVar2 = param_1 + 1;
      pbVar3 = param_1 + 2;
      pbVar4 = param_1 + 3;
      param_1 = param_1 + 4;
      uStack_10 = CONCAT31(CONCAT21(CONCAT11(bVar1,*pbVar2),*pbVar3),*pbVar4);
      piVar6 = piVar6 + uStack_10;
      *piVar6 = *piVar6 + (int)param_3;
    }
    if (pbVar7 <= param_1) {
      return;
    }
  } while( true );
}

