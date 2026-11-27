// rea decompile_all
// name: FUN_82c4ee38
// address: 0x82c4ee38
// body: available
// range: 0x82c4ee38-0x82c4ef63 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82c4ee38(undefined8 param_1,ulonglong param_2,undefined8 param_3,int param_4)

{
  int iVar1;
  undefined4 *puVar3;
  undefined8 uVar2;
  int iVar4;
  undefined4 *puVar6;
  char *pcVar7;
  ulonglong uVar5;
  longlong lVar8;
  
  puVar3 = (undefined4 *)FUN_82efc904();
  func_0x82c7c438();
  puVar3[9] = 0;
  *puVar3 = &DAT_8213a584;
  puVar3[0x13] = 0;
  if (param_4 == 0) {
    uVar2 = FUN_827a4b28(param_3,0,0,0);
  }
  else {
    uVar2 = FUN_827a49e0();
    puVar3[0x13] = (int)uVar2;
  }
  func_0x82b31928(puVar3,uVar2);
  uVar5 = param_2;
  if ((param_2 & 0xffffffff) == 0) {
    puVar6 = puVar3 + 9;
    lVar8 = 8;
    do {
      puVar6 = puVar6 + 1;
      *puVar6 = 0;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
    puVar3[0x12] = 0;
  }
  else {
    do {
      pcVar7 = (char *)uVar5;
      uVar5 = uVar5 + 1;
    } while (*pcVar7 != '\0');
    if (((uVar5 - param_2) - 1 & 0xffffffff) < 0x20) {
      pcVar7 = (char *)(puVar3 + 10);
      iVar4 = 0x1f;
      iVar1 = (int)param_2 - (int)pcVar7;
      do {
        iVar4 = iVar4 + -1;
        if (pcVar7[iVar1] == '\0') break;
        *pcVar7 = pcVar7[iVar1];
        pcVar7 = pcVar7 + 1;
      } while (0 < iVar4);
      *pcVar7 = '\0';
      puVar3[0x12] = 0;
    }
    else {
      FUN_82efe108(puVar3 + 10,param_2,0x1f);
      *(undefined1 *)((int)puVar3 + 0x47) = 0;
      puVar3[0x12] = 0;
    }
  }
  return puVar3;
}

