// rea decompile_all
// name: FUN_82be3e28
// address: 0x82be3e28
// body: available
// range: 0x82be3e28-0x82be3f37 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be3e28(undefined8 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  longlong lVar6;
  int iVar7;
  double dVar8;
  
  iVar2 = FUN_82efc900();
  lVar6 = 0;
  dVar8 = (double)*(float *)(*(int *)(iVar2 + 100) + 0x58);
  iVar1 = *(int *)(*(int *)(*(int *)(*(int *)(iVar2 + 100) + 0xc) + 0x2c) + 0x1c);
  if (0 < iVar1) {
    iVar7 = 0;
    do {
      FUN_82be3108(dVar8,*(undefined4 *)(iVar2 + 100),lVar6);
      iVar3 = *(int *)(*(int *)(iVar2 + 100) + 0xc);
      uVar5 = (ulonglong)*(uint *)(*(int *)(iVar3 + 0x20) + iVar7) - 1;
      if ((longlong)uVar5 < 0) {
        iVar3 = 0;
      }
      else {
        iVar3 = *(int *)((int)((uVar5 & 0xffffffff) << 2) + *(int *)(iVar3 + 0x14));
      }
      iVar4 = *(int *)(*(int *)(iVar2 + 100) + 0x40);
      uVar5 = (ulonglong)*(uint *)(*(int *)(iVar4 + 0x20) + iVar7) - 1;
      if ((longlong)uVar5 < 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = *(int *)((int)((uVar5 & 0xffffffff) << 2) + *(int *)(iVar4 + 0x14));
      }
      if ((iVar3 != 0) && (iVar4 != 0)) {
        func_0x82254a30(dVar8);
      }
      lVar6 = lVar6 + 1;
      iVar7 = iVar7 + 4;
    } while ((int)lVar6 < iVar1);
  }
  if (param_2 != 0) {
    func_0x8324bda4(iVar2 + 8);
    *(undefined4 *)(iVar2 + 0x24) = 1;
  }
  *(undefined4 *)(iVar2 + 0x2c) = 0;
  *(undefined4 *)(iVar2 + 0x3c) = 10;
  if (param_2 != 0) {
    *(undefined4 *)(iVar2 + 0x24) = 0;
    func_0x8324bdb4(iVar2 + 8);
  }
  return;
}

