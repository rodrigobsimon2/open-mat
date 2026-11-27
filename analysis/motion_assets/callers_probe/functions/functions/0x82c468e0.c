// rea decompile_all
// name: FUN_82c468e0
// address: 0x82c468e0
// body: available
// range: 0x82c468e0-0x82c46b27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82c468e0(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  int iVar4;
  ulonglong uVar2;
  undefined8 uVar3;
  char *pcVar5;
  short sVar6;
  int iVar7;
  short *psVar8;
  undefined1 auStack_60 [96];
  
  iVar4 = FUN_82efc900();
  iVar1 = DAT_835749c4;
  iVar4 = *(int *)(iVar4 + 0x1b8);
  if (iVar4 != 0) {
    pcVar5 = (char *)param_2;
    sVar6 = -1;
    if (*pcVar5 == 't') {
      sVar6 = -1;
      if (pcVar5[1] == 's') {
        sVar6 = -(ushort)(pcVar5[2] != '1');
      }
      if ((pcVar5[1] == 'c') && (pcVar5[2] == '0')) {
        sVar6 = 1;
      }
    }
    if (-1 < sVar6) {
      iVar7 = 0;
      psVar8 = (short *)(*(int *)(iVar4 + 0x10) + iVar4);
      if (0 < *(int *)(iVar4 + 8)) {
        do {
          if ((sVar6 == *psVar8) && ((int)param_3 == (int)psVar8[1])) {
            return (ulonglong)*(uint *)(psVar8 + 2);
          }
          iVar7 = iVar7 + 1;
          psVar8 = psVar8 + 4;
        } while (iVar7 < *(int *)(iVar4 + 8));
      }
      if (DAT_835749c4 == 0) {
        return 0xffffffff820020fe;
      }
      if (DAT_834501c0 == 0) {
        iVar4 = func_0x8224a5b8(DAT_835749c4,0xffffffff8213a3a8,auStack_60);
        if ((iVar4 != 0) && (uVar2 = func_0x8224c598(iVar1,auStack_60,0), (uVar2 & 0xffffffff) != 0)
           ) {
          uVar3 = func_0x82249e18();
          DAT_834501c0 = FUN_827a4b28(uVar3,0,0,0);
          func_0x8224bc88(DAT_835749c4,uVar2);
        }
        if (DAT_834501c0 == 0) {
          return 0xffffffff820020fe;
        }
      }
      sVar6 = -1;
      if (*pcVar5 == 't') {
        sVar6 = -1;
        if (pcVar5[1] == 's') {
          sVar6 = -(ushort)(pcVar5[2] != '1');
        }
        if ((pcVar5[1] == 'c') && (pcVar5[2] == '0')) {
          sVar6 = 1;
        }
      }
      if (sVar6 < 0) {
        return 0xffffffff820020fe;
      }
      iVar4 = 0;
      psVar8 = (short *)(*(int *)(DAT_834501c0 + 0x10) + DAT_834501c0);
      if (*(int *)(DAT_834501c0 + 8) < 1) {
        return 0xffffffff820020fe;
      }
      while ((sVar6 != *psVar8 || ((int)param_3 != (int)psVar8[1]))) {
        iVar4 = iVar4 + 1;
        psVar8 = psVar8 + 4;
        if (*(int *)(DAT_834501c0 + 8) <= iVar4) {
          return 0xffffffff820020fe;
        }
      }
      return (ulonglong)*(uint *)(psVar8 + 2);
    }
  }
  uVar2 = FUN_82c46458(param_2,param_3);
  return uVar2;
}

