// rea decompile_all
// name: FUN_82c4f188
// address: 0x82c4f188
// body: available
// range: 0x82c4f188-0x82c4f253 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c4f188(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  int iVar3;
  int *piVar4;
  undefined8 uVar2;
  int *piVar5;
  longlong lVar6;
  
  iVar3 = FUN_82efc90c();
  if ((*(int *)(iVar3 + 0x4c) == 0) && ((param_2 & 0xffffffff) != 0)) {
    piVar4 = (int *)func_0x82220188(0x34);
    if (piVar4 == (int *)0x0) {
      piVar4 = (int *)0x0;
    }
    else {
      piVar4[1] = 0;
      piVar4[2] = 0;
      piVar5 = piVar4 + 5;
      *piVar4 = (int)&DAT_8213a634;
      piVar4[3] = 0;
      piVar4[4] = 0;
      piVar4[5] = 0;
      lVar6 = 6;
      do {
        piVar5 = piVar5 + 1;
        *piVar5 = 0;
        lVar6 = lVar6 + -1;
      } while (lVar6 != 0);
      piVar4[0xc] = 0;
    }
    *(int **)(iVar3 + 0x4c) = piVar4;
    iVar1 = *piVar4;
    uVar2 = FUN_827a4b28(param_2,0,0,0);
    (**(code **)(iVar1 + 4))(*(undefined4 *)(iVar3 + 0x4c),uVar2);
    if (*(int *)(iVar3 + 0x1c) != 0) {
      func_0x82c68950(*(int *)(iVar3 + 0x1c),*(undefined4 *)(iVar3 + 0x4c));
    }
  }
  return;
}

