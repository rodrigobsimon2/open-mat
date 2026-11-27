// rea decompile_all
// name: FUN_82c32c60
// address: 0x82c32c60
// body: available
// range: 0x82c32c60-0x82c32d87 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1101c03accdbea279499e8c938af76fe620799d631fd288bf2eb1beef717f63f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_commit_probe/seeds.tsv (sha256 eb9e12837f08baa51f333471d76252894714e3832a7f2e64be84881f17d36a8d: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82c32c60(void)

{
  int iVar2;
  int iVar3;
  undefined8 uVar1;
  int iVar4;
  
  iVar2 = FUN_82efc8fc();
  iVar3 = func_0x8279c8d8(*(undefined4 *)(iVar2 + 8));
  if (iVar3 == 0) {
    func_0x8279d3d8(*(undefined4 *)(iVar2 + 8));
  }
  func_0x827a7120(0xffffffffffffffff,0xffffffff82139e04);
  uVar1 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  iVar4 = func_0x8275dea8(0xffffffffffffffff);
  func_0x8279d358(uVar1);
  func_0x827a6798(uRam833df0c0,*(undefined4 *)(iVar2 + 0x28));
  iVar3 = *(int *)(iVar2 + 0x10);
  while (iVar3 == 0) {
    iVar3 = func_0x8275d860(0xffffffffffffffff);
    if (iVar3 != 0) {
      iVar4 = iVar3;
    }
    if (iVar4 != 0) {
      *(undefined4 *)(iVar4 + 0x9a0) = 1;
      *(undefined4 *)(iVar4 + 0x9a4) = 0;
      if (iRam833c8ae4 != 0) {
        func_0x827609d0(iRam833c8ae4,0xffffffffffffffff);
      }
    }
    iVar3 = func_0x8275d860(0xffffffffffffffff);
    if (iVar3 != 0) {
      iVar4 = iVar3;
    }
    *(undefined4 *)(iVar4 + 0x924) = 0;
    func_0x8274a468(uRam833c8108,iVar4);
    FUN_82c32a50(iVar2);
    func_0x827a6798(uRam833df0c0,*(undefined4 *)(iVar2 + 0x28));
    iVar3 = *(int *)(iVar2 + 0x10);
  }
  func_0x8275dcc0(*(undefined4 *)(iVar2 + 8));
  func_0x8279d478(0,*(undefined4 *)(iVar2 + 8));
  func_0x827a6310(iVar2);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

