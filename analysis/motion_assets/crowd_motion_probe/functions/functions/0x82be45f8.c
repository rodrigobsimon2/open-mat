// rea decompile_all
// name: FUN_82be45f8
// address: 0x82be45f8
// body: available
// range: 0x82be45f8-0x82be474f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_82be45f8(undefined8 param_1,int param_2)

{
  int iVar1;
  undefined8 in_r0;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  double dVar8;
  double dVar9;
  undefined1 in_vs32 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar10 [16];
  int local_70;
  
  piVar2 = (int *)FUN_82efc8fc();
  *piVar2 = param_2;
  auVar10 = vectorSplatImmediateSignedWord128(0);
  iVar4 = 0;
  iVar5 = 0x114;
  dVar8 = 0.0;
  piVar3 = piVar2 + 0xc;
  dVar9 = 1.0;
  do {
    if (((iVar4 < 0) || (0x1a < iVar4)) || (iVar6 = *(int *)(iVar5 + *piVar2), iVar6 == -1)) {
LAB_82be468c:
      iVar6 = 0;
    }
    else {
      iVar1 = *(int *)(*piVar2 + 0xc);
      iVar6 = *(int *)(*(int *)(iVar1 + 0x20) + iVar6 * 4);
      if (iVar6 < 0) goto LAB_82be468c;
      iVar6 = *(int *)(iVar6 * 4 + *(int *)(iVar1 + 8));
    }
    *(undefined1 (*) [16])((int)in_r0 + (int)piVar3 & 0xfffffff0) = auVar10;
    *(undefined1 (*) [16])((uint)(piVar3 + -4) & 0xfffffff0) = auVar10;
    *(undefined1 (*) [16])((int)piVar3 + (int)in_r0 + -0x20 & 0xfffffff0) = auVar10;
    piVar3[-8] = (int)(float)dVar9;
    piVar3[-3] = (int)(float)dVar9;
    piVar3[2] = (int)(float)dVar9;
    piVar3[4] = (int)(float)dVar9;
    piVar3[5] = (int)(float)dVar8;
    piVar3[6] = (int)(float)dVar8;
    if (iVar6 != 0) {
      altv207_13(in_vs62,in_vs58);
      in_vs62 = altv300_30(in_vs32,in_vs43);
      piVar3[4] = local_70;
      (**(code **)(*(int *)(iVar6 + 0xe0) + 0x24))(iVar6 + 0xe0);
      piVar3[5] = *(int *)(iVar6 + 0x90);
      piVar3[6] = *(int *)(iVar6 + 0x94);
    }
    iVar5 = iVar5 + 4;
    iVar4 = iVar4 + 1;
    piVar3 = piVar3 + 0x10;
    if (0x17f < iVar5) {
      piVar3 = piVar2 + 0x1b3;
      lVar7 = 0x1b;
      do {
        piVar3[1] = -0x40800000;
        piVar3[2] = -0x40800000;
        piVar3 = piVar3 + 3;
        *piVar3 = -0x40800000;
        lVar7 = lVar7 + -1;
      } while (lVar7 != 0);
      return piVar2;
    }
  } while( true );
}

