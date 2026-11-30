// rea decompile_all
// name: FUN_82cf3c08
// address: 0x82cf3c08
// body: available
// range: 0x82cf3c08-0x82cf3cef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cf3c08(undefined8 param_1,int param_2)

{
  undefined8 uVar1;
  int iVar2;
  undefined1 auStack_60 [4];
  int iStack_5c;
  
  func_0x82d86578(auStack_60,*(undefined4 *)(param_2 + 0x552c),param_2,0xffffffff82143db0);
  if (iStack_5c == 3) {
    uVar1 = func_0x82b9c7e8(param_2,auStack_60);
    iVar2 = func_0x82b97330(param_2,uVar1);
  }
  else {
    uVar1 = func_0x82b994e8();
    iVar2 = func_0x82b99578(param_2,uVar1);
  }
  if (((iVar2 != 0) && (*(short *)(iVar2 + 6) == 0x451)) &&
     (fRam8333b9c4 <= *(float *)(param_2 + 0xf20) / *(float *)(param_2 + 0xf1c))) {
    if ((DAT_83574a08 == 0) || (uVar1 = 0, *(int *)(DAT_83574a08 + 0x3d10) == -1)) {
      uVar1 = 1;
    }
    return uVar1;
  }
  return 0;
}

