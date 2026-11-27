// rea decompile_all
// name: FUN_8224cc08
// address: 0x8224cc08
// body: available
// range: 0x8224cc08-0x8224cdff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_8224cc08(undefined8 param_1,undefined8 param_2)

{
  ulonglong uVar1;
  int iVar4;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined4 uVar5;
  int iVar6;
  ulonglong uVar7;
  longlong lVar8;
  undefined1 auStack_60 [2];
  ushort local_5e;
  uint local_5c;
  undefined1 auStack_58 [88];
  
  iVar4 = FUN_82efc904();
  func_0x8224bf90();
  *(undefined4 *)(iVar4 + 0x60) = 1;
  func_0x8224a1c8(iVar4 + 0x34,param_2);
  uVar5 = *(undefined4 *)(iVar4 + 0x2c);
  uVar2 = func_0x8224a2c0(uVar5,0,param_2);
  uVar3 = uVar2;
  func_0x8224a4d8(uVar5,uVar2,iVar4);
  if ((int)uVar3 == -1) {
    uVar3 = 0;
  }
  else {
    uVar5 = *(undefined4 *)(*(int *)(iVar4 + 0x28) + 0x18);
    uVar3 = func_0x8279c6c8();
    func_0x8279d358(uVar5);
    uVar5 = func_0x827a9df0((ulonglong)*(ushort *)(iVar4 + 2) << 5);
    *(undefined4 *)(iVar4 + 0x58) = uVar5;
    uVar5 = func_0x827a9df0((ulonglong)*(ushort *)(iVar4 + 2) << 2);
    *(undefined4 *)(iVar4 + 0x5c) = uVar5;
    func_0x8279d358(uVar3);
    uVar7 = 0;
    lVar8 = 0;
    iVar6 = 0;
    if (*(short *)(iVar4 + 2) != 0) {
      do {
        func_0x82249c28(*(undefined4 *)(iVar4 + 0x2c),uVar2,iVar6,auStack_60);
        lVar8 = (ulonglong)local_5e * 0x20 + lVar8;
        *(uint *)(iVar6 * 4 + *(int *)(iVar4 + 0x5c)) = (uint)local_5e << 5;
        FUN_82efcac0(iVar6 * 0x20 + *(int *)(iVar4 + 0x58),auStack_58,0x20);
        if (iVar6 == 0) {
          uVar7 = (ulonglong)local_5c;
        }
        iVar6 = iVar6 + 1;
      } while (iVar6 < (int)(uint)*(ushort *)(iVar4 + 2));
    }
    iVar6 = *(int *)(iVar4 + 0x28);
    if (*(int *)(iVar6 + 0x14) == 0) {
      uVar3 = 1;
      *(int *)(iVar4 + 0x54) = *(int *)(*(int *)(iVar4 + 0x2c) + 0x30) + (int)uVar7;
      *(undefined4 *)(iVar4 + 0x60) = 0;
    }
    else {
      uVar5 = 0x1b;
      if (*(int *)(iVar6 + 0x10) == 0) {
        uVar5 = *(undefined4 *)(iVar6 + 0x18);
      }
      uVar3 = func_0x8279c6c8();
      func_0x8279d358(uVar5);
      uVar1 = lVar8 + 0x7ffU & 0xfffff800;
      iVar6 = func_0x8279d3b0();
      if (iVar6 == 0) {
        uVar2 = func_0x8279dd90(uVar1 + 0xf >> 4,2);
      }
      else {
        uVar2 = func_0x8279cf88(uVar1);
      }
      *(int *)(iVar4 + 0x54) = (int)uVar2;
      uVar5 = func_0x827a1e50(*(int *)(iVar4 + 0x2c) + 0x4c,
                              *(uint *)(*(int *)(iVar4 + 0x2c) + 0x10) + uVar7,lVar8,uVar2,8,
                              0xffffffffffffffff,0);
      *(undefined4 *)(iVar4 + 0x30) = uVar5;
      func_0x8279d358(uVar3);
      uVar3 = 1;
      *(undefined4 *)(iVar4 + 0x60) = 0;
    }
  }
  return uVar3;
}

