// rea decompile_all
// name: FUN_82e8f638
// address: 0x82e8f638
// body: available
// range: 0x82e8f638-0x82e8f727 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ccf8853d90cae5ebd958ffe6c3463930b1e15c02fff87796222b68db1cc9680
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_gesture_probe/seeds.tsv (sha256 dbd0ce61646c9d40f719b9bc303ca92ea289161b9161aad27ac56e4ec6bb279e: 34 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 33 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e8f638(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int local_30;
  int local_2c;
  int local_28 [10];
  
  iVar2 = FUN_82efc90c();
  if (*(int *)(iVar2 + 0x14) != 2) {
    iVar1 = (int)param_2;
    local_28[0] = 2;
    local_2c = 3;
    local_30 = 2;
    iVar3 = func_0x82e8d9c0(iVar2,*(undefined4 *)(iVar1 + 4),local_28,&local_30,&local_2c);
    if (iVar3 == 0) {
      if ((*(int *)(iVar2 + 0xc) != 0) && (*(int *)(*(int *)(iVar2 + 0xc) + 8) != 0)) {
        func_0x82598490();
      }
      *(undefined4 *)(iVar2 + 0x14) = 2;
      return;
    }
    iVar3 = *(int *)(iVar2 + 0x14);
    if (((iVar3 == local_30) && (*(int *)(iVar2 + 0x18) == local_2c)) &&
       (*(int *)(iVar2 + 0x1c) == local_28[0])) {
      if (iVar3 == 0) {
        func_0x82e8ee28(iVar2,*(undefined4 *)(iVar1 + 4));
        return;
      }
      if (iVar3 != 1) {
        return;
      }
      FUN_82e8f270(iVar2,*(undefined4 *)(iVar1 + 4));
      return;
    }
  }
  FUN_82e8f570(iVar2,param_2);
  return;
}

