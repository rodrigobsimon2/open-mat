// rea decompile_all
// name: FUN_82a94960
// address: 0x82a94960
// body: available
// range: 0x82a94960-0x82a94b4f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82a94960(void)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  int iVar5;
  undefined8 uVar4;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  undefined2 uVar15;
  undefined2 uStack_9a;
  
  uVar2 = FUN_82efc8e4();
  uVar3 = func_0x829216a8(uVar2,PTR_s_TOU_OPT_8332b900);
  uVar3 = func_0x82921780(uVar2,uVar3);
  iVar1 = DAT_8335d5b8;
  if (DAT_8335d5b8 == 0) {
    uVar2 = 0;
  }
  else {
    iVar5 = func_0x829741b0(DAT_8335d5b8);
    func_0x82921030(uVar3,1);
    uVar4 = func_0x829741b0();
    func_0x82921030(uVar3,2);
    uVar6 = func_0x829741b0();
    func_0x82921030(uVar3,3);
    uVar7 = func_0x829741b0();
    func_0x82921030(uVar3,4);
    uVar8 = func_0x829741b0();
    func_0x82921030(uVar3,5);
    uVar9 = func_0x829741b0();
    func_0x82921030(uVar3,6);
    uVar10 = func_0x829741b0();
    func_0x82921030(uVar3,7);
    uVar11 = func_0x829741b0();
    func_0x82921030(uVar3,8);
    iVar12 = func_0x829741b0();
    func_0x82921030(uVar3,9);
    uVar13 = func_0x829741b0();
    func_0x82921030(uVar3,10);
    iVar14 = func_0x829741b0();
    uVar15 = func_0x82a94620(uVar2,uVar4,iVar5 == 1);
    if (uVar13 == 0) {
      uVar13 = 2;
    }
    else if (uVar13 == 1) {
      uVar13 = 1;
    }
    else if (uVar13 < 3) {
      uVar13 = 0;
    }
    func_0x8231f1d0(iVar1,CONCAT62(CONCAT42(iVar5,uVar15),uStack_9a),CONCAT44(uVar6,uVar7),
                    CONCAT44(uVar8,uVar9),
                    CONCAT44((uint)LZCOUNT(uVar10) >> 5,(uint)LZCOUNT(uVar11) >> 5),
                    (ulonglong)CONCAT14(iVar12 == 0,uVar13),(ulonglong)(iVar14 == 0) << 0x20);
    FUN_827d26f8(DAT_833dfa84,0x3e2ab9ba,3);
    uVar2 = 1;
  }
  return uVar2;
}

