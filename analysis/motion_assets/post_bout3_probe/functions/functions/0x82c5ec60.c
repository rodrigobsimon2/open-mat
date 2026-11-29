// rea decompile_all
// name: FUN_82c5ec60
// address: 0x82c5ec60
// body: available
// range: 0x82c5ec60-0x82c5ed8b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cf064b07e42c829b7bdcad9ffd93d636101dde04ce812a6fb84dbb4b571f1e60
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/post_bout3_probe/seeds.tsv (sha256 53e6e9c2f634a92f9120652fb741ef5398471a9bdf9b08ddc7470947aa3466a9: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c5ec60(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  undefined8 uVar3;
  
  if ((((DAT_83574900 == 0xe) || (DAT_83574900 == 0xf)) && ((ulonglong)DAT_83532800 != 0)) &&
     (iVar2 = func_0x82ce2b40((ulonglong)DAT_83532800 + 0x3b60), iVar2 != 0)) {
    return;
  }
  *(int *)(param_1 + 0x39d0) = param_2;
  if (param_2 != 1) {
    return;
  }
  if (*(int *)(param_1 + 17000) == 0) {
    return;
  }
  if (DAT_83574a68 == 0) {
    return;
  }
  iVar2 = *(int *)(param_1 + 0x664);
  if (iVar2 < 0) {
    return;
  }
  if (1 < iVar2) {
    return;
  }
  iVar2 = *(int *)((iVar2 + 1) * 4 + DAT_83574a68);
  if (iVar2 != 0) {
    uVar1 = *(uint *)(param_1 + 0x5638);
    if ((uVar1 < 0x43303000) && (0x42302fff < uVar1)) {
      uVar3 = 3;
    }
    else {
      if ((0x57302fff < uVar1) || (uVar1 < 0x43303000)) {
        if (0x42302fff < uVar1) {
          return;
        }
        if (uVar1 < 0x41303000) {
          return;
        }
      }
      uVar3 = 4;
    }
    func_0x82badfc8(iVar2,uVar3);
    return;
  }
  return;
}

