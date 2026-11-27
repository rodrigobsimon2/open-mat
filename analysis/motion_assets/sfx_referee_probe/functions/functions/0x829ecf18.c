// rea decompile_all
// name: FUN_829ecf18
// address: 0x829ecf18
// body: available
// range: 0x829ecf18-0x829ed067 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829ecf18(void)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar4;
  undefined8 uVar3;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  
  iVar4 = FUN_82efc904();
  uVar3 = func_0x82a98278(iVar4,0xffffffff82103298);
  func_0x82921030(uVar3,0);
  iVar5 = func_0x829741b0();
  iVar8 = iVar5 * 0x10c + iVar4;
  if (((*(int *)(iVar8 + 0x1ec) != 0) && (iVar6 = func_0x828fa750(), iVar6 != 0)) &&
     (iVar6 = *(int *)(iVar6 + 0x314), iVar6 != 0)) {
    iVar7 = func_0x829ec348(iVar4);
    uVar1 = *(undefined4 *)(iVar8 + 0x1f0);
    if (iVar7 == 0x10) {
      func_0x822ce508(iVar6,uVar1,0x10);
      uVar2 = *(uint *)(iVar6 + 0x16c) >> 10;
    }
    else {
      func_0x822ce508(iVar6,uVar1,0xf);
      uVar2 = *(uint *)(iVar6 + 0x16c);
    }
    iVar8 = func_0x82eda778(DAT_83576fc8,uVar2 & 0x3ff);
    if (iVar8 != 0) {
      piVar9 = (int *)(iVar4 + 0x10dec);
      if (iVar5 == *piVar9) {
        FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff84ceee2b,3);
        *piVar9 = -1;
        func_0x829ec640(iVar4,1);
      }
      else {
        FUN_827d66f0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff84ceee2b);
        func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0x2c5e9999,
                        *(undefined4 *)(iVar8 + 0x18));
        FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffd30ff328,3);
        *piVar9 = iVar5;
        func_0x829ec640(iVar4,0);
      }
    }
  }
  return;
}

