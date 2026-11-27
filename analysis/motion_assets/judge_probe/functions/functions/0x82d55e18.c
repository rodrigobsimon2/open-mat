// rea decompile_all
// name: FUN_82d55e18
// address: 0x82d55e18
// body: available
// range: 0x82d55e18-0x82d55eef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82d55e18(undefined4 *param_1,int param_2)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int *piVar3;
  undefined4 local_20;
  
  local_20 = CONCAT22(0xffff,CONCAT11(10,(undefined1)local_20));
  uVar1 = 0;
  piVar3 = (int *)(*(int *)(*(int *)(param_2 + 0x20) + 8) + *(int *)(param_2 + 0x10) * 0x10);
  if (*piVar3 == piVar3[1]) {
    param_1[1] = 1;
    *param_1 = local_20;
  }
  else {
    if (*(int **)(param_2 + 0x18) != (int *)0x0) {
      (**(code **)(**(int **)(param_2 + 0x18) + 4))(param_1);
      return param_1;
    }
    puVar2 = (undefined4 *)*piVar3;
    if ((piVar3[1] - (int)puVar2) / 0xc == 0) {
      func_0x823cae30(0xffffffff8213303c);
    }
    *param_1 = *puVar2;
    param_1[1] = puVar2[1];
    uVar1 = puVar2[2];
  }
  param_1[2] = uVar1;
  return param_1;
}

