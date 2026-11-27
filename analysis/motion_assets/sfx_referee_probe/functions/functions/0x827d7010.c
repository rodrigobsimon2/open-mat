// rea decompile_all
// name: FUN_827d7010
// address: 0x827d7010
// body: available
// range: 0x827d7010-0x827d70ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827d7010(undefined8 param_1,ulonglong param_2,int param_3)

{
  undefined4 *puVar1;
  longlong lVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  
  lVar2 = FUN_82efc908();
  if ((param_2 & 0xffffffff) != 0) {
    puVar1 = (undefined4 *)param_2;
    uVar3 = func_0x82f18a78(*puVar1,param_2 + 8,puVar1[1],0);
    uVar4 = func_0x82f18c78(*puVar1);
    if (((uVar3 & 0xffffffff) != 0) && ((uVar4 & 0xffffffff) != 0)) {
      trapWord(6,(longlong)DAT_833c80f8 & 0xffffffffU,0);
      func_0x82f1a4d8(lVar2 + 0x2c,uVar3,uVar4,*puVar1,
                      (longlong)(int)(1000 / ((longlong)DAT_833c80f8 & 0xffffffffU)) *
                      (longlong)param_3,0,0);
    }
  }
  return;
}

