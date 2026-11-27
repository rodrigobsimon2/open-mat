// rea decompile_all
// name: FUN_82ef29b0
// address: 0x82ef29b0
// body: available
// range: 0x82ef29b0-0x82ef2aa3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ef29b0(undefined8 param_1,int *param_2,int *param_3,int *param_4,ulonglong param_5)

{
  int iVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  undefined1 *puVar5;
  ulonglong uVar4;
  undefined *puVar6;
  int iVar7;
  ulonglong uVar8;
  longlong lVar9;
  undefined1 uStack_31;
  undefined1 local_30;
  undefined1 local_2f;
  undefined1 local_2e;
  undefined1 local_2d;
  
  uVar2 = FUN_82efc90c();
  puVar5 = &uStack_31;
  lVar9 = 7;
  puVar6 = &UNK_82100b53;
  do {
    puVar6 = puVar6 + 1;
    puVar5 = puVar5 + 1;
    *puVar5 = *puVar6;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  local_30 = *(undefined1 *)param_2;
  local_2f = *(undefined1 *)((int)param_2 + 1);
  local_2e = *(undefined1 *)((int)param_2 + 2);
  local_2d = (undefined1)*param_2;
  *param_3 = 0;
  *param_4 = 0;
  uVar3 = FUN_82ef17a8(uVar2,&local_30);
  if ((param_5 & 0xffffffff) != 0) {
    if (((int)uVar3 < (int)*(uint *)param_5) &&
       (uVar8 = (uVar3 & 0x7ffffff) * 0x20 + param_5 + 4, uVar8 != 0)) {
      iVar7 = 0;
      uVar4 = ((ulonglong)*(uint *)param_5 & 0x7ffffff) * 0x20 + param_5 + 4;
      iVar1 = 0;
      if ((uVar8 & 0xffffffff) != (uVar4 & 0xffffffff)) {
        do {
          iVar7 = iVar1;
          if (*param_2 != *(int *)uVar8) break;
          uVar8 = uVar8 + 0x20;
          iVar7 = iVar7 + 1;
          iVar1 = iVar7;
        } while ((uVar8 & 0xffffffff) != (uVar4 & 0xffffffff));
      }
      *param_3 = (int)uVar3;
      *param_4 = iVar7;
      return 1;
    }
  }
  return 0;
}

