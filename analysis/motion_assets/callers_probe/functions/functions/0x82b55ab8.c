// rea decompile_all
// name: FUN_82b55ab8
// address: 0x82b55ab8
// body: available
// range: 0x82b55ab8-0x82b55b7f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b55ab8(int param_1,undefined8 param_2)

{
  undefined8 uVar1;
  ulonglong uVar2;
  int *piVar3;
  undefined1 auStack_30 [32];
  
  if (-1 < (int)param_2) {
    piVar3 = DAT_835749b8;
    if (*(int **)(param_1 + 0x19c) != (int *)0x0) {
      piVar3 = *(int **)(param_1 + 0x19c);
    }
    if (piVar3 != (int *)0x0) {
      FUN_82efe788(auStack_30,0xffffffff82134310,param_2);
      uVar1 = (**(code **)(*piVar3 + 0xc))(piVar3,auStack_30);
      if (((int)uVar1 != -1) &&
         (uVar2 = (**(code **)(*piVar3 + 0x14))(piVar3,uVar1), (uVar2 & 0xffffffff) != 0)) {
        uVar1 = FUN_827a4b28(uVar2,0,0,0);
        return uVar1;
      }
    }
  }
  return 0;
}

