// rea decompile_all
// name: FUN_82bf3af8
// address: 0x82bf3af8
// body: available
// range: 0x82bf3af8-0x82bf3b7b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bf3af8(int param_1,int param_2,undefined1 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  
  piVar4 = (int *)(&DAT_82136f10 + param_2 * 0x10);
  iVar3 = 0;
  do {
    iVar1 = *piVar4;
    if (iVar1 == -1) {
      return;
    }
    iVar5 = 0;
    do {
      iVar2 = *(int *)(&DAT_83334040 + (iVar1 * 5 + iVar5) * 4);
      if (iVar2 == -1) break;
      *(undefined1 *)(iVar2 + param_1) = param_3;
      iVar5 = iVar5 + 1;
      *(undefined4 *)((iVar2 + 7) * 4 + param_1) = 0;
    } while (iVar5 < 5);
    iVar3 = iVar3 + 1;
    piVar4 = piVar4 + 1;
    if (3 < iVar3) {
      return;
    }
  } while( true );
}

