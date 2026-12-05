// rea decompile_all
// name: FUN_82c911b0
// address: 0x82c911b0
// body: available
// range: 0x82c911b0-0x82c913cb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_82c911b0(void)

{
  short sVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar6;
  undefined8 uVar4;
  int iVar7;
  longlong lVar5;
  undefined2 uVar8;
  bool bVar9;
  double dVar10;
  double dVar11;
  undefined4 local_90 [4];
  undefined1 auStack_80 [4];
  int local_7c;
  
  iVar6 = FUN_82efc908();
  iVar7 = *(int *)(iVar6 + 0x2a4);
  dVar11 = (double)*(float *)(iVar6 + 0x418);
  FUN_82efcac0(auStack_80,(ulonglong)*(uint *)(iVar7 + 0x6ee4) + 0x330,0x50);
  if (local_7c == 3) {
    uVar4 = FUN_82b9c7e8(iVar7,auStack_80);
    iVar7 = func_0x82b97330(iVar7,uVar4);
  }
  else {
    uVar4 = func_0x82b994e8();
    iVar7 = FUN_82b99578(iVar7,uVar4);
  }
  lVar5 = FUN_82b9a478(*(undefined4 *)(iVar6 + 0x2a4),1);
  if (iVar7 != 0) {
    sVar1 = *(short *)(iVar7 + 2);
    if ((sVar1 == 8) || (sVar1 == 9)) {
      iVar7 = func_0x82b7b3a8(DAT_83574a08,*(undefined4 *)(*(int *)(iVar6 + 0x2a4) + 0x2efc));
      bVar9 = *(int *)(iVar7 + 0x32c) == 0;
      local_90[0] = *(undefined4 *)(iVar7 + 0x468);
      iVar7 = func_0x82edaa48(DAT_83576fd8,9,0x35,local_90,lVar5 != 0,0);
      if (iVar7 == 0) {
        return (bool)(-bVar9 & 1);
      }
      return !bVar9;
    }
    if ((sVar1 == 6) || (sVar1 == 7)) {
      dVar10 = (double)func_0x82c997f8(*(undefined4 *)(iVar6 + 0x2a4));
      dVar11 = (double)func_0x827a47f8((double)(float)(dVar10 + dVar11));
      uVar3 = DAT_83576fe8;
      uVar2 = *(undefined4 *)(iVar6 + 0x2a4);
      local_90[0] = 0;
      uVar8 = FUN_82c5d490(uVar2);
      func_0x82edb008(uVar3,local_90,uVar8,uVar2,0);
      iVar7 = func_0x82edaa48(DAT_83576fd8,9,0x35,local_90,lVar5 != 0,0);
      if (iVar7 == 0) {
        return 0.0 <= dVar11;
      }
      return 0.0 > dVar11;
    }
  }
  dVar11 = (double)func_0x82c910f8(iVar6);
  return 0.0 <= dVar11;
}

