// rea decompile_all
// name: FUN_829068f8
// address: 0x829068f8
// body: available
// range: 0x829068f8-0x8290699f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 348a6032771226ab2a14750f881bd65a2957158612cf2cb72544f52cc26b3b5e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/alist_flow_probe/seeds.tsv (sha256 14a7f77e8be22b4f3d89b4314e8f36ef29364f87b4cccd11c545abf96329da17: 15 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 14 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_829068f8(void)

{
  undefined8 uVar1;
  int iVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  
  uVar1 = FUN_82efc904();
  lVar5 = 0;
  iVar2 = *(int *)(DAT_8357498c + 4);
  if (0 < iVar2) {
    lVar4 = 0;
    do {
      if ((((*(uint *)(DAT_8357498c + 8) == 0) || (iVar2 == 0)) || ((int)lVar5 < 0)) ||
         (iVar2 <= (int)lVar5)) {
        lVar3 = 0;
      }
      else {
        lVar3 = lVar4 + (ulonglong)*(uint *)(DAT_8357498c + 8);
      }
      iVar2 = func_0x827a0308(uVar1,lVar3,4);
      if (iVar2 == 0) {
        return lVar5;
      }
      lVar5 = lVar5 + 1;
      lVar4 = lVar4 + 8;
      iVar2 = *(int *)(DAT_8357498c + 4);
    } while ((int)lVar5 < iVar2);
  }
  return -1;
}

