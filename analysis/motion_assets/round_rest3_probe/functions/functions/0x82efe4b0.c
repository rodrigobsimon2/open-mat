// rea decompile_all
// name: FUN_82efe4b0
// address: 0x82efe4b0
// body: available
// range: 0x82efe4b0-0x82efe5af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82efe4b0(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  undefined1 *puVar2;
  undefined4 *puVar3;
  undefined8 uVar1;
  ulonglong uVar4;
  undefined1 *puStack_50;
  uint uStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  
  puVar2 = (undefined1 *)FUN_82efc908();
  puStack_50 = (undefined1 *)0x0;
  FUN_82efca20(&uStack_4c,0,0x1c);
  if (((param_3 & 0xffffffff) == 0) ||
     (((param_2 & 0xffffffff) != 0 && (puVar2 == (undefined1 *)0x0)))) {
    puVar3 = (undefined4 *)func_0x82f03c60();
    *puVar3 = 0x16;
    FUN_82efe360();
    uVar1 = 0xffffffffffffffff;
  }
  else {
    uStack_4c = 0x7fffffff;
    if ((param_2 & 0xffffffff) < 0x80000000) {
      uStack_4c = (uint)param_2;
    }
    uStack_44 = 0x42;
    puStack_50 = puVar2;
    puStack_48 = puVar2;
    uVar1 = func_0x82f084d0(&puStack_50,param_3,0,&stack0x00000028);
    if (puVar2 != (undefined1 *)0x0) {
      uVar4 = (ulonglong)uStack_4c;
      uStack_4c = (uint)(uVar4 - 1);
      if ((longlong)(uVar4 - 1) < 0) {
        func_0x82f08228(0,&puStack_50);
      }
      else {
        *puStack_50 = 0;
      }
    }
  }
  return uVar1;
}

