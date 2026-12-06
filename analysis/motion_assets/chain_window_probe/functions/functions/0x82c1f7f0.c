// rea decompile_all
// name: FUN_82c1f7f0
// address: 0x82c1f7f0
// body: available
// range: 0x82c1f7f0-0x82c1f89f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c1f7f0(undefined8 param_1,ulonglong param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  uint uVar6;
  undefined4 *puVar7;
  
  iVar2 = FUN_82efc90c();
  if ((param_2 & 0xffffffff) != 0) {
    uVar4 = (ulonglong)*(byte *)param_2;
    uVar5 = uVar4 - 0x73;
    if ((uVar5 & 0xffffffff) < 4) {
      bVar1 = (int)uVar5 != 0;
      if ((uVar4 == 0x74 && bVar1) || ((uVar5 != 2 || !bVar1 && (!bVar1)))) {
        uVar6 = *(int *)(iVar2 + 0x4c) == 0 ^ 1;
      }
      else {
        uVar6 = (uint)(*(int *)(iVar2 + 0x4c) == 0);
      }
      iVar3 = FUN_82c1f5c0(iVar2,uVar6 + 1);
      if (iVar3 != 0) {
        puVar7 = (undefined4 *)((uVar6 + 0x1a4) * 8 + iVar2);
        *puVar7 = 0xffffffff;
        puVar7[1] = 0;
        *puVar7 = *(undefined4 *)((byte *)param_2 + 4);
        *(undefined4 *)((uVar6 + 1) * 8 + iVar2 + 0xd1c) = 1;
      }
    }
  }
  return;
}

