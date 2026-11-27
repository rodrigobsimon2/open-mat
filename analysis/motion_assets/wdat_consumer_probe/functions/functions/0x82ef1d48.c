// rea decompile_all
// name: FUN_82ef1d48
// address: 0x82ef1d48
// body: available
// range: 0x82ef1d48-0x82ef1dcb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82ef1d48(uint *param_1,ulonglong param_2)

{
  int iVar1;
  int iVar2;
  ulonglong uVar3;
  longlong lVar4;
  longlong lVar5;
  
  param_1 = (uint *)*param_1;
  uVar3 = (ulonglong)*param_1 + ZEXT48(param_1);
  iVar1 = *(int *)(*param_1 + (int)param_1);
  do {
    iVar2 = (int)uVar3;
    if (iVar1 != 1) {
      return -(ulonglong)(*(uint *)(iVar2 + 4) == param_2) & uVar3;
    }
    lVar5 = (ulonglong)*(uint *)(iVar2 + 4) - 1;
    if (0 < lVar5) {
      lVar4 = ((ulonglong)*(uint *)(iVar2 + 4) + 6 & 0x3fffffff) * 4 + uVar3;
      do {
        if (*(uint *)lVar4 <= (uint)param_2) goto LAB_82ef1d94;
        lVar5 = lVar5 + -1;
        lVar4 = lVar4 + -4;
      } while (0 < lVar5);
    }
    lVar5 = 0;
LAB_82ef1d94:
    lVar5 = (ulonglong)*(uint *)((int)((lVar5 + 2U & 0xffffffff) << 2) + iVar2) + ZEXT48(param_1);
    uVar3 = lVar5 + 8;
    iVar1 = *(int *)((int)lVar5 + 8);
  } while( true );
}

