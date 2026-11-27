// rea decompile_all
// name: FUN_82c9b268
// address: 0x82c9b268
// body: available
// range: 0x82c9b268-0x82c9b707 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b665e2492bc3102890e22d4231c89e4f4126628f7f3fbb8439a143fc73e1a9a4
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_caller_probe/seeds.tsv (sha256 b07477f9797e3211e489b578c8ac17c81cf23af459cc4be88b107afdafe39485: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c9b268(void)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  int *piVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  longlong lVar7;
  int *piVar8;
  
  piVar4 = (int *)FUN_82efc904();
  iVar1 = piVar4[0x1bba];
  if (iVar1 != 0) {
    func_0x82ef2d20(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  piVar4[0x1bba] = 0;
  if (piVar4[0x1baa] != 0) {
    func_0x8279dfd0(piVar4[0x1baa],1);
  }
  iVar1 = piVar4[0x1bce];
  piVar4[0x1baa] = 0;
  if (iVar1 != 0) {
    func_0x828d5820(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  piVar4[0x1bce] = 0;
  func_0x828d5820(piVar4);
  iVar1 = piVar4[0xe7d];
  if (iVar1 != 0) {
    func_0x82df8550(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  puVar2 = (undefined4 *)piVar4[0x3ba];
  piVar4[0xe7d] = 0;
  if (puVar2 != (undefined4 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
  }
  iVar1 = piVar4[0x3b8];
  piVar4[0x3ba] = 0;
  if (iVar1 != 0) {
    func_0x82b69258(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  iVar1 = piVar4[0x1d30];
  piVar4[0x3b8] = 0;
  if (iVar1 != 0) {
    func_0x82e742b8(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  iVar1 = piVar4[0x1d2f];
  piVar4[0x1d30] = 0;
  if (iVar1 != 0) {
    func_0x82e742b8(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  iVar1 = piVar4[0x1d2e];
  piVar4[0x1d2f] = 0;
  if (iVar1 != 0) {
    func_0x828d5820(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  piVar8 = (int *)piVar4[0x1bb9];
  piVar4[0x1d2e] = 0;
  if (piVar8 != (int *)0x0) {
    (**(code **)(*piVar8 + 8))(piVar8,1);
  }
  piVar8 = (int *)piVar4[0x1bd2];
  piVar4[0x1bb9] = 0;
  if (piVar8 != (int *)0x0) {
    (**(code **)(*piVar8 + 8))(piVar8,1);
  }
  puVar2 = (undefined4 *)piVar4[0x1c8d];
  piVar4[0x1bd2] = 0;
  if (puVar2 != (undefined4 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
  }
  puVar2 = (undefined4 *)piVar4[0x1c8c];
  piVar4[0x1c8d] = 0;
  if (puVar2 != (undefined4 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
  }
  puVar2 = (undefined4 *)piVar4[0x3b9];
  piVar4[0x1c8c] = 0;
  if (puVar2 != (undefined4 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
  }
  puVar2 = (undefined4 *)piVar4[0x1c8a];
  piVar4[0x3b9] = 0;
  if (puVar2 != (undefined4 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
  }
  puVar2 = (undefined4 *)piVar4[0x1c8b];
  piVar4[0x1c8a] = 0;
  if (puVar2 != (undefined4 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
  }
  iVar1 = piVar4[0x1c89];
  piVar4[0x1c8b] = 0;
  if (iVar1 != 0) {
    func_0x82e6a318(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  iVar1 = piVar4[0x1c88];
  piVar4[0x1c89] = 0;
  if (iVar1 != 0) {
    func_0x82e6a318(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  iVar1 = piVar4[0x1bcb];
  piVar4[0x1c88] = 0;
  if (iVar1 != 0) {
    func_0x82e2f9c0(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  iVar1 = piVar4[0x1bcc];
  piVar4[0x1bcb] = 0;
  if (iVar1 != 0) {
    func_0x82e30b70(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  piVar4[0x1bcc] = 0;
  (**(code **)(*piVar4 + 0x104))(piVar4);
  if (piVar4[0x1c91] != 0) {
    func_0x8279dfd0(piVar4[0x1c91],2);
  }
  puVar2 = (undefined4 *)piVar4[0x1bab];
  piVar4[0x1c91] = 0;
  if (puVar2 != (undefined4 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
  }
  uVar6 = (ulonglong)(uint)piVar4[0x1bb0];
  piVar4[0x1bab] = 0;
  if (uVar6 != 0) {
    uVar5 = (ulonglong)*(uint *)(piVar4[0x1bb0] - 4);
    lVar7 = uVar5 * 0x38 + uVar6;
    while (uVar5 = uVar5 - 1, -1 < (longlong)uVar5) {
      lVar7 = lVar7 + -0x38;
      func_0x82e6a318(lVar7);
    }
    func_0x8279dfd0(uVar6 - 4,2);
  }
  piVar4[0x1bb0] = 0;
  if (piVar4[0x1bb1] != 0) {
    func_0x8279dfd0(piVar4[0x1bb1],2);
  }
  iVar1 = piVar4[0x1bb3];
  piVar4[0x1bb1] = 0;
  piVar4[0x1bb2] = 0;
  if (iVar1 != 0) {
    FUN_82c00a38(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  iVar1 = piVar4[0x1bb4];
  piVar4[0x1bb3] = 0;
  if (iVar1 != 0) {
    func_0x82bff890(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  iVar1 = piVar4[0x1bb5];
  piVar4[0x1bb4] = 0;
  if (iVar1 != 0) {
    func_0x82bff890(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  iVar1 = piVar4[0x1bb7];
  piVar4[0x1bb5] = 0;
  if (iVar1 != 0) {
    func_0x828d5820(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  iVar1 = piVar4[0x1bb8];
  piVar4[0x1bb7] = 0;
  if (iVar1 != 0) {
    func_0x82e72250(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  lVar7 = 0xf;
  piVar4[0x1bb8] = 0;
  piVar8 = piVar4 + 0x1bcb;
  do {
    piVar3 = (int *)piVar8[-1];
    if (piVar3 != (int *)0x0) {
      (**(code **)(*piVar3 + 8))(piVar3,1);
    }
    lVar7 = lVar7 + -1;
    piVar8 = piVar8 + -1;
    *piVar8 = 0;
  } while (-1 < lVar7);
  (**(code **)(*piVar4 + 0x100))(piVar4);
  func_0x82b63370(piVar4);
  return;
}

