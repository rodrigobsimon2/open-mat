// rea decompile_all
// name: FUN_82b78728
// address: 0x82b78728
// body: available
// range: 0x82b78728-0x82b78877 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b78728(void)

{
  int iVar1;
  longlong lVar2;
  int iVar3;
  
  iVar1 = FUN_82efc904();
  FUN_82b77d50();
  iVar3 = iVar1 + 0x36e80;
  DAT_8344ac84 = 0;
  lVar2 = 1;
  do {
    iVar3 = iVar3 + -0x100;
    func_0x82c49330(iVar3);
    lVar2 = lVar2 + -1;
  } while (-1 < lVar2);
  lVar2 = 1;
  iVar3 = iVar1 + 0x36c70;
  do {
    iVar3 = iVar3 + -0x100;
    func_0x82c49330(iVar3);
    lVar2 = lVar2 + -1;
  } while (-1 < lVar2);
  FUN_82b74ab8(iVar1 + 0x36820);
  func_0x82d56948(iVar1 + 0x36638);
  lVar2 = 0xf;
  iVar3 = iVar1 + 0x3649c;
  do {
    iVar3 = iVar3 + -0x30;
    func_0x82d54e78(iVar3);
    lVar2 = lVar2 + -1;
  } while (-1 < lVar2);
  lVar2 = 0x77;
  iVar3 = iVar1 + 0x33bcc;
  do {
    iVar3 = iVar3 + -0x44;
    func_0x82d55680(iVar3);
    lVar2 = lVar2 + -1;
  } while (-1 < lVar2);
  lVar2 = 0x5db;
  iVar3 = iVar1 + 0x12fa8;
  do {
    iVar3 = iVar3 + -0x30;
    func_0x82d54e78(iVar3);
    lVar2 = lVar2 + -1;
  } while (-1 < lVar2);
  iVar3 = *(int *)(iVar1 + 0x1620);
  if (iVar3 != 0) {
    func_0x82d5e9a0(iVar3);
    func_0x8279dfd0(iVar3,1);
  }
  *(undefined4 *)(iVar1 + 0x1620) = 0;
  func_0x82d61278(iVar1 + 0x5f0);
  func_0x828d5820(iVar1 + 0x1c0);
  if (*(int *)(iVar1 + 0x1a0) != 0) {
    *(undefined4 *)(iVar1 + 0x1a0) = 0;
    func_0x8324bdb4(iVar1 + 0x184);
  }
  if (*(int *)(iVar1 + 0x1a4) != 0) {
    *(undefined4 *)(iVar1 + 0x1a4) = 0;
  }
  func_0x82d61558(iVar1 + 0x10);
  return;
}

