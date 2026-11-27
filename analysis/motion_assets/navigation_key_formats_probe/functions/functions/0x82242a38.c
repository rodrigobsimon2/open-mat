// rea decompile_all
// name: FUN_82242a38
// address: 0x82242a38
// body: available
// range: 0x82242a38-0x82242b5f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82242a38(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = FUN_82efc90c();
  piVar1 = *(int **)(iVar3 + 0xe0);
  if (piVar1 != (int *)0x0) {
    if (piVar1[1] != 0) {
      if (*piVar1 != 0) {
        func_0x8279dfd0(*piVar1,0);
      }
      *piVar1 = 0;
    }
    func_0x8279dfd0(piVar1,1);
  }
  *(undefined4 *)(iVar3 + 0xe0) = 0;
  if (*(int *)(iVar3 + 0x50) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0x50),0);
    *(undefined4 *)(iVar3 + 0x50) = 0;
    *(undefined4 *)(iVar3 + 0x40) = 0;
    *(undefined4 *)(iVar3 + 0x58) = 0;
    *(undefined4 *)(iVar3 + 0x54) = 0;
    *(undefined4 *)(iVar3 + 0xa4) = 0;
    *(undefined4 *)(iVar3 + 0xa8) = 0;
  }
  if (*(int *)(iVar3 + 0x5c) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0x5c),2);
  }
  *(undefined4 *)(iVar3 + 0x5c) = 0;
  if (*(int *)(iVar3 + 0x60) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0x60),2);
  }
  *(undefined4 *)(iVar3 + 0x60) = 0;
  if (*(int *)(iVar3 + 100) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 100),2);
  }
  *(undefined4 *)(iVar3 + 100) = 0;
  if (*(int *)(iVar3 + 0x6c) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0x6c),2);
  }
  iVar2 = *(int *)(iVar3 + 0x3c);
  *(undefined4 *)(iVar3 + 0x6c) = 0;
  if (iVar2 != 0) {
    if (*(int *)(iVar2 + 4) != 0) {
      func_0x8279dfd0(*(int *)(iVar2 + 4),2);
    }
    *(undefined4 *)(iVar2 + 4) = 0;
    func_0x8279dfd0(iVar2,1);
  }
  *(undefined4 *)(iVar3 + 0x3c) = 0;
  *(undefined4 *)(iVar3 + 0x20) = 0;
  *(undefined4 *)(iVar3 + 0x44) = 0;
  *(undefined4 *)(iVar3 + 0x48) = 0;
  return;
}

