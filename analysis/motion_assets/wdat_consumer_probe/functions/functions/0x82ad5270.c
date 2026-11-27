// rea decompile_all
// name: FUN_82ad5270
// address: 0x82ad5270
// body: available
// range: 0x82ad5270-0x82ad53fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ad5270(void)

{
  int iVar1;
  int iVar3;
  longlong lVar2;
  int *piVar4;
  int iVar5;
  int iVar6;
  
  FUN_82efc8fc();
  if (((((DAT_83577ba8 != 0) && (DAT_83577768 != 0)) && (DAT_8357776c != 0)) &&
      ((DAT_83574a08 != 0 && (iVar3 = func_0x82ef45b8(DAT_83577bac), iVar3 != 0)))) &&
     ((*(char *)(iVar3 + 0x29) != '\0' &&
      ((iVar1 = *(int *)(*(int *)(DAT_83574a08 + 0x17c) + 0x7248), iVar1 != 0 &&
       (lVar2 = func_0x82ef43f8(DAT_83577ba8,*(undefined4 *)(iVar3 + 4)), -1 < (int)lVar2)))))) {
    iVar6 = 0;
    piVar4 = (int *)func_0x82ef4398(DAT_83577ba8,lVar2);
    if (piVar4 != (int *)0x0) {
      do {
        if (*piVar4 != *(int *)(iVar3 + 4)) break;
        iVar5 = FUN_82ef1738(DAT_83577768,piVar4 + 4,iVar1);
        if ((((iVar5 != 0) && (*(int *)(iVar5 + 0x1c) != 0)) &&
            (*(char *)(piVar4 + 2) == *(char *)(iVar5 + 8))) &&
           (((*(char *)((int)piVar4 + 9) == *(char *)(iVar5 + 9) &&
             (*(char *)((int)piVar4 + 10) == *(char *)(iVar5 + 10))) &&
            ((*(char *)((int)piVar4 + 0xb) == *(char *)(iVar5 + 0xb) &&
             ((*(char *)(piVar4 + 3) == *(char *)(iVar5 + 0xc) &&
              (*(char *)((int)piVar4 + 0xd) == *(char *)(iVar5 + 0xd))))))))) {
          iVar6 = iVar6 + 1;
        }
        lVar2 = lVar2 + 1;
        piVar4 = (int *)func_0x82ef4398(DAT_83577ba8,lVar2);
      } while (piVar4 != (int *)0x0);
      if (iVar6 != 0) {
        return 1;
      }
    }
  }
  return 0;
}

