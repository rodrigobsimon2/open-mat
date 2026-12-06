// rea decompile_all
// name: FUN_82c1f6a8
// address: 0x82c1f6a8
// body: available
// range: 0x82c1f6a8-0x82c1f7ef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c1f6a8(undefined8 param_1,ulonglong param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  
  iVar4 = FUN_82efc900();
  if ((param_2 & 0xffffffff) == 0) {
    return;
  }
  iVar3 = (int)param_2;
  uVar1 = *(uint *)(iVar3 + 4);
  if (3 < uVar1) {
    return;
  }
  if (uVar1 == 1) {
    uVar7 = *(int *)(iVar4 + 0x4c) == 0 ^ 1;
  }
  else {
    if ((uVar1 == 2) || (uVar1 != 0)) {
      uVar7 = 0;
      goto LAB_82c1f700;
    }
    uVar7 = (uint)(*(int *)(iVar4 + 0x4c) == 0);
  }
  uVar7 = uVar7 + 1;
  if (2 < uVar7) {
    return;
  }
LAB_82c1f700:
  uVar6 = 0xffffffffU - ((int)*(uint *)(iVar3 + 0xc) >> 0x1f) & *(uint *)(iVar3 + 0xc);
  iVar5 = FUN_82c1f5c0(iVar4,uVar7);
  if (iVar5 != 0) {
    iVar5 = uVar7 * 0xc + iVar4;
    *(undefined4 *)(iVar5 + 0xcf4) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0xcf8) = 0;
    *(undefined4 *)(iVar5 + 0xcfc) = 0;
    if (uVar7 == 0) {
      iVar4 = *(int *)(*(int *)(iVar4 + 0x20) + 0x130);
      func_0x82b57a10((double)(longlong)(int)uVar6,*(undefined4 *)(iVar4 + 0x78c),0,
                      *(undefined4 *)(iVar3 + 8));
      func_0x82bf3c48(*(undefined4 *)(*(int *)(iVar4 + 0x78c) + 0xf8),0xfffffffffffffffd);
    }
    else {
      uVar2 = *(undefined4 *)(iVar3 + 8);
      *(uint *)(iVar5 + 0xcf8) = (uint)(uVar1 == 3);
      *(undefined4 *)(iVar5 + 0xcf4) = uVar2;
      *(uint *)((uVar7 + 0x115) * 0xc + iVar4) = uVar6;
    }
  }
  return;
}

