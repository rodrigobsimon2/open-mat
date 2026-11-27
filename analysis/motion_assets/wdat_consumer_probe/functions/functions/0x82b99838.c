// rea decompile_all
// name: FUN_82b99838
// address: 0x82b99838
// body: available
// range: 0x82b99838-0x82b998f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b99838(undefined8 param_1,longlong param_2)

{
  undefined8 uVar1;
  char cVar3;
  int iVar2;
  int iVar4;
  longlong lVar5;
  undefined7 local_40;
  char cStack_39;
  
  uVar1 = FUN_82efc900();
  cVar3 = func_0x82ee73a0();
  iVar4 = 0;
  if (0 < *(int *)param_2) {
    lVar5 = param_2 + 0xc;
    do {
      if ((((*(char *)lVar5 != '?') && (iVar2 = FUN_82ef2aa8(DAT_8357776c,lVar5,0), iVar2 != 0)) &&
          ((*(int *)(iVar2 + 8) == 1 || (*(int *)(iVar2 + 8) == 2)))) &&
         ((*(uint *)(iVar2 + 0x20) & 1) != 0)) {
        _local_40 = CONCAT71((int7)((ulonglong)*(undefined8 *)(char *)lVar5 >> 8),cVar3 + '0');
        FUN_82b97378(uVar1,lVar5 + -8,&local_40,0);
      }
      iVar4 = iVar4 + 1;
      lVar5 = lVar5 + 0x20;
    } while (iVar4 < *(int *)param_2);
  }
  return;
}

