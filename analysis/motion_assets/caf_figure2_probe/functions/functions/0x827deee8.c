// rea decompile_all
// name: FUN_827deee8
// address: 0x827deee8
// body: available
// range: 0x827deee8-0x827df023 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db54660a8314e2310d2b053f9677c92b4decc148b98c8cc9ebec204ae8f8f6b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure2_probe/seeds.tsv (sha256 403ae4075b606576f6a50cfed8066ec7901a894b0d4d4e7359f39cbb0342ea54: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827deee8(undefined8 param_1,undefined2 param_2)

{
  int iVar3;
  undefined8 uVar1;
  ulonglong uVar2;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined1 auStack_f0 [32];
  undefined1 auStack_d0 [32];
  undefined1 auStack_b0 [176];
  
  iVar3 = FUN_82efc904();
  func_0x827a0878(auStack_b0,0x80,0xffffffff820f2214,param_2);
  uVar5 = 0;
  uVar4 = 0;
  uVar1 = func_0x82b29548(uRam8344a8a8,*(undefined4 *)(iVar3 + 0x2ed1c));
  func_0x827a8198(auStack_d0,uVar1,0);
  uVar1 = func_0x827a7cd8(auStack_d0,0xffffffff820f2204);
  uVar1 = func_0x827a7e90(auStack_d0,uVar1);
  func_0x827a8198(auStack_f0,uVar1,0);
  uVar1 = func_0x827a7cd8(auStack_f0,auStack_b0);
  if ((int)uVar1 != -1) {
    uVar5 = func_0x827a7e90(auStack_f0,uVar1);
    uVar4 = func_0x827a7b78(auStack_f0,uVar1);
  }
  func_0x827a8250(auStack_f0);
  func_0x827a8250(auStack_d0);
  if ((int)uVar1 != -1) {
    uVar1 = func_0x8279c6c8();
    func_0x8279d358(0x15);
    uVar2 = func_0x827a2848(uVar5,uVar4,0x10);
    FUN_82efcac0(*(undefined4 *)(iVar3 + 0x2f284),uVar2,*(undefined4 *)(iVar3 + 0x2f288));
    if ((uVar2 & 0xffffffff) != 0) {
      func_0x8279dfd0(uVar2,0);
    }
    func_0x8279d358(uVar1);
  }
  return;
}

