// rea decompile_all
// name: FUN_82cb74f0
// address: 0x82cb74f0
// body: available
// range: 0x82cb74f0-0x82cb75e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cb74f0(void)

{
  int iVar2;
  undefined8 uVar1;
  int iVar3;
  
  iVar2 = FUN_82efc90c();
  iVar3 = *(int *)(iVar2 + 0x74e8);
  if (iVar3 == 1) {
    func_0x82c4fd70(*(undefined4 *)(iVar2 + 0x77d0),10);
    func_0x82b33760();
    func_0x82b3a028();
    iVar3 = DAT_8344ac98;
    if (DAT_8344ac98 == 0) goto LAB_82cb75d8;
    func_0x8324bda4();
    *(undefined4 *)(iVar3 + 0x4f5c) = 1;
  }
  else if (iVar3 == 2) {
    func_0x82c4fd70(*(undefined4 *)(iVar2 + 0x77d0),9);
    uVar1 = func_0x82b33760();
    func_0x82b338b8(uVar1,0);
    iVar3 = DAT_8344ac98;
    if (DAT_8344ac98 == 0) goto LAB_82cb75d8;
    func_0x8324bda4();
    *(undefined4 *)(iVar3 + 0x4f60) = 1;
  }
  else {
    if (iVar3 != 3) goto LAB_82cb75d8;
    func_0x82c4fd70(*(undefined4 *)(iVar2 + 0x77d0),8);
    uVar1 = func_0x82b33760();
    func_0x82b338b8(uVar1,1);
    iVar3 = DAT_8344ac98;
    if (DAT_8344ac98 == 0) goto LAB_82cb75d8;
    func_0x8324bda4();
    *(undefined4 *)(iVar3 + 0x4f64) = 1;
  }
  *(undefined4 *)(iVar3 + 0x1c) = 0;
  func_0x8324bdb4(iVar3);
LAB_82cb75d8:
  *(undefined4 *)(iVar2 + 0x74e8) = 0;
  return;
}

