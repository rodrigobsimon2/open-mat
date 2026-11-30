// rea decompile_all
// name: FUN_82e19c68
// address: 0x82e19c68
// body: available
// range: 0x82e19c68-0x82e19d1f inclusive
// range: 0x82efc95c-0x82efc973 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 3ef092077fb0faf72140051974fd7cfdfa70b1bfe280e54746b89dafc823f5e2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver2_probe/seeds.tsv (sha256 3af75285fb61eb6e716716d36bdf506bef232449fa05d1256926125e07d3e96e: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e19c68(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int *in_r13;
  
  puVar2 = (undefined4 *)FUN_82efc90c();
  iVar5 = *in_r13;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[7] = 0;
  puVar2[1] = 1;
  *puVar2 = &DAT_82157380;
  piVar1 = *(int **)(*(int *)(iVar5 + 8) + 0x2c);
  iVar3 = (**(code **)(*piVar1 + 4))(piVar1,0x50);
  *(undefined2 *)(iVar3 + 4) = 0x50;
  uVar4 = func_0x825d5f70();
  puVar2[5] = uVar4;
  piVar1 = *(int **)(*(int *)(iVar5 + 8) + 0x2c);
  iVar5 = (**(code **)(*piVar1 + 4))(piVar1,0x20);
  *(undefined2 *)(iVar5 + 4) = 0x20;
  uVar4 = func_0x825ceb18(iVar5,puVar2[5]);
  puVar2[6] = uVar4;
  puVar2[4] = uVar4;
  func_0x824b3500();
  return puVar2;
}

