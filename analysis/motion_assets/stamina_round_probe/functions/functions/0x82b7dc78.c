// rea decompile_all
// name: entry
// address: 0x82b7dc78
// body: available
// range: 0x82b7dc78-0x82b7ddff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  int iVar1;
  uint uVar2;
  uint *puVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  longlong lVar8;
  uint *puVar9;
  int iVar10;
  double extraout_f1;
  undefined8 uVar11;
  double dVar12;
  
  iVar5 = FUN_82efc8f8();
  bVar4 = true;
  puVar9 = (uint *)(iVar5 + 0x17c);
  lVar7 = 10;
  uVar11 = 0xbff0000000000000;
  dVar12 = extraout_f1;
  do {
    if ((*puVar9 != 0) && ((iVar1 = *(int *)(*puVar9 + 0x664), iVar1 == 0 || (iVar1 == 1)))) {
      iVar1 = (int)dVar12;
      lVar8 = 0;
      iVar10 = 0xf24;
      do {
        func_0x82c73d08((ulonglong)*puVar9 + 0xef0);
        FUN_82efca20((ulonglong)*puVar9 + 0x2f04,0,0xe4);
        func_0x82c76338(*puVar9,lVar8,iVar1,0);
        uVar2 = *puVar9;
        lVar8 = lVar8 + 1;
        iVar6 = uVar2 + iVar10;
        puVar3 = (uint *)(uVar2 + iVar10);
        iVar10 = iVar10 + 4;
        bVar4 = (bool)(!CARRY8((ulonglong)*(uint *)(iVar6 + 0x1c) - (ulonglong)*puVar3,
                               (ulonglong)*puVar3 ^ 0x80000000) & bVar4);
      } while (iVar10 < 0xf40);
      FUN_82c79b98(dVar12,uVar2);
      if (*(float *)(*puVar9 + 0xf1c) < *(float *)(*puVar9 + 0xf10)) {
        bVar4 = false;
      }
      func_0x82c79db8(dVar12,uVar11,*puVar9);
      if (*(float *)(*puVar9 + 0xf20) < *(float *)(*puVar9 + 0xf1c)) {
        bVar4 = false;
      }
      uVar2 = *puVar9;
      if ((*(int *)(uVar2 + 0x2c94) != 0) || (*(int *)(uVar2 + 0x2c98) != 0)) {
        func_0x82c749d8(uVar2,1);
      }
      *(undefined4 *)(*puVar9 + 0x5634) = 0;
    }
    lVar7 = lVar7 + -1;
    puVar9 = puVar9 + 1;
  } while (lVar7 != 0);
  if (bVar4) {
    *(undefined4 *)(iVar5 + 0x3a3c) = 0;
    *(undefined4 *)(iVar5 + 0x3a38) = 0;
  }
  return;
}

