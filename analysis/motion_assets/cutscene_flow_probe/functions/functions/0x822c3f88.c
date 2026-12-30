// rea decompile_all
// name: FUN_822c3f88
// address: 0x822c3f88
// body: available
// range: 0x822c3f88-0x822c4127 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_822c3f88(void)

{
  bool bVar1;
  int iVar4;
  int iVar5;
  longlong lVar2;
  ulonglong uVar3;
  longlong lVar6;
  
  iVar4 = FUN_82efc908();
  lVar6 = 0;
  iVar5 = func_0x82b33760();
  if ((iVar5 == 0) || (lVar2 = func_0x82b33760(), lVar2 == -500)) {
    uVar3 = func_0x82ecf7e8(0,0x14);
    lVar6 = uVar3 - (((uVar3 & 0xffffffff) / 10) * 10 & 0xfffffffe);
  }
  else {
    uVar3 = FUN_822c3060(iVar4,0x5f0);
    iVar5 = *(int *)(iVar4 + 0xf4);
    lVar2 = func_0x82b33760();
    func_0x82c4b548(lVar2 + 500,iVar5 != 0,(char)uVar3);
    if (*(int *)(iVar4 + 0xf4) == 0) {
      if ((uVar3 & 0xffffffff) < 6) {
        bVar1 = (int)uVar3 != 0;
        if (uVar3 == 1 && bVar1) {
          lVar6 = 1;
        }
        else if (uVar3 == 2 && bVar1) {
          lVar6 = 2;
        }
        else if (uVar3 == 3 && bVar1) {
          lVar6 = 6;
        }
        else if (uVar3 == 4 && bVar1) {
          lVar6 = 7;
        }
        else if (bVar1) {
          lVar6 = 8;
        }
        else {
          lVar6 = 0;
        }
      }
    }
    else if ((uVar3 & 0xffffffff) < 5) {
      bVar1 = (int)uVar3 != 0;
      if (uVar3 == 1 && bVar1) {
        lVar6 = 4;
      }
      else if (uVar3 == 2 && bVar1) {
        lVar6 = 9;
      }
      else if (uVar3 == 3 && bVar1) {
        lVar6 = 10;
      }
      else if (bVar1) {
        lVar6 = 5;
      }
      else {
        lVar6 = 3;
      }
    }
  }
  return lVar6;
}

