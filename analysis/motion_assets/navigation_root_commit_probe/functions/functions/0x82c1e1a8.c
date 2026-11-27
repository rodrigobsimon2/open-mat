// rea decompile_all
// name: FUN_82c1e1a8
// address: 0x82c1e1a8
// body: available
// range: 0x82c1e1a8-0x82c1e2e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1101c03accdbea279499e8c938af76fe620799d631fd288bf2eb1beef717f63f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_commit_probe/seeds.tsv (sha256 eb9e12837f08baa51f333471d76252894714e3832a7f2e64be84881f17d36a8d: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c1e1a8(undefined8 param_1,undefined8 param_2)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  
  FUN_82efc904();
  lVar5 = 0;
  do {
    iVar3 = func_0x82b7b3a8(DAT_83574a08,lVar5);
    if (iVar3 != 0) {
      piVar2 = (int *)param_2;
      if ((*(int *)(iVar3 + 0x440) == piVar2[0x199]) || (*(int *)(iVar3 + 0x440) == 2)) {
        if (*(int *)(iVar3 + 0x450) == 0) {
          *(undefined4 *)(iVar3 + 0x438) = 1;
        }
        iVar4 = (**(code **)(*piVar2 + 0xbc))(param_2);
        if ((-1 < iVar4) && (iVar4 < 10)) {
          iVar4 = *(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08);
          if (((iVar4 != 0) &&
              ((((piVar2[0x3bf] == 0 && (*(int *)(iVar4 + 0xefc) == 0)) && (piVar2[0xe7b] == 0)) &&
               ((*(int *)(iVar4 + 0x39ec) == 0 &&
                (iVar4 = *(int *)(DAT_83574a08 + 0x3a48), iVar4 != 1)))))) &&
             ((iVar4 != 2 && (((iVar4 != 3 && (iVar4 != 4)) && (*(int *)(iVar3 + 0x968) == 0)))))) {
            func_0x82cd1620(iVar3);
          }
        }
      }
      uVar1 = piVar2[0x199];
      if ((uVar1 == 0) || (uVar1 == 1)) {
        *(uint *)(iVar3 + 0x458) = *(uint *)(iVar3 + 0x458) & ~(1 << (uVar1 & 0x3f));
      }
    }
    lVar5 = lVar5 + 1;
  } while ((int)lVar5 < 2);
  return;
}

