// rea decompile_all
// name: FUN_82c501d8
// address: 0x82c501d8
// body: available
// range: 0x82c501d8-0x82c502c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1fad15869365f2b8afade26ed2202f9688443486c2303621e3c8da5a86a90038
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_brain_probe/seeds.tsv (sha256 480c2545935a63211de9ff8e92744455f773dbf84825e16df1373d80c178c738: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c501d8(void)

{
  undefined4 uVar1;
  int iVar3;
  undefined8 uVar2;
  uint *puVar4;
  uint uVar5;
  uint *puVar6;
  
  iVar3 = FUN_82efc90c();
  uVar1 = uRam833c8104;
  if ((*(int *)(iVar3 + 0x10) != 0) && (*(int *)(iVar3 + 8) != 0)) {
    func_0x82749130(uRam833c8104,*(int *)(iVar3 + 8),0);
    *(undefined4 *)(iVar3 + 8) = 0;
  }
  if ((*(int *)(iVar3 + 0x14) != 0) && (*(int *)(iVar3 + 0xc) != 0)) {
    func_0x82749130(uVar1,*(int *)(iVar3 + 0xc),0);
    *(undefined4 *)(iVar3 + 0xc) = 0;
  }
  puVar6 = (uint *)(iVar3 + 0x18);
  uVar5 = *puVar6;
  if ((uVar5 & 0xffff) < (uint)(*(int *)(iRam833c82fc + 0x10) - *(int *)(iRam833c82fc + 8) >> 3)) {
    puVar4 = (uint *)((uVar5 & 0xffff) * 8 + *(int *)(iRam833c82fc + 8));
    if (*puVar4 == uVar5) {
      uVar5 = puVar4[1];
      goto LAB_82c50298;
    }
  }
  uVar5 = 0;
LAB_82c50298:
  *(uint *)(iVar3 + 0x1c) = uVar5;
  if (uVar5 != 0) {
    uVar2 = func_0x82801fa8(puVar6);
    func_0x82748fe0(uVar1,uVar2);
    func_0x822841b0(puVar6);
  }
  return;
}

