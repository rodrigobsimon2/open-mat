// rea decompile_all
// name: FUN_82ef1920
// address: 0x82ef1920
// body: available
// range: 0x82ef1920-0x82ef1a0f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_82ef1920(undefined8 param_1,undefined1 *param_2,int param_3,int *param_4)

{
  int iVar1;
  int *piVar2;
  undefined1 *puVar3;
  undefined *puVar4;
  longlong lVar5;
  undefined1 uStack_21;
  undefined1 uStack_20;
  undefined1 uStack_1f;
  undefined1 uStack_1e;
  undefined1 uStack_1d;
  
  if (param_4 != (int *)0x0) {
    puVar3 = &uStack_21;
    puVar4 = &UNK_82100b53;
    lVar5 = 7;
    do {
      puVar4 = puVar4 + 1;
      puVar3 = puVar3 + 1;
      *puVar3 = *puVar4;
      lVar5 = lVar5 + -1;
    } while (lVar5 != 0);
    uStack_20 = *param_2;
    uStack_1f = param_2[1];
    uStack_1e = param_2[2];
    uStack_1d = param_2[3];
    iVar1 = FUN_82ef17a8(param_1,&uStack_20,param_4);
    if (((iVar1 < *param_4) && (piVar2 = param_4 + iVar1 * 8 + 1, piVar2 != (int *)0x0)) &&
       (param_4 + *param_4 * 8 + 1 != (int *)0x0)) {
      for (; piVar2 != param_4 + *param_4 * 8 + 1; piVar2 = piVar2 + 8) {
        if (((int *)piVar2[7] != (int *)0x0) && (param_3 == *(int *)piVar2[7])) {
          return piVar2;
        }
      }
    }
  }
  return (int *)0x0;
}

