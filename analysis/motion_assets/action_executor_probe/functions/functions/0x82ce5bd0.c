// rea decompile_all
// name: FUN_82ce5bd0
// address: 0x82ce5bd0
// body: available
// range: 0x82ce5bd0-0x82ce5e97 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af3a26b0031e67cbfffdd72a0498c6ef40c9fe47257d062346913ec4935d6fab
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_executor_probe/seeds.tsv (sha256 b6a16685feb7c429ddca7a8535072c46a9d63aef5a0af432f7e3b3f81987e43d: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ce5bd0(void)

{
  short sVar1;
  short sVar2;
  int *piVar3;
  ulonglong uVar4;
  int iVar6;
  int iVar7;
  undefined8 uVar5;
  int iVar8;
  int iVar9;
  uint uVar10;
  undefined1 *puVar11;
  ulonglong uVar12;
  undefined1 auStack_e0 [80];
  undefined1 auStack_90 [144];
  
  FUN_82efc8fc();
  if (DAT_83574928 == 0) {
    iVar9 = *(int *)(DAT_83574a08 + 0x2e0);
    uVar12 = (ulonglong)DAT_833c80f8;
    uVar4 = func_0x82eda338(0xffffffff83574900,
                            0xffffffffU - ((int)*(float *)(DAT_83574a08 + 0x3dd8) >> 0x1f) &
                            (int)*(float *)(DAT_83574a08 + 0x3dd8));
    trapWord(6,uVar12 & 0xffffffff,0);
    iVar6 = func_0x82ee5d48(10);
    if (iVar9 - (int)((uVar4 & 0xffffffff) / (uVar12 & 0xffffffff)) <= iVar6) {
      return 1;
    }
  }
  iVar9 = 0;
  iVar6 = 0x17c;
  do {
    if ((((-1 < iVar9) && (iVar9 < 10)) &&
        (piVar3 = *(int **)(iVar6 + DAT_83574a08), piVar3 != (int *)0x0)) &&
       (iVar7 = (**(code **)(*piVar3 + 0xb8))(piVar3), iVar7 == 0)) {
      if (((piVar3[0x3bc] != 0) || (piVar3[0x3be] != 0)) ||
         ((piVar3[0x3c0] != 0 || ((piVar3[0x3c1] != 0 || (piVar3[0x3c2] != 0)))))) {
        return 2;
      }
      FUN_82efcac0(auStack_e0,(ulonglong)(uint)piVar3[0x1bb9] + 0x330,0x50);
      FUN_82efcac0(auStack_90,piVar3 + 0x1595,0x50);
      uVar10 = 0;
      puVar11 = auStack_e0;
      do {
        if (*(int *)(puVar11 + 4) == 3) {
          uVar5 = func_0x82b9c7e8(piVar3,puVar11);
          iVar7 = func_0x82b97330(piVar3,uVar5);
        }
        else {
          uVar5 = func_0x82b994e8();
          iVar7 = func_0x82b99578(piVar3,uVar5);
        }
        if (iVar7 != 0) {
          if (((((*(short *)(iVar7 + 10) == 0x25e) || (*(short *)(iVar7 + 10) == 0x26e)) &&
               (iVar8 = func_0x82c8be48(piVar3), *(int *)(iVar8 + 0x15c) != 0)) ||
              ((sVar1 = *(short *)(iVar7 + 10), sVar1 == 400 || (sVar1 == 500)))) ||
             (sVar2 = *(short *)(iVar7 + 8), sVar2 == 0x1fa)) {
            return 3;
          }
          if (sVar2 == 0x203) {
            return 4;
          }
          if (sVar2 == 0x204) {
            return 5;
          }
          if (((sVar1 == 0x25f) || (sVar1 == 0x26b)) || (sVar2 == 0x206)) {
            return 6;
          }
          if ((*(short *)(iVar7 + 6) == 0x191) || (*(short *)(iVar7 + 6) == 0x1a2)) {
            return 7;
          }
          sVar1 = *(short *)(iVar7 + 4);
          if ((((sVar1 == 4) || (sVar1 == 0x195)) || (sVar1 == 0xd)) || (sVar1 == 0xe)) {
            return 8;
          }
        }
        uVar10 = uVar10 + 1;
        puVar11 = puVar11 + 0x50;
      } while (uVar10 < 2);
    }
    iVar6 = iVar6 + 4;
    iVar9 = iVar9 + 1;
    if (0x1a3 < iVar6) {
      return 0;
    }
  } while( true );
}

