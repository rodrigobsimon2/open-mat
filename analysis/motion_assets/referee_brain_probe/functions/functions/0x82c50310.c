// rea decompile_all
// name: FUN_82c50310
// address: 0x82c50310
// body: available
// range: 0x82c50310-0x82c503cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1fad15869365f2b8afade26ed2202f9688443486c2303621e3c8da5a86a90038
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_brain_probe/seeds.tsv (sha256 480c2545935a63211de9ff8e92744455f773dbf84825e16df1373d80c178c738: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c50310(int param_1,undefined4 *param_2)

{
  int *piVar1;
  undefined8 uVar2;
  undefined4 *puVar3;
  undefined1 auStack_40 [16];
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  if (param_2[5] != 0) {
    uStack_2c = *param_2;
    uStack_28 = param_2[1];
    uStack_20 = 0;
    uStack_30 = 0;
    uStack_24 = 0x18280186;
    uStack_1c = 0;
    uVar2 = func_0x82757f60(0);
    puVar3 = (undefined4 *)func_0x8225f700(auStack_40,uVar2);
    *(undefined4 *)(param_1 + 0x20) = *puVar3;
    piVar1 = (int *)puVar3[1];
    *(int **)(param_1 + 0x24) = piVar1;
    (**(code **)(*piVar1 + 0x20))(piVar1,&uStack_30);
    *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(param_1 + 0x20);
    *(undefined4 *)(param_1 + 0x1c) = *(undefined4 *)(param_1 + 0x24);
  }
  return;
}

