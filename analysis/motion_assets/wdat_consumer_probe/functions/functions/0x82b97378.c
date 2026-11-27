// rea decompile_all
// name: FUN_82b97378
// address: 0x82b97378
// body: available
// range: 0x82b97378-0x82b97443 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b97378(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar2;
  int iVar3;
  ulonglong uVar1;
  
  FUN_82efc90c();
  iVar2 = FUN_82ef1738(DAT_83577768);
  if (iVar2 != 0) {
    if (*(int *)(iVar2 + 0x18) == 0) {
      iVar3 = func_0x827a0308(iVar2,0xffffffff8213515c,3);
      if ((iVar3 == 0) && (iVar3 = FUN_82ef2aa8(DAT_8357776c,param_3,0), iVar3 != 0)) {
        *(int *)(iVar2 + 0x1c) = iVar3;
        return 1;
      }
    }
    else {
      uVar1 = FUN_82ef2aa8(DAT_8357776c,param_3,0);
      if ((uVar1 & 0xffffffff) != 0) {
        func_0x82ef15b0(iVar2,param_3,uVar1,param_4);
        return 1;
      }
    }
  }
  return 0;
}

