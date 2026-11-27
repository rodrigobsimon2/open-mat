// rea decompile_all
// name: FUN_82be4a18
// address: 0x82be4a18
// body: available
// range: 0x82be4a18-0x82be4b5b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82be4a18(void)

{
  int *piVar3;
  undefined8 uVar1;
  int iVar4;
  longlong lVar2;
  longlong lVar5;
  int iVar6;
  ulonglong uVar7;
  undefined1 auStack_230 [560];
  
  piVar3 = (int *)FUN_82efc908();
  iVar4 = piVar3[3];
  lVar5 = 1;
  if (iVar4 == 9) {
    uVar7 = (ulonglong)(uint)piVar3[7];
    if (0 < piVar3[7]) {
      iVar4 = 0;
      do {
        lVar2 = FUN_82be4a18(*(undefined4 *)(iVar4 + piVar3[6]));
        uVar7 = uVar7 - 1;
        lVar5 = lVar2 + lVar5;
        iVar4 = iVar4 + 0x10;
      } while (uVar7 != 0);
    }
  }
  else if ((((9 < iVar4) && (iVar4 < 0xd)) && ((iVar4 == 10 || ((iVar4 == 0xb || (iVar4 == 0xc))))))
          && (piVar3 = (int *)(**(code **)(*piVar3 + 0x10))(piVar3), piVar3 != (int *)0x0)) {
    uVar1 = (**(code **)(*piVar3 + 8))();
    iVar6 = 0;
    iVar4 = (**(code **)(*piVar3 + 4))(piVar3);
    if (0 < iVar4) {
      do {
        (**(code **)(*piVar3 + 0x14))(piVar3,uVar1,auStack_230);
        lVar2 = FUN_82be4a18();
        lVar5 = lVar2 + lVar5;
        uVar1 = (**(code **)(*piVar3 + 0xc))(piVar3,uVar1);
        if ((int)uVar1 == -1) {
          return lVar5;
        }
        iVar6 = iVar6 + 1;
        iVar4 = (**(code **)(*piVar3 + 4))(piVar3);
      } while (iVar6 < iVar4);
    }
  }
  return lVar5;
}

