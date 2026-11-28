// rea decompile_all
// name: FUN_827e4228
// address: 0x827e4228
// body: available
// range: 0x827e4228-0x827e42e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2021ddcb1ba7334a4c95735a2102f992ea40bd6731985c4c3614df5c415f1971
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_parts_probe/seeds.tsv (sha256 bdf4c5a01afd0f0fc05821bc23537849a0aa81536a01066a1cfdb736fe8d7a76: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827e4228(void)

{
  int iVar4;
  undefined8 uVar1;
  longlong lVar2;
  undefined8 uVar3;
  undefined4 uVar5;
  undefined1 auStack_a0 [160];
  
  iVar4 = FUN_82efc90c();
  if (*(int *)(iVar4 + 0xb0) == 0) {
    *(undefined4 *)(iVar4 + 0x104) = 0;
  }
  else {
    uVar1 = func_0x8279c6c8();
    func_0x8279d358(0x1b);
    func_0x827a0878(auStack_a0,0x80,0xffffffff820f271c,*(undefined4 *)(iVar4 + 0xbc),
                    *(undefined4 *)(iVar4 + 0xbc));
    lVar2 = func_0x827a1dd0(auStack_a0,8);
    uVar3 = func_0x827a9df0(lVar2 + 0x7ffU & 0xfffff800);
    *(int *)(iVar4 + 0xb8) = (int)uVar3;
    uVar5 = func_0x827a1e50(auStack_a0,0,lVar2,uVar3,8,0xffffffffffffffff,0);
    *(undefined4 *)(iVar4 + 0xb4) = uVar5;
    *(undefined4 *)(iVar4 + 0x104) = 9;
    func_0x8279d358(uVar1);
  }
  func_0x827e3a98(iVar4);
  func_0x827ee530(*(undefined4 *)(iVar4 + 0x108));
  return;
}

