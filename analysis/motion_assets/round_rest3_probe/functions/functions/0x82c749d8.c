// rea decompile_all
// name: FUN_82c749d8
// address: 0x82c749d8
// body: available
// range: 0x82c749d8-0x82c74c33 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c749d8(undefined8 param_1,int param_2)

{
  int *piVar2;
  int iVar3;
  undefined8 uVar1;
  int iVar4;
  int *piVar5;
  int *piVar6;
  undefined4 *puVar7;
  int *piVar8;
  longlong lVar9;
  longlong lVar10;
  double dVar11;
  undefined4 local_70;
  int local_6c;
  undefined4 local_68 [26];
  
  piVar2 = (int *)FUN_82efc904();
  if (piVar2[0x1d2c] == 0) {
    piVar5 = piVar2 + 0x1c93;
    piVar8 = piVar2 + 0x36c;
    lVar9 = 5;
    piVar2[0x36c] = piVar2[0x1c93];
    do {
      piVar5 = piVar5 + 1;
      piVar8 = piVar8 + 1;
      *piVar8 = *piVar5;
      lVar9 = lVar9 + -1;
    } while (lVar9 != 0);
    piVar5 = piVar2 + 0x36c;
    piVar8 = piVar2 + 0x1c99;
    piVar2[0x1c99] = piVar2[0x36c];
    lVar9 = 5;
    do {
      piVar5 = piVar5 + 1;
      piVar8 = piVar8 + 1;
      *piVar8 = *piVar5;
      iVar4 = DAT_8344ac98;
      lVar9 = lVar9 + -1;
    } while (lVar9 != 0);
    iVar3 = piVar2[0x199];
    if (((iVar3 == 0) || (iVar3 == 1)) && ((piVar2[0xb25] != 0 || (piVar2[0xb26] != 0)))) {
      if (DAT_8344ac98 != 0) {
        func_0x82b89a18(DAT_8344ac98,iVar3);
        func_0x82b89ac0(iVar4,iVar3,(int)(float)piVar2[0xb29]);
      }
      iVar3 = func_0x82b96218(piVar2);
      iVar4 = DAT_835329a0;
      if (iVar3 == 0) {
        if (DAT_835329a0 != 0) {
          puVar7 = local_68;
          local_68[0] = 0;
          lVar9 = 8;
          do {
            puVar7 = puVar7 + 1;
            *puVar7 = 0;
            lVar9 = lVar9 + -1;
          } while (lVar9 != 0);
          local_6c = piVar2[0x199];
          local_70 = 0x1c;
          func_0x82d53c70(iVar4,&local_70);
        }
        iVar4 = piVar2[0x199];
        uVar1 = func_0x82b33760();
        func_0x82b381a0(uVar1,iVar4);
      }
    }
    piVar2[0xb26] = 0;
    piVar2[0xb25] = 0;
    piVar2[0xb33] = 0;
    piVar5 = piVar2 + 0x951;
    piVar2[0xb42] = -1;
    piVar8 = piVar2 + 0xb3b;
    lVar9 = 7;
    dVar11 = 0.0;
    piVar2[0xb28] = 0;
    piVar2[0xb32] = 0;
    do {
      piVar8[-7] = 0;
      piVar6 = piVar5 + 0x1f;
      *piVar8 = 0;
      lVar10 = 0x20;
      do {
        piVar6[-0x1f] = 0;
        piVar6 = piVar6 + 1;
        *piVar6 = 0;
        lVar10 = lVar10 + -1;
      } while (lVar10 != 0);
      piVar5[0x40] = 0;
      lVar9 = lVar9 + -1;
      piVar8 = piVar8 + 1;
      piVar5 = piVar5 + 0x41;
    } while (lVar9 != 0);
    piVar2[0xb43] = 0;
    piVar2[0xb44] = 4;
    iVar4 = (**(code **)(*piVar2 + 0xbc))(piVar2);
    if ((-1 < iVar4) && (iVar4 < 10)) {
      if (*(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08) != 0) {
        func_0x82c8d4f8();
      }
    }
    if (param_2 != 0) {
      *(undefined4 *)(DAT_83574a08 + 0x324) = 1;
      *(float *)(DAT_83574a08 + 0x318) = (float)dVar11;
    }
    lVar9 = func_0x82b33760();
    func_0x82cce190(lVar9 + 0x80,2,0);
    func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0x2af1d5,0xffffffff92a86797);
  }
  return;
}

