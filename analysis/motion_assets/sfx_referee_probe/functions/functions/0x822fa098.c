// rea decompile_all
// name: FUN_822fa098
// address: 0x822fa098
// body: available
// range: 0x822fa098-0x822fa1fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822fa098(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  float fVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  int iVar9;
  int *piVar10;
  int iVar11;
  undefined4 local_60;
  int iStack_5c;
  longlong local_58;
  
  iVar5 = FUN_82efc8f8();
  iVar11 = 0;
  *(undefined4 *)(iVar5 + 0x40) = 0;
  iVar2 = *(int *)(DAT_8344ac7c + 0x14);
  if (iVar2 != 0) {
    sVar1 = *(short *)(iVar5 + 6);
    piVar10 = (int *)(iVar5 + 0x48);
    iVar3 = *(int *)(*(int *)(DAT_8335d4a0 + 0xe0) + 0x18);
    do {
      if (-1 < *piVar10) {
        iVar6 = func_0x82c5b868(iVar2,*piVar10,0);
        if (*(int *)(iVar6 + 0x28) != 0) {
          local_58 = (longlong)
                     *(short *)((*(int *)(iVar5 + 0xc) * 7 + iVar11) * 4 + sVar1 * 100 + iVar3 +
                               0x12);
          fVar4 = (float)local_58 *
                  *(float *)((*(byte *)(*(int *)(DAT_8335d4a0 + 8) + 0x8e) + 0x283) * 4 +
                            *(int *)(DAT_8335d4a0 + 0xdc));
          if (*(int *)(iVar5 + 0x10) != 0) {
            fVar4 = *(float *)(*(int *)(DAT_8335d4a0 + 0xdc) + 0xb0c) * fVar4;
          }
          iVar6 = (int)fVar4;
          iVar9 = iVar6 + *(int *)(iVar5 + 0x3c);
          _local_60 = CONCAT44(1000,iVar6);
          *(int *)(iVar5 + 0x3c) = iVar9;
          puVar8 = &local_60;
          if (iVar9 < 0x3e9) {
            puVar8 = (undefined4 *)(iVar5 + 0x3c);
          }
          uVar7 = *puVar8;
          *(undefined4 *)(iVar5 + 0x3c) = uVar7;
          *(int *)(iVar5 + 0x40) = iVar6 + *(int *)(iVar5 + 0x40);
          uVar7 = func_0x822f9770(iVar5,uVar7);
          *(undefined4 *)(iVar5 + 0x44) = uVar7;
          FUN_827d26f8(DAT_833dfa84,0x53572b06,3);
        }
      }
      iVar11 = iVar11 + 1;
      piVar10 = piVar10 + 1;
    } while (iVar11 < 2);
  }
  return;
}

