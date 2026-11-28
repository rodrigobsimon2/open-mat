// rea decompile_all
// name: FUN_827e9c70
// address: 0x827e9c70
// body: available
// range: 0x827e9c70-0x827e9d37 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 318a9d9b83980b5f3718510ca55888d25f624cb818c80d32910f2e031e789892
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure3_probe/seeds.tsv (sha256 be93030cd18bfdd32853cd9e324ec0bdc49d3f34bff58ae7cfdd5b7a7fa6b14d: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined2 FUN_827e9c70(undefined8 param_1,int param_2,longlong param_3,undefined8 param_4)

{
  int iVar1;
  short sVar2;
  undefined2 uVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  longlong lVar7;
  
  iVar5 = (int)param_4;
  uVar4 = (undefined4)((ulonglong)param_4 >> 0x20);
  iVar1 = FUN_82efc904();
  if (iVar5 == 0) {
    sVar2 = func_0x827edd48(DAT_83574a28,0);
    uVar6 = (int)param_3 - (int)sVar2;
    lVar7 = (longlong)(int)(*(byte *)(param_2 + 0x178) / 0x14);
    if (99 < *(byte *)(param_2 + 0x178)) {
      lVar7 = lVar7 + -1;
    }
    sVar2 = func_0x827edc90(DAT_83574a28,0,
                            lVar7 + (int)(*(byte *)(param_2 + 0x177) / 0x22) +
                            (longlong)((int)uVar6 >> 2) +
                            (ulonglong)((int)uVar6 < 0 && (uVar6 & 3) != 0));
    param_3 = (longlong)sVar2;
  }
  uVar3 = 0;
  if (iVar1 == 0) {
    uVar3 = func_0x827ee4e0(DAT_83574a28,CONCAT44(uVar4,iVar5),param_3);
  }
  else if (iVar1 == 1) {
    uVar3 = func_0x827ee4f0(DAT_83574a28,CONCAT44(uVar4,iVar5),param_3);
  }
  return uVar3;
}

