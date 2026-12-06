// rea decompile_all
// name: FUN_82c1f5c0
// address: 0x82c1f5c0
// body: available
// range: 0x82c1f5c0-0x82c1f6a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c1f5c0(int param_1,longlong param_2)

{
  undefined8 uVar1;
  int iVar2;
  int iVar3;
  
  if (((int)param_2 == 2) || ((int)param_2 == 1)) {
    if (*(int *)(param_1 + 0x20) != 0) {
      iVar3 = *(int *)(*(int *)(param_1 + 0x20) + 0x130);
      if (((iVar3 != 0) &&
          ((*(int *)(iVar3 + 0x6f30) == 0 ||
           (iVar2 = func_0x82e306b8(*(int *)(iVar3 + 0x6f30),
                                    (param_2 + -2) - (param_2 + -3 + (ulonglong)(param_2 + -2 == 0))
                                   ), iVar2 == 0)))) &&
         (((*(int *)(iVar3 + 0xef0) == 0 && (*(int *)(iVar3 + 0xef8) == 0)) ||
          (((*(int *)(iVar3 + 0xbb4) == 0 ||
            (iVar2 = func_0x82be1ab8(*(int *)(iVar3 + 0xbb4),0), iVar2 != 3)) ||
           ((iVar3 = func_0x822c1278(iVar3,param_1 + 0x330), iVar3 != 0 &&
            ((*(short *)(iVar3 + 8) == 0x526 || (*(short *)(iVar3 + 6) == 0x131))))))))))
      goto LAB_82c1f68c;
    }
    uVar1 = 0;
  }
  else {
LAB_82c1f68c:
    uVar1 = 1;
  }
  return uVar1;
}

