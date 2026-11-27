// rea decompile_all
// name: FUN_82c5f040
// address: 0x82c5f040
// body: available
// range: 0x82c5f040-0x82c5f19f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c97e1aba3cbb9bc182d7d643536dda0225bc998f9c5fb49a9de91c362b9d3cb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdms_probe/seeds.tsv (sha256 16592469dc2eb7dcaaa351b94cecc9fc36f71c912a03b37cb8824b0fd8a4ff4d: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c5f040(void)

{
  int iVar1;
  int *piVar3;
  int iVar4;
  undefined8 uVar2;
  int iVar5;
  int iVar6;
  
  piVar3 = (int *)FUN_82efc90c();
  iVar4 = piVar3[0x1c8a];
  iVar6 = 0;
  if (0 < *(int *)(iVar4 + 0x60)) {
    iVar5 = 0;
    do {
      iVar6 = iVar6 + 1;
      iVar1 = *(int *)(*(int *)(iVar4 + 100) + iVar5);
      iVar5 = iVar5 + 4;
      *(uint *)(iVar1 + 0x74) = *(uint *)(iVar1 + 0x74) & 0xffffff8f;
    } while (iVar6 < *(int *)(iVar4 + 0x60));
  }
  func_0x82c88a18((ulonglong)(uint)piVar3[0x154a] + 0x210,2);
  iVar4 = func_0x822c2840(piVar3);
  if ((iVar4 != 0) && ((*(short *)(iVar4 + 4) == 4 || (*(short *)(iVar4 + 4) == 0x195)))) {
    if (DAT_8344ac98 != 0) {
      func_0x82c5df60(DAT_8344ac98,piVar3[0x199]);
      iVar4 = FUN_82b994e8(piVar3,(ulonglong)(uint)piVar3[0x1bb9] + 0x330);
      if (((iVar4 != 0) && (*(int *)(iVar4 + 0x14) != 0)) &&
         ((*(uint *)(*(int *)(iVar4 + 0x14) + 0x1c) & 0x100) != 0)) {
        func_0x82b88300(DAT_8344ac98,piVar3[0x199]);
      }
    }
    if ((piVar3[0xe57] < 2) && (piVar3[0xe65] == 0)) {
      uVar2 = func_0x82b33760();
      func_0x82b393e0(uVar2,piVar3[0x199]);
    }
  }
  iVar4 = (**(code **)(*piVar3 + 0x128))(piVar3);
  if (iVar4 != 0) {
    uVar2 = (**(code **)(*piVar3 + 0x128))(piVar3);
    func_0x82d62970(uVar2,0xffffffffffffff8f,0);
  }
  piVar3[0xc6d] = 0;
  *(undefined4 *)(piVar3[0x1c8a] + 0x36c) = 0;
  func_0x82d511d8(piVar3[0x1c8a]);
  return;
}

