// rea decompile_all
// name: FUN_827dfa00
// address: 0x827dfa00
// body: available
// range: 0x827dfa00-0x827dfafb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db54660a8314e2310d2b053f9677c92b4decc148b98c8cc9ebec204ae8f8f6b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure2_probe/seeds.tsv (sha256 403ae4075b606576f6a50cfed8066ec7901a894b0d4d4e7359f39cbb0342ea54: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827dfa00(undefined8 param_1,int param_2)

{
  undefined4 uVar1;
  int iVar4;
  longlong lVar2;
  int iVar5;
  ulonglong uVar3;
  undefined8 uVar6;
  undefined1 auStack_70 [32];
  undefined1 auStack_50 [80];
  
  iVar4 = FUN_82efc908();
  if (*(int *)(iVar4 + 0xa1740) == 0) {
    lVar2 = func_0x8275d860(0xffffffffffffffff);
    FUN_82efcac0(iVar4 + 0xa1350,lVar2 + 0x20,0x3f0);
    if (param_2 == 0) {
      uVar6 = 0xffffffff820f2288;
    }
    else {
      uVar6 = 0xffffffff820121f4;
    }
    func_0x827a0878(auStack_70,0x20,uVar6);
    uVar1 = uRam835749c4;
    iVar5 = func_0x8224a5b8(uRam835749c4,auStack_70,auStack_50);
    if ((iVar5 != 0) && (iVar5 = func_0x8224c598(uVar1,auStack_50,0), iVar5 != 0)) {
      uVar3 = func_0x82249e18();
      if (((uVar3 & 0xffffffff) != 0) && (0 < *(int *)(iVar5 + 0x10))) {
        lVar2 = func_0x8275d860(0xffffffffffffffff);
        FUN_82efcac0(lVar2 + 0x20,uVar3,0x3f0);
        *(int *)(iVar4 + 0xa1740) = 1;
      }
      func_0x8224bc88(uRam835749c4,iVar5);
    }
  }
  return;
}

