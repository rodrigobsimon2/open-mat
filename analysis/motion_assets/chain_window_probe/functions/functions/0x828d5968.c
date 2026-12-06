// rea decompile_all
// name: FUN_828d5968
// address: 0x828d5968
// body: available
// range: 0x828d5968-0x828d5a27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_828d5968(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  undefined8 uVar2;
  short *psVar3;
  undefined4 *puVar4;
  int aiStack_30 [12];
  
  uVar2 = FUN_82efc90c();
  psVar3 = (short *)func_0x828930d8(param_2 + 8);
  iVar1 = iRam83324770;
  do {
    puVar4 = (undefined4 *)0x0;
    if (iVar1 == 0) break;
    puVar4 = *(undefined4 **)(iVar1 + 4);
    iVar1 = *(int *)(iVar1 + 8);
  } while (*(short *)(puVar4 + 1) != *psVar3);
  if (puVar4 == (undefined4 *)0x0) {
    puVar4 = (undefined4 *)FUN_828d58e0(uVar2,param_2);
  }
  iVar1 = puVar4[3];
  while( true ) {
    if (iVar1 == 0) {
      aiStack_30[0] = (int)param_2;
      func_0x8289ef58(puVar4 + 2,aiStack_30);
      *(undefined4 *)((int)param_2 + 4) = *puVar4;
      return;
    }
    if ((ulonglong)*(uint *)(iVar1 + 4) == (param_2 & 0xffffffff)) break;
    iVar1 = *(int *)(iVar1 + 8);
  }
  return;
}

