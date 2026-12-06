// rea decompile_all
// name: FUN_82c969e0
// address: 0x82c969e0
// body: available
// range: 0x82c969e0-0x82c96b43 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c969e0(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  
  iVar3 = FUN_82efc908();
  DAT_8357492c = *(undefined4 *)(iVar3 + 0xc);
  func_0x8225f3c0(iVar3 + 0xd8);
  func_0x8225f3c0(iVar3 + 0xe0);
  func_0x8225f3c0(iVar3 + 0x118);
  puVar1 = *(undefined4 **)(iVar3 + 0xc4);
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  iVar2 = *(int *)(iVar3 + 0xb4);
  *(undefined4 *)(iVar3 + 0xc4) = 0;
  if (iVar2 != 0) {
    func_0x82e67f40(iVar2);
    func_0x8279dfd0(iVar2,1);
  }
  iVar2 = *(int *)(iVar3 + 0xb8);
  *(undefined4 *)(iVar3 + 0xb4) = 0;
  if (iVar2 != 0) {
    func_0x82e679f8(iVar2);
    func_0x8279dfd0(iVar2,1);
  }
  *(undefined4 *)(iVar3 + 0xb8) = 0;
  if (*(int *)(iVar3 + 0xcc) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0xcc),1);
  }
  uVar4 = (ulonglong)*(uint *)(iVar3 + 0xd0);
  *(undefined4 *)(iVar3 + 0xcc) = 0;
  if (uVar4 != 0) {
    func_0x828d5820(uVar4 + 0x2064);
    func_0x8279dfd0(uVar4,1);
  }
  *(undefined4 *)(iVar3 + 0xd0) = 0;
  if (*(int *)(iVar3 + 0xd4) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0xd4),1);
  }
  *(undefined4 *)(iVar3 + 0xd4) = 0;
  if (*(int *)(iVar3 + 0x134) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0x134),0);
  }
  *(undefined4 *)(iVar3 + 0x134) = 0;
  iVar2 = DAT_83450208;
  if (DAT_83450208 != 0) {
    func_0x82c96d88(DAT_83450208);
    func_0x8279dfd0(iVar2,1);
    DAT_83450208 = 0;
  }
  DAT_8333a0dc = 1;
  func_0x82ce1aa0(iVar3 + 0xf4);
  return;
}

