// rea decompile_all
// name: FUN_82ef2d80
// address: 0x82ef2d80
// body: available
// range: 0x82ef2d80-0x82ef2e1b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ef2d80(int param_1,undefined8 param_2)

{
  int iVar2;
  ulonglong uVar1;
  
  if (((param_1 != 0) && (*(char *)(param_1 + 0x1c) == '\x01')) &&
     (iVar2 = FUN_82ef1738(DAT_83577768,param_1,param_2), iVar2 != 0)) {
    if ((*(char *)(iVar2 + 8) != '?') &&
       (uVar1 = FUN_82ef2aa8(DAT_8357776c,iVar2 + 8,1), (uVar1 & 0xffffffff) != 0)) {
      func_0x82ef0e48(param_1,uVar1);
    }
    *(int *)(iVar2 + 0x18) = param_1;
  }
  return;
}

