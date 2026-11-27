// rea decompile_all
// name: FUN_82a29ad0
// address: 0x82a29ad0
// body: available
// range: 0x82a29ad0-0x82a29d17 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82a29ad0(void)

{
  int iVar4;
  undefined8 uVar1;
  undefined8 uVar2;
  int iVar5;
  int iVar6;
  undefined8 uVar3;
  undefined4 uVar7;
  longlong lVar8;
  undefined4 local_60 [4];
  undefined1 auStack_50 [80];
  
  iVar4 = FUN_82efc904();
  if ((*(int *)(iVar4 + 0xec) == 0) && (*(int *)(iVar4 + 0xd0) != -1)) {
    uVar1 = func_0x827a1f30();
    if ((int)uVar1 == 0) {
      return uVar1;
    }
    uVar1 = func_0x8279c6c8();
    func_0x8279d358(0x1b);
    uVar2 = func_0x827a1f50(*(undefined4 *)(iVar4 + 0xd0),0);
    local_60[0] = (undefined4)uVar2;
    *(undefined4 *)(iVar4 + 0xd0) = 0xffffffff;
    func_0x827a8198(auStack_50,uVar2,0);
    iVar5 = func_0x827a7b28(auStack_50);
    lVar8 = 0;
    if (0 < iVar5) {
      do {
        uVar2 = func_0x827a7b40(auStack_50,lVar8);
        iVar6 = func_0x827a03f0(uVar2,iVar4 + 0x90);
        if (iVar6 == 0) {
          uVar2 = func_0x827a7b78(auStack_50,lVar8);
          func_0x827a85a0(iVar4 + 0xd4,uVar2,0xffffffffffffffff);
          uVar7 = *(undefined4 *)(iVar4 + 0xdc);
          uVar2 = func_0x827a7e90(auStack_50,lVar8);
          uVar3 = func_0x827a8420(iVar4 + 0xd4,0);
          FUN_82efcac0(uVar3,uVar2,uVar7);
          break;
        }
        lVar8 = lVar8 + 1;
      } while ((int)lVar8 < iVar5);
    }
    func_0x827a8250(auStack_50);
    func_0x827a1f78(local_60);
    iVar6 = iVar4 + 0xd4;
    iVar5 = func_0x827a83a8(iVar6);
    if (iVar5 != 0) {
      func_0x82a299c8(iVar4);
      func_0x8279d358(uVar1);
      return 1;
    }
    iVar5 = func_0x82220188(0x7c);
    if (iVar5 == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = func_0x82c4ddf0();
    }
    *(int *)(iVar4 + 0xec) = (int)uVar2;
    func_0x829f93f0(uVar2,*(undefined4 *)(*(int *)(iVar4 + 0xc) + 0x68));
    func_0x82a6fbd0(*(undefined4 *)(iVar4 + 0xec),*(undefined4 *)(*(int *)(iVar4 + 0xc) + 0x6c));
    func_0x8292d550(*(undefined4 *)(iVar4 + 0xec),*(undefined4 *)(*(int *)(iVar4 + 0xc) + 0x70));
    func_0x829741a8(*(undefined4 *)(iVar4 + 0xec),*(undefined4 *)(*(int *)(iVar4 + 0xc) + 0x74));
    uVar7 = DAT_83574a44;
    iVar5 = **(int **)(iVar4 + 0xec);
    uVar2 = func_0x827a8420(iVar6,0);
    (**(code **)(iVar5 + 0x20))(*(undefined4 *)(iVar4 + 0xec),uVar2,0,uVar7,0xffffffffffffffff);
    uVar2 = func_0x827a8420(iVar6,0);
    func_0x827a8198(auStack_50,uVar2,0);
    iVar5 = func_0x827a7b28(auStack_50);
    if (2 < iVar5) {
      uVar2 = func_0x827a7e90(auStack_50,2);
      uVar7 = FUN_827a4b28(uVar2,0,0,0);
      *(undefined4 *)(iVar4 + 0xe8) = uVar7;
    }
    func_0x827a8250(auStack_50);
    func_0x8279d358(uVar1);
  }
  return 1;
}

