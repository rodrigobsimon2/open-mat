// rea decompile_all
// name: FUN_82be1078
// address: 0x82be1078
// body: available
// range: 0x82be1078-0x82be1163 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be1078(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  
  iVar3 = FUN_82efc904();
  if ((param_2 & 0xffffffff) != 0) {
    iVar4 = func_0x82249b40(param_2,param_3);
    lVar5 = 0;
    if (0 < iVar4) {
      do {
        if (*(int *)(iVar3 + 0x10) == 0) {
          FUN_82be0f28(iVar3,param_2,param_3,lVar5);
        }
        else {
          FUN_82be0dd0();
        }
        lVar5 = lVar5 + 1;
      } while ((int)lVar5 < iVar4);
    }
    iVar4 = func_0x82249918(param_2,param_3);
    lVar5 = 0;
    if (0 < iVar4) {
      do {
        iVar1 = *(int *)((int)param_2 + 0x2c);
        if (*(int *)((int)param_2 + 0x24) == 0) {
          uVar2 = *(uint *)((int)((param_3 + (param_3 & 0x7fffffff) * 2 & 0xffffffff) << 2) + iVar1
                           + 8);
        }
        else {
          uVar2 = *(uint *)((int)((param_3 + (param_3 & 0x3fffffff) * 4 & 0xffffffff) << 3) + iVar1
                           + 0x24);
        }
        FUN_82be1078(iVar3,param_2,(ulonglong)uVar2 + lVar5);
        lVar5 = lVar5 + 1;
      } while ((int)lVar5 < iVar4);
    }
  }
  return;
}

