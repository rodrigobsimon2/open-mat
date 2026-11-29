// rea decompile_all
// name: FUN_827a4fd8
// address: 0x827a4fd8
// body: available
// range: 0x827a4fd8-0x827a50b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6c44eab37c2dee01acfce773da5ba586597ab25a888effc73941977a22fd4c18
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x827a50b4 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/yanm_refine_probe/seeds.tsv (sha256 9f111a933462ae1d92d8a7f59b428e9cab6ccd99a7f33b0364a199212393312a: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827a4fd8(undefined8 param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  ulonglong uVar4;
  
  iVar2 = FUN_82efc908();
  func_0x8324bda4(iVar2 + 100);
  *(undefined4 *)(iVar2 + 0x80) = 1;
  uVar3 = *(uint *)(param_2 + 0x1c);
  if ((1 << (uVar3 & 0x3f) & *(uint *)(iVar2 + 0x24)) != 0) {
    *(int *)(iVar2 + 0x88) = *(int *)(iVar2 + 0x88) + -1;
    uVar1 = *(uint *)((uVar3 + 10) * 4 + iVar2);
    uVar4 = (ulonglong)uVar1 + 8;
    *(undefined4 *)((int)((uVar4 + (uVar4 & 0x3fffffff) * 4 & 0xffffffff) << 2) + iVar2) =
         0xffffffff;
    *(undefined4 *)
     ((int)(((ulonglong)uVar1 + ((ulonglong)uVar1 & 0x3fffffff) * 4 & 0xffffffff) << 2) + iVar2 +
     0x90) = 0;
    uVar3 = *(uint *)(iVar2 + 0x24) & ~(1 << (uVar3 & 0x3f));
    *(uint *)(iVar2 + 0x24) = uVar3;
    if (((uVar3 == 0) && (*(int *)(iVar2 + 0x88) == 0)) && (*(int *)(iVar2 + 0x15c) != 0)) {
      func_0x823c2f98();
    }
    if (*(int *)(iVar2 + 0x158) != 0) {
      func_0x823c2f98();
    }
  }
  *(undefined4 *)(iVar2 + 0x80) = 0;
  func_0x8324bdb4(iVar2 + 100);
  FUN_82efc958();
  return;
}

