// rea decompile_all
// name: FUN_82239f80
// address: 0x82239f80
// body: available
// range: 0x82239f80-0x8223a00f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 26390b7d8dd9a22cea7402cc93b1ef1b020d398c544655c0aa0e814b02c704ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_comp_probe/seeds.tsv (sha256 12fedae8044153aade6f35872d2f828df4cb6543bfaf9b7a06df61013e78bb86: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82239f80(undefined8 param_1,undefined8 param_2,undefined8 param_3,code *param_4)

{
  undefined8 uVar1;
  int iVar2;
  double extraout_f1;
  double extraout_f1_00;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  
  FUN_82efc908();
  uVar1 = FUN_82efd1b8();
  dVar3 = 0.5;
  iVar2 = 0;
  dVar6 = 1.0;
  dVar4 = extraout_f1;
  dVar5 = dVar3;
  do {
    uVar1 = (*param_4)(dVar6,uVar1,param_2,param_3);
    if (extraout_f1_00 <= dVar4) {
      if (dVar4 <= extraout_f1_00) break;
      dVar5 = (double)(float)(dVar5 * dVar3);
      dVar6 = dVar5 + dVar6;
    }
    else {
      dVar6 = dVar6 - dVar5;
    }
    dVar6 = (double)(float)dVar6;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x14);
  FUN_82efd204(dVar6);
  return;
}

