// rea decompile_all
// name: entry
// address: 0x82c1f6a8
// body: available
// range: 0x82c1f6a8-0x82c1f7ef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a086a961f954f7ca3bacced7689b1a1be0e7eafb1805d35a63c7958d173e2546
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c1f7ac to 0x82efc950 FUN_82efc950 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c1f7ec to 0x82efc950 FUN_82efc950 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/hand_pose_probe/seeds.tsv (sha256 7171ebd97ad77ee777bc5e23a05b9ecbd7c256f8fd1cfdda46f318a3987e19de: 1 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 0 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,ulonglong param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  
  iVar4 = FUN_82efc900();
  if ((param_2 & 0xffffffff) == 0) goto LAB_82c1f7e8;
  iVar3 = (int)param_2;
  uVar1 = *(uint *)(iVar3 + 4);
  if (3 < uVar1) goto LAB_82c1f7e8;
  if (uVar1 == 1) {
    uVar7 = *(int *)(iVar4 + 0x4c) == 0 ^ 1;
LAB_82c1f6f4:
    uVar7 = uVar7 + 1;
    if (2 < uVar7) goto LAB_82c1f7e8;
  }
  else {
    if ((uVar1 != 2) && (uVar1 == 0)) {
      uVar7 = (uint)(*(int *)(iVar4 + 0x4c) == 0);
      goto LAB_82c1f6f4;
    }
    uVar7 = 0;
  }
  uVar6 = 0xffffffffU - ((int)*(uint *)(iVar3 + 0xc) >> 0x1f) & *(uint *)(iVar3 + 0xc);
  iVar5 = func_0x82c1f5c0(iVar4,uVar7);
  if (iVar5 != 0) {
    iVar5 = uVar7 * 0xc + iVar4;
    *(undefined4 *)(iVar5 + 0xcf4) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0xcf8) = 0;
    *(undefined4 *)(iVar5 + 0xcfc) = 0;
    if (uVar7 == 0) {
      iVar4 = *(int *)(*(int *)(iVar4 + 0x20) + 0x130);
      func_0x82b57a10((double)(longlong)(int)uVar6,*(undefined4 *)(iVar4 + 0x78c),0,
                      *(undefined4 *)(iVar3 + 8));
      func_0x82bf3c48(*(undefined4 *)(*(int *)(iVar4 + 0x78c) + 0xf8),0xfffffffffffffffd);
      FUN_82efc950();
      return;
    }
    uVar2 = *(undefined4 *)(iVar3 + 8);
    *(uint *)(iVar5 + 0xcf8) = (uint)(uVar1 == 3);
    *(undefined4 *)(iVar5 + 0xcf4) = uVar2;
    *(uint *)((uVar7 + 0x115) * 0xc + iVar4) = uVar6;
  }
LAB_82c1f7e8:
  FUN_82efc950();
  return;
}

