// rea decompile_all
// name: FUN_828d66f8
// address: 0x828d66f8
// body: available
// range: 0x828d66f8-0x828d67e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_828d66f8(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  int iVar2;
  undefined1 auStack_60 [8];
  undefined4 uStack_58;
  undefined4 uStack_50;
  undefined1 auStack_40 [64];
  
  iVar1 = FUN_82efc90c();
  if (*(int *)(iVar1 + 4) != 0) {
    func_0x828a0318(auStack_40,2);
    iVar2 = func_0x828a04d8(auStack_40,param_2,param_3,0x10);
    if (iVar2 != 0) {
      func_0x8286c408(auStack_60,2);
      iVar2 = func_0x8286cb90(auStack_60,*(undefined4 *)(iVar1 + 0x14));
      if (((iVar2 != 0) &&
          (iVar2 = func_0x8286cb90(auStack_60,*(undefined4 *)(iVar1 + 0x10)), iVar2 != 0)) &&
         (iVar2 = func_0x828a0608(auStack_40,auStack_60), iVar2 != 0)) {
        iVar1 = func_0x823cab70(iVar1 + 8,uStack_58,uStack_50,0,4);
        if (iVar1 == 0) {
          func_0x8286ddd0(auStack_60);
          func_0x828a0348(auStack_40);
          return 1;
        }
      }
      func_0x8286ddd0(auStack_60);
    }
    func_0x828a0348(auStack_40);
  }
  return 0;
}

