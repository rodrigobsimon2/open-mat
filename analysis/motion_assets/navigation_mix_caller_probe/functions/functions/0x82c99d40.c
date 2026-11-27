// rea decompile_all
// name: FUN_82c99d40
// address: 0x82c99d40
// body: available
// range: 0x82c99d40-0x82c99e53 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b665e2492bc3102890e22d4231c89e4f4126628f7f3fbb8439a143fc73e1a9a4
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_caller_probe/seeds.tsv (sha256 b07477f9797e3211e489b578c8ac17c81cf23af459cc4be88b107afdafe39485: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c99d40(void)

{
  int *piVar1;
  int *piVar4;
  longlong lVar2;
  int iVar5;
  ulonglong uVar3;
  
  piVar4 = (int *)FUN_82efc908();
  lVar2 = (**(code **)(*piVar4 + 0xb8))();
  piVar1 = (int *)piVar4[0x1bb9];
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1,1);
  }
  piVar4[0x1bb9] = 0;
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
    iVar5 = func_0x82c22b50(uVar3,0x10);
  }
  piVar4[0x1bb9] = iVar5;
  *(uint *)(iVar5 + 0x14) = -(uint)(lVar2 == 0) & 1;
  *(undefined4 *)(piVar4[0x1bb9] + 0x18) = 0;
  *(undefined4 *)(piVar4[0x1bb9] + 0x1e4) = 1;
  (**(code **)(*(int *)piVar4[0x1bb9] + 0xc))
            ((int *)piVar4[0x1bb9],piVar4[0x2fd],0xffffffff8344fea0,DAT_8344fea4);
  func_0x8223c0f8(piVar4[0x1bb9],piVar4[0x1bd1]);
  *(undefined4 *)(piVar4[0x1bb9] + 0x1c4) = 0x41000000;
  *(undefined4 *)(piVar4[0x1bb9] + 500) = 1;
  *(undefined4 *)(piVar4[0x1bb9] + 0x1e8) = 1;
  *(int *)(piVar4[0x1bb9] + 0x4c8) = piVar4[0xe33];
  return;
}

