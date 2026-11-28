// rea decompile_all
// name: FUN_82cb7c78
// address: 0x82cb7c78
// body: available
// range: 0x82cb7c78-0x82cb7f53 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cb7c78(int param_1)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  iVar3 = func_0x822c2840(*(undefined4 *)(param_1 + 0x7518));
  iVar4 = func_0x822c2840(*(undefined4 *)(param_1 + 0x751c));
  uVar2 = *(uint *)(param_1 + 0x7754);
  uVar5 = 4;
  if (uVar2 == 0) {
    if (iVar3 == 0) goto LAB_82cb7f14;
    sVar1 = *(short *)(iVar3 + 2);
    if ((((((sVar1 == 8) || (sVar1 == 9)) && (iVar4 != 0)) &&
         ((*(short *)(iVar4 + 2) == 8 || (*(short *)(iVar4 + 2) == 9)))) &&
        (*(short *)(iVar3 + 10) == 600)) && (*(short *)(iVar4 + 10) == 600)) {
      uVar5 = 1;
      goto LAB_82cb7f14;
    }
    if (((sVar1 == 0xe) && (iVar4 != 0)) &&
       ((*(short *)(iVar4 + 2) == 0xe &&
        ((*(short *)(iVar3 + 6) == 0x44c && (*(short *)(iVar4 + 6) == 0x44c)))))) {
      uVar5 = 1;
      goto LAB_82cb7f14;
    }
  }
  else {
    if (uVar2 != 1) {
      if (2 < uVar2) goto LAB_82cb7f14;
      if (iVar3 != 0) {
        sVar1 = *(short *)(iVar3 + 2);
        if (((((sVar1 == 8) || (sVar1 == 9)) && (iVar4 != 0)) &&
            ((*(short *)(iVar4 + 2) == 8 || (*(short *)(iVar4 + 2) == 9)))) &&
           ((*(short *)(iVar3 + 10) == 600 && (*(short *)(iVar4 + 10) == 600)))) {
          uVar5 = 1;
          goto LAB_82cb7f14;
        }
        if (((sVar1 == 0xe) && (iVar4 != 0)) &&
           ((*(short *)(iVar4 + 2) == 0xe &&
            ((*(short *)(iVar3 + 6) == 0x44c && (*(short *)(iVar4 + 6) == 0x44c)))))) {
          uVar5 = 1;
          goto LAB_82cb7f14;
        }
        if ((sVar1 == 6) || (sVar1 == 7)) goto LAB_82cb7f14;
      }
      if ((iVar4 == 0) || ((*(short *)(iVar4 + 2) != 6 && (*(short *)(iVar4 + 2) != 7)))) {
        uVar5 = 0;
      }
      goto LAB_82cb7f14;
    }
    if ((((iVar3 == 0) || ((*(short *)(iVar3 + 2) != 8 && (*(short *)(iVar3 + 2) != 9)))) &&
        ((iVar4 == 0 || ((*(short *)(iVar4 + 2) != 8 && (*(short *)(iVar4 + 2) != 9)))))) &&
       (((iVar3 == 0 || (*(short *)(iVar3 + 2) != 0xe)) &&
        ((iVar4 == 0 || (*(short *)(iVar4 + 2) != 0xe)))))) {
      uVar5 = 0;
      goto LAB_82cb7f14;
    }
    if (iVar3 == 0) goto LAB_82cb7f14;
    sVar1 = *(short *)(iVar3 + 2);
  }
  if ((((sVar1 == 6) || (sVar1 == 7)) && (iVar4 != 0)) &&
     (((*(short *)(iVar4 + 2) == 6 || (*(short *)(iVar4 + 2) == 7)) &&
      ((*(short *)(iVar3 + 8) == 500 && (*(short *)(iVar4 + 8) == 500)))))) {
    uVar5 = 2;
  }
LAB_82cb7f14:
  *(undefined4 *)(param_1 + 0x7750) = 0;
  if ((uVar5 != 4) && (uVar5 != uVar2)) {
    *(uint *)(param_1 + 0x7758) = uVar2;
    *(uint *)(param_1 + 0x7754) = uVar5;
    *(undefined4 *)(param_1 + 0x7750) = 1;
  }
  return;
}

