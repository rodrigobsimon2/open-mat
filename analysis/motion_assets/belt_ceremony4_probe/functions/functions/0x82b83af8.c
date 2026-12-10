// rea decompile_all
// name: FUN_82b83af8
// address: 0x82b83af8
// body: available
// range: 0x82b83af8-0x82b83d0b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d96417d041fed310064b541ca8c9c697e997a374d8ebd56aaa0fce1d6257860
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony4_probe/seeds.tsv (sha256 8d423f1eca6cef5afd0bb88bebdeff6dcf02e5aaa9c457ad2ab8ec8b87718fb9: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82b83af8(void)

{
  float fVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  undefined8 uVar6;
  
  uVar6 = FUN_82efc904();
  iVar2 = (int)((ulonglong)uVar6 >> 0x20);
  uVar5 = *(uint *)(iVar2 + 0x3a40);
  if ((((uVar5 < 9) && (uVar5 != 1)) && (uVar5 != 2)) && (uVar5 != 3)) {
    if ((uVar5 == 4) || (uVar5 == 5)) {
LAB_82b83b7c:
      func_0x82b494b8(iVar2,1,0xffffffff,0xffffffff,0);
    }
    else if (uVar5 == 6) {
      *(undefined4 *)(iVar2 + 0x3d10) = 100;
      *(undefined4 *)(iVar2 + 0x3d14) = 0;
      *(undefined4 *)(iVar2 + 0x3a40) = 7;
      *(undefined4 *)(iVar2 + 0x3a44) = 0;
    }
    else if (uVar5 != 7) {
      if (uVar5 != 0) goto LAB_82b83b7c;
      *(undefined4 *)(iVar2 + 0x3a40) = 1;
      *(undefined4 *)(iVar2 + 0x3a44) = 0;
    }
  }
  if (DAT_83574900 == 0xd) {
    if (*(int *)(iVar2 + 0x39f8) == 9) {
      if ((*(int *)(iVar2 + 0x39fc) != -1) && (piVar3 = (int *)func_0x8279f778(), *piVar3 != 0))
      goto LAB_82b83c88;
      *(undefined4 *)(iVar2 + 0x39f8) = 0;
    }
    else {
      piVar3 = (int *)func_0x8279f778();
      if (((*piVar3 != 0) && (iVar4 = func_0x82bd64c0(), -1 < iVar4)) &&
         ((DAT_83574a68 != 0 &&
          ((((iVar4 == 0) < 2 &&
            (iVar4 = *(int *)(((iVar4 == 0) + 1) * 4 + DAT_83574a68), iVar4 != 0)) &&
           (*(int *)(iVar4 + 0x3990) == 9)))))) {
        *(undefined4 *)(iVar2 + 0x39f8) = 9;
        *(undefined4 *)(iVar2 + 0x3a04) = 1;
        func_0x82b81a80(iVar2,1);
      }
      if (DAT_83574900 != 0x15) goto LAB_82b83c88;
      *(undefined4 *)(iVar2 + 0x39f8) = 9;
    }
    *(undefined4 *)(iVar2 + 0x3a04) = 1;
    func_0x82b81a80(iVar2,1);
  }
LAB_82b83c88:
  if ((int)uVar6 == 0) {
    if ((DAT_83574900 == 0xd) || (DAT_83574900 == 0x15)) {
      if (*(int *)(iVar2 + 0x39f0) != 0) {
        func_0x828d5820(iVar2 + 0x3780,*(undefined4 *)(iVar2 + 0x3cd8),0x200);
      }
      func_0x82b800c8(iVar2);
    }
    fVar1 = DAT_833c80f0 * DAT_8333a044 + *(float *)(iVar2 + 0x3a44);
    *(float *)(iVar2 + 0x3a44) = fVar1;
    if (999999.0 <= fVar1) {
      *(undefined4 *)(iVar2 + 0x3a44) = 0x497423f0;
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

