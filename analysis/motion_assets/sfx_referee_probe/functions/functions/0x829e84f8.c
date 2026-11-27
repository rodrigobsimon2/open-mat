// rea decompile_all
// name: FUN_829e84f8
// address: 0x829e84f8
// body: available
// range: 0x829e84f8-0x829e86bf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829e84f8(int param_1)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined1 auStack_570 [1328];
  undefined4 local_40;
  
  iVar3 = DAT_833c80c0;
  uVar4 = DAT_8335e080;
  iVar5 = *(int *)(param_1 + 0x71f0);
  if (iVar5 - 1U < 5) {
    if (iVar5 == 2) {
      if (*(int *)(param_1 + 0x7528) == 0) {
        *(undefined4 *)(param_1 + 0x7200) = *(undefined4 *)(param_1 + 0x7204);
        func_0x82335900(uVar4,*(undefined4 *)(param_1 + 0x7204),auStack_570);
        func_0x829e0790(param_1,*(undefined4 *)(param_1 + 0x7200),local_40);
        FUN_827d26f8(DAT_833dfa84,0x53572b06,3);
        *(undefined4 *)(param_1 + 0x71f0) = 3;
      }
    }
    else if (iVar5 == 3) {
      iVar5 = *(int *)(param_1 + 0x720c);
      *(int *)(param_1 + 0x720c) = iVar5 + 1;
      if (iVar3 <= iVar5) {
        *(undefined4 *)(param_1 + 0x720c) = 0;
        *(undefined4 *)(param_1 + 0x71f0) = 4;
      }
    }
    else {
      if (iVar5 == 4) {
        uVar1 = *(uint *)(param_1 + 0x7200);
        iVar5 = ((int)uVar1 >> 1) + (uint)((int)uVar1 < 0 && (uVar1 & 1) != 0) + 8;
        if (iVar5 != 0xf) {
          func_0x82335900(DAT_8335e080,iVar5,auStack_570);
          uVar1 = *(uint *)(param_1 + 0x7200);
          uVar1 = (uint)(uVar1 != (((int)uVar1 >> 1) + (uint)((int)uVar1 < 0 && (uVar1 & 1) != 0)) *
                                  2);
          iVar5 = uVar1 + iVar5 * 2;
          func_0x829e68c8(param_1,iVar5 * 0x2ec + *(int *)(param_1 + 0x1cc),
                          auStack_570 + uVar1 * 0x298);
          func_0x829e76a8(param_1,iVar5);
        }
        func_0x829e4e70(param_1);
        uVar4 = 5;
      }
      else {
        if (iVar5 == 1) {
          *(undefined4 *)(param_1 + 0x1c4) = 1;
          func_0x829e2860(param_1,*(undefined4 *)(param_1 + 0x7204));
          uVar4 = *(undefined4 *)((*(int *)(param_1 + 0x7204) + 0x1d10) * 4 + param_1);
          uVar2 = *(undefined4 *)((*(int *)(param_1 + 0x7200) + 0x1d10) * 4 + param_1);
          *(undefined4 *)(param_1 + 0x7528) = 1;
          *(undefined4 *)(param_1 + 0x752c) = 0;
          *(undefined4 *)(param_1 + 0x7534) = uVar4;
          *(undefined4 *)(param_1 + 30000) = uVar2;
          *(undefined4 *)(param_1 + 0x71f0) = 2;
          return;
        }
        uVar4 = 0;
        *(undefined4 *)(param_1 + 0x1c4) = 0;
      }
      *(undefined4 *)(param_1 + 0x71f0) = uVar4;
    }
  }
  return;
}

