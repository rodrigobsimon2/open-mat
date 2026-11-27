// rea decompile_all
// name: FUN_829e82f8
// address: 0x829e82f8
// body: available
// range: 0x829e82f8-0x829e84f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829e82f8(int param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 auStack_560 [1360];
  
  iVar3 = DAT_833c80c0;
  uVar1 = *(uint *)(param_1 + 0x71f8);
  if (uVar1 < 7) {
    if (uVar1 == 1) {
      *(undefined4 *)(param_1 + 0x7204) = 0xf;
      uVar4 = *(undefined4 *)((*(int *)(param_1 + 0x7200) + 0x1d10) * 4 + param_1);
      *(undefined4 *)(param_1 + 0x7528) = 1;
      *(undefined4 *)(param_1 + 0x752c) = 0;
      *(undefined4 *)(param_1 + 0x7534) = *(undefined4 *)(param_1 + 0x747c);
      *(undefined4 *)(param_1 + 0x71f8) = 2;
      *(undefined4 *)(param_1 + 30000) = uVar4;
      return;
    }
    if (uVar1 == 2) {
      if (*(int *)(param_1 + 0x7528) == 0) {
        func_0x829e2900(param_1,*(undefined4 *)(param_1 + 0x7200));
        *(undefined4 *)(param_1 + 0x7200) = *(undefined4 *)(param_1 + 0x7204);
        func_0x82a86650(param_1,PTR_s_winner_disp_83329c88,0,0);
        *(undefined4 *)(param_1 + 0x71f8) = 3;
        return;
      }
    }
    else {
      if (uVar1 == 3) {
        func_0x82335900(DAT_8335e080,*(undefined4 *)(param_1 + 0x7200),auStack_560);
        func_0x829e68c8(param_1,(ulonglong)*(uint *)(param_1 + 0x1cc) + 0x57a8,auStack_560);
        func_0x829e76a8(param_1,0x1e);
        uVar4 = 4;
      }
      else {
        if (uVar1 == 4) {
          iVar2 = *(int *)(param_1 + 0x720c);
          *(int *)(param_1 + 0x720c) = iVar2 + 1;
          if (iVar2 < iVar3) {
            return;
          }
          *(undefined4 *)(param_1 + 0x720c) = 0;
          FUN_827d26f8(DAT_833dfa84,0xffffffff99d7a5ab,3);
          *(undefined4 *)(param_1 + 0x71f8) = 5;
          return;
        }
        if (uVar1 == 5) {
          iVar2 = *(int *)(param_1 + 0x720c);
          *(int *)(param_1 + 0x720c) = iVar2 + 1;
          if (iVar2 < iVar3 << 1) {
            return;
          }
          *(undefined4 *)(param_1 + 0x720c) = 0;
          func_0x829e2860(param_1,*(undefined4 *)(param_1 + 0x7200));
          *(undefined4 *)(param_1 + 0x71f8) = 6;
          return;
        }
        if (uVar1 == 0) {
          uVar4 = 1;
        }
        else {
          uVar4 = 0;
          *(undefined4 *)(param_1 + 0x71f4) = 0x25;
        }
      }
      *(undefined4 *)(param_1 + 0x71f8) = uVar4;
    }
  }
  return;
}

