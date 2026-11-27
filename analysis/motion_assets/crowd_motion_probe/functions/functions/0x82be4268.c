// rea decompile_all
// name: FUN_82be4268
// address: 0x82be4268
// body: available
// range: 0x82be4268-0x82be430b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82be4268(undefined8 param_1,undefined8 param_2,ulonglong param_3)

{
  int iVar1;
  int iVar2;
  undefined8 uVar3;
  undefined4 *puVar4;
  longlong lVar5;
  ulonglong uVar6;
  longlong lVar7;
  undefined4 uStack_d4;
  undefined1 local_d0 [208];
  
  FUN_82efc8f8();
  iVar1 = *(int *)((int)param_2 + 0x10);
  if (*(int *)(iVar1 + 0xc) == 9) {
    iVar2 = *(int *)(iVar1 + 0x1c);
    lVar5 = 0;
    lVar7 = 0;
    uVar6 = 1;
    if (0 < iVar2) {
      puVar4 = &uStack_d4;
      do {
        if ((uVar6 & param_3) == 0) {
          func_0x82576868(iVar1,lVar7);
          puVar4 = puVar4 + 1;
          *puVar4 = (int)lVar7;
          lVar5 = lVar5 + 1;
        }
        else {
          func_0x825768a8();
        }
        lVar7 = lVar7 + 1;
        uVar6 = (uVar6 & 0x7fffffff) << 1 | uVar6 >> 0x1f;
      } while ((int)lVar7 < iVar2);
    }
    func_0x830d7b68(param_2,local_d0,lVar5);
    uVar3 = 1;
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}

