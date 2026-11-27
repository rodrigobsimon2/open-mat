// rea decompile_all
// name: FUN_82d55d30
// address: 0x82d55d30
// body: available
// range: 0x82d55d30-0x82d55e13 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82d55d30(int param_1,short *param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  if (((*(int *)(param_2 + 4) == 0) || (*(int *)(*(int *)(param_1 + 4) + 0x10) == (int)*param_2)) &&
     (*(int *)((*(int *)(DAT_8344ac84 + 0x43938) + 0x6b) * 4 + DAT_8344ac84) == 0)) {
    return 0.0;
  }
  iVar2 = func_0x82be03b8(0,*(undefined4 *)(DAT_8344ac84 + 0x4393c),*param_2);
  uVar1 = (uint)((float)(longlong)*(int *)(iVar2 + 0x2d8) * *(float *)(iVar2 + 0x2e4));
  uVar3 = func_0x827a87d0();
  trapWord(6,(ulonglong)uVar1,0);
  return (double)(uVar3 - (uVar3 / uVar1) * uVar1);
}

