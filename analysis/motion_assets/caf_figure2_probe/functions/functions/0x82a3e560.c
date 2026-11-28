// rea decompile_all
// name: FUN_82a3e560
// address: 0x82a3e560
// body: available
// range: 0x82a3e560-0x82a3e5db inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db54660a8314e2310d2b053f9677c92b4decc148b98c8cc9ebec204ae8f8f6b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure2_probe/seeds.tsv (sha256 403ae4075b606576f6a50cfed8066ec7901a894b0d4d4e7359f39cbb0342ea54: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82a3e560(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar4;
  undefined8 uVar3;
  undefined4 uVar5;
  
  iVar4 = func_0x828fa780();
  uVar3 = func_0x828fa7e8();
  uVar5 = FUN_827ea7a0(uVar3,*(undefined4 *)(param_1 + 0x218),*(uint *)(iVar4 + 4) >> 0xf & 7);
  *(undefined4 *)(param_1 + 0x21c) = uVar5;
  uVar1 = *(uint *)(iVar4 + 4);
  uVar2 = (*(int *)(param_1 + 0x218) + 0x1b) * 0x4000000;
  *(uint *)(iVar4 + 4) = uVar2 | uVar1 & 0x3ffffff;
  *(uint *)(iVar4 + 4) =
       (*(int *)(param_1 + 0x21c) + 0x79) * 0x40000 & 0x3fc0000U | uVar2 | uVar1 & 0x3ffff;
  func_0x82a3e2c8(param_1);
  return;
}

