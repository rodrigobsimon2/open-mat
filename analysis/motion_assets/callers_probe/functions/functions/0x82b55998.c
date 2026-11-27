// rea decompile_all
// name: FUN_82b55998
// address: 0x82b55998
// body: available
// range: 0x82b55998-0x82b55ab3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b55998(int param_1,uint param_2,int param_3)

{
  ulonglong uVar1;
  undefined8 uVar2;
  int *piVar3;
  undefined1 auStack_30 [32];
  
  if ((((DAT_8333a230 != 0) || (param_2 != 0)) && (-1 < (int)param_2)) &&
     (((int)param_2 < 3 && (-1 < param_3)))) {
    piVar3 = DAT_835749b4;
    if (*(int **)(param_1 + 0x1a0) != (int *)0x0) {
      piVar3 = *(int **)(param_1 + 0x1a0);
    }
    if (piVar3 != (int *)0x0) {
      if (param_2 == 0) {
        uVar2 = 0xffffffff821342e0;
      }
      else if (param_2 == 1) {
        uVar2 = 0xffffffff821342f0;
      }
      else {
        if (2 < param_2) {
          return 0;
        }
        uVar2 = 0xffffffff82134300;
      }
      FUN_82efe788(auStack_30,uVar2);
      uVar2 = (**(code **)(*piVar3 + 0xc))(piVar3,auStack_30);
      if (((int)uVar2 != -1) &&
         (uVar1 = (**(code **)(*piVar3 + 0x14))(piVar3,uVar2), (uVar1 & 0xffffffff) != 0)) {
        uVar2 = FUN_827a4b28(uVar1,0,0,0);
        return uVar2;
      }
    }
  }
  return 0;
}

