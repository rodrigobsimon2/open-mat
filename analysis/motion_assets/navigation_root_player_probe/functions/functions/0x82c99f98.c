// rea decompile_all
// name: FUN_82c99f98
// address: 0x82c99f98
// body: available
// range: 0x82c99f98-0x82c9a0a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d432542687c9a4e352db95efd92f608551191b01ba67b1e37db9de9b5d335462
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_player_probe/seeds.tsv (sha256 f741489211662300ff031e53017eaf98847df97bd6658155bc62d01adda65390: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c99f98(void)

{
  int *piVar1;
  int *piVar4;
  longlong lVar2;
  int iVar5;
  ulonglong uVar3;
  
  piVar4 = (int *)FUN_82efc908();
  lVar2 = (**(code **)(*piVar4 + 0xb8))();
  piVar1 = (int *)piVar4[0x1bd2];
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1,1);
  }
  piVar4[0x1bd2] = 0;
  iVar5 = func_0x8279d3b0();
  if (iVar5 == 0) {
    uVar3 = func_0x8279dd90(0x16e,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x16e0);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = FUN_82c22b50(uVar3,0xffffffffffffff9c);
  }
  piVar4[0x1bd2] = iVar5;
  if (iVar5 != 0) {
    *(uint *)(iVar5 + 0x14) = -(uint)(lVar2 == 0) & 1;
    *(undefined4 *)(piVar4[0x1bd2] + 0x18) = 0;
    *(undefined4 *)(piVar4[0x1bd2] + 0x1e4) = 1;
    (**(code **)(*(int *)piVar4[0x1bd2] + 0xc))((int *)piVar4[0x1bd2],piVar4[0x2fe],0,0);
    func_0x8223c0f8(piVar4[0x1bd2],piVar4[0x1bd1]);
    *(undefined4 *)(piVar4[0x1bd2] + 0x1c4) = 0x41000000;
    *(undefined4 *)(piVar4[0x1bd2] + 500) = 1;
    *(undefined4 *)(piVar4[0x1bd2] + 0x1e8) = 1;
    *(undefined4 *)(piVar4[0x1bd2] + 0xd0) = 0;
  }
  return;
}

