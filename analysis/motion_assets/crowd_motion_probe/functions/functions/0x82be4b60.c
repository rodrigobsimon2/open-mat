// rea decompile_all
// name: FUN_82be4b60
// address: 0x82be4b60
// body: available
// range: 0x82be4b60-0x82be4cbb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82be4b60(undefined8 param_1,longlong param_2)

{
  int *piVar4;
  undefined8 uVar1;
  int iVar5;
  undefined8 uVar2;
  longlong lVar3;
  int iVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  undefined1 auStack_230 [560];
  
  piVar4 = (int *)FUN_82efc904();
  iVar5 = piVar4[3];
  piVar4[2] = (int)param_2;
  uVar7 = 1;
  if (iVar5 == 9) {
    uVar8 = (ulonglong)(uint)piVar4[7];
    if (0 < piVar4[7]) {
      iVar5 = 0;
      do {
        lVar3 = FUN_82be4b60(*(undefined4 *)(iVar5 + piVar4[6]),(uVar7 & 0xfffffff) * 0x10 + param_2
                            );
        uVar8 = uVar8 - 1;
        uVar7 = lVar3 + uVar7;
        iVar5 = iVar5 + 0x10;
      } while (uVar8 != 0);
    }
  }
  else if ((((9 < iVar5) && (iVar5 < 0xd)) && ((iVar5 == 10 || ((iVar5 == 0xb || (iVar5 == 0xc))))))
          && (piVar4 = (int *)(**(code **)(*piVar4 + 0x10))(piVar4), piVar4 != (int *)0x0)) {
    uVar1 = (**(code **)(*piVar4 + 8))();
    iVar6 = 0;
    iVar5 = (**(code **)(*piVar4 + 4))(piVar4);
    if (0 < iVar5) {
      do {
        uVar2 = (**(code **)(*piVar4 + 0x14))(piVar4,uVar1,auStack_230);
        lVar3 = FUN_82be4b60(uVar2,(uVar7 & 0xfffffff) * 0x10 + param_2);
        uVar7 = lVar3 + uVar7;
        uVar1 = (**(code **)(*piVar4 + 0xc))(piVar4,uVar1);
        if ((int)uVar1 == -1) {
          return uVar7;
        }
        iVar6 = iVar6 + 1;
        iVar5 = (**(code **)(*piVar4 + 4))(piVar4);
      } while (iVar6 < iVar5);
    }
  }
  return uVar7;
}

