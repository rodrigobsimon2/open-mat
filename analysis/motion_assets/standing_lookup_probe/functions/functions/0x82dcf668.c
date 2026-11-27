// rea decompile_all
// name: FUN_82dcf668
// address: 0x82dcf668
// body: available
// range: 0x82dcf668-0x82dcf807 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fbfae1d891b8da7dd8fc7d544db958ba7c177f762a5cc8ba907cf3cf77288d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_lookup_probe/seeds.tsv (sha256 531dbe140b5c71a1b9d8847e1807a6b354462d484f03f8c31371101a6e115625: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82dcf668(undefined8 param_1,undefined8 param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int *piVar7;
  int iVar8;
  undefined2 uVar9;
  undefined8 uVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  undefined8 uVar6;
  char cVar10;
  
  piVar7 = (int *)FUN_82efc8fc();
  iVar8 = func_0x82b9eba8(piVar7,0);
  uVar6 = param_2;
  if ((((iVar8 != 0) && (iVar8 = func_0x82d726f8(param_2,0xd80000), iVar8 != 0)) &&
      (iVar8 = FUN_82d71c78(param_2,0xd80000), iVar8 == 0)) &&
     ((iVar8 = func_0x82d70fb0(param_2), 2 < iVar8 && (iVar8 < 9)))) {
    iVar8 = func_0x82b99040(piVar7);
    uVar2 = DAT_83576fd8;
    if ((iVar8 != 1) && (uVar6 = 0xfffffffffffffffe, iVar8 == 2)) {
      uVar9 = func_0x82c5d490(piVar7);
      iVar8 = func_0x82b9a478(piVar7,0);
      cVar10 = (iVar8 != 0) + '\x10';
      uVar3 = FUN_82d71458(param_2);
      uVar4 = (**(code **)(*piVar7 + 0x180))(piVar7);
      uVar5 = func_0x82ecf7e8(0xd,0);
      uVar1 = *(uint *)(piVar7[0x109b] + 0x194);
      if (uVar1 < 8) {
        if (uVar1 != 1) {
          if (uVar1 == 2) {
            return 0xfffffffffffffffe;
          }
          if (((uVar1 == 3) || (uVar1 == 4)) || (uVar1 == 5)) {
            uVar6 = func_0x82eddc18(uVar2,2,cVar10,uVar9,(uVar5 & 1) + 2,piVar7,0);
            uVar6 = func_0x82dced08(uVar6,uVar3,uVar4);
            return uVar6;
          }
          if (uVar1 == 6) {
            return 0xfffffffffffffffe;
          }
        }
        uVar6 = func_0x82eddc18(uVar2,2,cVar10,uVar9,uVar5 & 1,piVar7,0);
        uVar6 = func_0x82dced08(uVar6,uVar3,uVar4);
      }
    }
  }
  return uVar6;
}

