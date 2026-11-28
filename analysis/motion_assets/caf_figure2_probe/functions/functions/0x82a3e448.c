// rea decompile_all
// name: FUN_82a3e448
// address: 0x82a3e448
// body: available
// range: 0x82a3e448-0x82a3e55b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db54660a8314e2310d2b053f9677c92b4decc148b98c8cc9ebec204ae8f8f6b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82a3e558 to 0x82efc95c FUN_82efc95c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure2_probe/seeds.tsv (sha256 403ae4075b606576f6a50cfed8066ec7901a894b0d4d4e7359f39cbb0342ea54: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82a3e448(void)

{
  uint uVar1;
  int iVar4;
  int iVar5;
  undefined8 uVar2;
  longlong lVar3;
  int iVar6;
  
  iVar4 = FUN_82efc90c();
  iVar5 = entry(DAT_833e0418);
  iVar5 = *(int *)(iVar5 + 0xe8);
  *(undefined1 *)(iVar4 + 0x1e4) = *(undefined1 *)(iVar5 + 0x177);
  *(undefined1 *)(iVar4 + 0x1e5) = *(undefined1 *)(iVar5 + 0x178);
  iVar5 = func_0x828fa780();
  *(uint *)(iVar4 + 0x1f0) = *(uint *)(iVar5 + 4) >> 0x1a;
  iVar6 = 100 - (uint)*(byte *)(iVar4 + 0x1e5);
  *(uint *)(iVar4 + 500) = *(uint *)(iVar5 + 4) >> 0x12 & 0xff;
  uVar1 = (uint)((float)*(byte *)(iVar4 + 0x1e4) * 0.4);
  *(uint *)(iVar4 + 0x22c) = uVar1;
  if (iVar6 < 0) {
    iVar6 = *(byte *)(iVar4 + 0x1e5) - 100;
  }
  *(int *)(iVar4 + 0x230) = (int)((float)(longlong)iVar6 * 0.4);
  uVar2 = func_0x82921780(iVar4,0);
  uVar2 = func_0x82921030(uVar2,1);
  func_0x82926d10(uVar2,(ulonglong)(uint)(int)((float)(longlong)iVar6 * 0.4) * 0x29 +
                        (ulonglong)uVar1,1);
  lVar3 = func_0x82a3e028(iVar4);
  uVar1 = *(uint *)(iVar4 + 0x220);
  uVar2 = func_0x82921780(iVar4,0);
  uVar2 = func_0x82921030(uVar2,0);
  func_0x82926d10(uVar2,(ulonglong)uVar1 - lVar3,1);
  FUN_82efc95c();
  return;
}

