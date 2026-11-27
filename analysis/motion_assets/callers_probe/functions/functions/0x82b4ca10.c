// rea decompile_all
// name: FUN_82b4ca10
// address: 0x82b4ca10
// body: available
// range: 0x82b4ca10-0x82b4cb2f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b4ca10(undefined8 param_1,undefined8 param_2,ulonglong param_3)

{
  int *piVar3;
  ulonglong uVar1;
  int iVar4;
  undefined8 uVar2;
  
  piVar3 = (int *)FUN_82efc90c();
  (**(code **)(*piVar3 + 0xe0))();
  (**(code **)(*piVar3 + 0xe4))(piVar3);
  func_0x82c4ed10(piVar3,param_2);
  func_0x82c4eda8(piVar3,0,DAT_83574a44,0xffffffffffffffff);
  if (((param_3 & 0xffffffff) != 0) &&
     (uVar1 = (**(code **)(*(int *)param_3 + 0x10))(param_3,0xffffffff821334f8),
     (uVar1 & 0xffffffff) != 0)) {
    iVar4 = FUN_827a4b28(uVar1,0,0,0);
    piVar3[0x44] = iVar4;
    iVar4 = (**(code **)(*piVar3 + 0xf4))(piVar3);
    piVar3[0x45] = iVar4;
    *(int **)(iVar4 + 0x160) = piVar3;
    uVar2 = (**(code **)(*(int *)piVar3[0x22] + 0x70))();
    func_0x82925090(piVar3[0x45],piVar3[0x44],uVar2);
    func_0x82921628(piVar3[0x45],0,piVar3[9]);
    func_0x829277c8(piVar3[0x45]);
    func_0x829276f8(piVar3[0x45]);
    *(ushort *)(piVar3 + 0x46) = *(ushort *)(piVar3 + 0x46) | 0x4000;
  }
  *(ushort *)(piVar3 + 0x46) = *(ushort *)(piVar3 + 0x46) | 0x8000;
  return;
}

