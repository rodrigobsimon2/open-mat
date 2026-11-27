// rea decompile_all
// name: FUN_82e94378
// address: 0x82e94378
// body: available
// range: 0x82e94378-0x82e9445b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ccf8853d90cae5ebd958ffe6c3463930b1e15c02fff87796222b68db1cc9680
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_gesture_probe/seeds.tsv (sha256 dbd0ce61646c9d40f719b9bc303ca92ea289161b9161aad27ac56e4ec6bb279e: 34 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 33 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82e94378(undefined8 param_1,int param_2)

{
  int iVar1;
  undefined8 uVar2;
  undefined1 auStack_70 [88];
  
  FUN_82efcac0(param_1,(ulonglong)*(uint *)(*(int *)(param_2 + 0x5c) + 0x6ee4) + 0x330,0x50);
  iVar1 = *(int *)(*(int *)(param_2 + 0x5c) + 0x76a8);
  if (iVar1 - 1U < 5) {
    if (iVar1 == 2) {
      func_0x82cb66d8();
      iVar1 = func_0x82cb7468(*(undefined4 *)(param_2 + 0x5c));
      if (iVar1 == 0) {
        uVar2 = 0x7a231;
      }
      else {
        uVar2 = 0x7a232;
      }
    }
    else if (iVar1 == 3) {
      func_0x82cb66d8();
      uVar2 = 0x7a230;
    }
    else {
      if (iVar1 == 4) {
        return param_1;
      }
      if (iVar1 == 1) {
        func_0x82cb66d8();
        uVar2 = 0x7a22f;
      }
      else {
        func_0x82cbe808(*(int *)(param_2 + 0x5c),1);
        uVar2 = 0x7a236;
      }
    }
    func_0x82b7fe00(auStack_70,param_1,uVar2);
  }
  return param_1;
}

