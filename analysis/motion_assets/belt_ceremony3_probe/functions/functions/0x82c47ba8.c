// rea decompile_all
// name: FUN_82c47ba8
// address: 0x82c47ba8
// body: available
// range: 0x82c47ba8-0x82c47c9b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fe2ba02461b74a62f24140ac6efa9dae9546ff3271985f80a529fdc46f11b1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony3_probe/seeds.tsv (sha256 0ffff83ca71440801dcb31c7811f6b9fd7430c270f4df386006e64dec8708524: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82c47ba8(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar8;
  
  uVar8 = FUN_82efc900();
  iVar3 = (int)((ulonglong)uVar8 >> 0x20);
  uVar4 = func_0x8279c6c8();
  func_0x8279d358(0x15);
  iVar7 = (int)uVar8 * 0x10 + iVar3;
  if (*(int *)(iVar7 + 0x24) != 0) {
    func_0x8279dfd0(*(int *)(iVar7 + 0x24),0);
  }
  iVar1 = ((int)uVar8 + 2) * 0x10;
  *(undefined4 *)(iVar7 + 0x24) = 0;
  *(undefined4 *)(iVar7 + 0x28) = 0;
  *(undefined4 *)(iVar7 + 0x2c) = 0;
  *(undefined4 *)(iVar1 + iVar3) = 0xffffffff;
  iVar5 = func_0x827a1dd0(param_3,8);
  if (iVar5 != 0) {
    uVar2 = iVar5 + 0x7ffU & 0xfffff800;
    *(uint *)(iVar7 + 0x28) = uVar2;
    iVar6 = func_0x8279df38(uVar2,0x40,0);
    *(int *)(iVar7 + 0x24) = iVar6;
    if (iVar6 != 0) {
      iVar7 = func_0x827a1e50(param_3,0,iVar5,iVar6,8,0x15,0);
      *(int *)(iVar1 + iVar3) = iVar7;
      if (iVar7 != -1) {
        func_0x8279d358(uVar4);
        halt_baddata();
      }
    }
  }
  func_0x8279d358(uVar4);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

