// rea decompile_all
// name: FUN_822f9f48
// address: 0x822f9f48
// body: available
// range: 0x822f9f48-0x822fa097 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822f9f48(void)

{
  short sVar1;
  int iVar2;
  float fVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined4 local_30;
  int iStack_2c;
  
  iVar4 = FUN_82efc90c();
  *(undefined4 *)(iVar4 + 0x1c) = 0;
  *(undefined4 *)(iVar4 + 0x34) = 0;
  if ((*(int *)(iVar4 + 0x38) == 0) && (*(int *)(DAT_8344ac7c + 0x14) != 0)) {
    sVar1 = *(short *)(iVar4 + 6);
    iVar2 = *(int *)(*(int *)(DAT_8335d4a0 + 0xe0) + 0x18);
    if (-1 < *(int *)(iVar4 + 0x24)) {
      iVar5 = func_0x82c5b868(*(int *)(DAT_8344ac7c + 0x14),*(int *)(iVar4 + 0x24),0);
      if (*(int *)(iVar5 + 0x28) != 0) {
        fVar3 = *(float *)((*(byte *)(*(int *)(DAT_8335d4a0 + 8) + 0x8e) + 0x283) * 4 +
                          *(int *)(DAT_8335d4a0 + 0xdc)) *
                (float)(longlong)*(short *)(sVar1 * 100 + iVar2 + 0x10);
        if (*(int *)(iVar4 + 0x10) != 0) {
          fVar3 = *(float *)(*(int *)(DAT_8335d4a0 + 0xdc) + 0xb0c) * fVar3;
        }
        iVar2 = (int)fVar3;
        iVar5 = iVar2 + *(int *)(iVar4 + 0x18);
        *(int *)(iVar4 + 0x18) = iVar5;
        _local_30 = CONCAT44(1000,iVar2);
        puVar7 = &local_30;
        if (iVar5 < 0x3e9) {
          puVar7 = (undefined4 *)(iVar4 + 0x18);
        }
        uVar6 = *puVar7;
        *(undefined4 *)(iVar4 + 0x18) = uVar6;
        *(int *)(iVar4 + 0x1c) = iVar2 + *(int *)(iVar4 + 0x1c);
        uVar6 = func_0x822f9770(iVar4,uVar6);
        *(undefined4 *)(iVar4 + 0x20) = uVar6;
        *(undefined4 *)(iVar4 + 0x34) = 1;
        *(undefined4 *)(iVar4 + 0x38) = 1;
        FUN_827d26f8(DAT_833dfa84,0x53572b06,3);
      }
    }
  }
  return;
}

