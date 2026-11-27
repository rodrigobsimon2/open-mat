// rea decompile_all
// name: FUN_82c46458
// address: 0x82c46458
// body: available
// range: 0x82c46458-0x82c465ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82c46458(undefined8 param_1,int param_2)

{
  char *pcVar3;
  ulonglong uVar1;
  undefined8 uVar2;
  short sVar4;
  int iVar5;
  short *psVar6;
  
  pcVar3 = (char *)FUN_82efc900();
  if (DAT_835749c4 != 0) {
    if (DAT_834501c0 == 0) {
      uVar1 = func_0x82287620(DAT_835749c4,0xffffffff8213a3a8,0);
      if ((uVar1 & 0xffffffff) != 0) {
        uVar2 = func_0x82249e18();
        DAT_834501c0 = FUN_827a4b28(uVar2,0,0,0);
        func_0x8224bc88(DAT_835749c4,uVar1);
      }
      if (DAT_834501c0 == 0) {
        return 0xffffffff820020fe;
      }
    }
    sVar4 = -1;
    if (*pcVar3 == 't') {
      sVar4 = -1;
      if (pcVar3[1] == 's') {
        sVar4 = -(ushort)(pcVar3[2] != '1');
      }
      if ((pcVar3[1] == 'c') && (pcVar3[2] == '0')) {
        sVar4 = 1;
      }
    }
    if (-1 < sVar4) {
      iVar5 = 0;
      psVar6 = (short *)(*(int *)(DAT_834501c0 + 0x10) + DAT_834501c0);
      if (0 < *(int *)(DAT_834501c0 + 8)) {
        do {
          if ((sVar4 == *psVar6) && (param_2 == psVar6[1])) {
            return (ulonglong)*(uint *)(psVar6 + 2);
          }
          iVar5 = iVar5 + 1;
          psVar6 = psVar6 + 4;
        } while (iVar5 < *(int *)(DAT_834501c0 + 8));
      }
    }
  }
  return 0xffffffff820020fe;
}

