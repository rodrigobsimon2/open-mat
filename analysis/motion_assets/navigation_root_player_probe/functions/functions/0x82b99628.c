// rea decompile_all
// name: FUN_82b99628
// address: 0x82b99628
// body: available
// range: 0x82b99628-0x82b99833 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d432542687c9a4e352db95efd92f608551191b01ba67b1e37db9de9b5d335462
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_player_probe/seeds.tsv (sha256 f741489211662300ff031e53017eaf98847df97bd6658155bc62d01adda65390: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b99628(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  ulonglong uVar4;
  longlong lVar5;
  
  iVar1 = FUN_82efc908();
  if (piRam83577768 == (int *)0x0) {
    return;
  }
  if (*piRam83577768 == 0) {
    return;
  }
  func_0x82ef1118(piRam83577768,*(undefined4 *)(iVar1 + 0x664));
  func_0x82ef1b48(piRam83577768,*(undefined4 *)(iVar1 + 0x664),0,0,0);
  lVar5 = 1;
  if (((param_2 & 0xffffffff) != 0) && (iVar2 = func_0x82bcdec8(param_2), iVar2 != 0)) {
    if ((*(uint *)(iVar1 + 0xdd8) & 2) == 2) {
      func_0x82ef1b48(piRam83577768,*(undefined4 *)(iVar1 + 0x664),1,0x3e6,0);
      lVar5 = 2;
    }
    if ((*(uint *)(iVar1 + 0xdd8) & 1) != 0) {
      func_0x82ef1b48(piRam83577768,*(undefined4 *)(iVar1 + 0x664),lVar5,0x3e5,0);
      lVar5 = lVar5 + 1;
    }
  }
  iVar2 = (int)param_2;
  if (((*(uint *)(iVar1 + 0x727c) & 0x80000000) == 0) &&
     (uVar4 = (ulonglong)(*(uint *)(iVar1 + 0xe38) >> 0x16), uVar4 != 0)) {
    uVar3 = 0;
    if (((param_2 & 0xffffffff) != 0) && (*(int *)(iVar2 + 0x9dc) != 0)) {
      uVar3 = *(undefined4 *)(*(int *)(iVar2 + 0x9dc) + 0x3c);
    }
LAB_82b9974c:
    func_0x82ef1b48(piRam83577768,*(undefined4 *)(iVar1 + 0x664),lVar5,uVar4,uVar3);
    lVar5 = lVar5 + 1;
  }
  else if ((param_2 & 0xffffffff) != 0) {
    uVar3 = 0;
    if (*(int *)(iVar2 + 0x9dc) != 0) {
      uVar3 = *(undefined4 *)(*(int *)(iVar2 + 0x9dc) + 0x3c);
    }
    uVar4 = 0xffffffffffffffff;
    goto LAB_82b9974c;
  }
  if (cRam83574902 == '\x01') {
    if (((*(uint *)(iVar1 + 0x727c) & 0x80000000) == 0) &&
       ((*(uint *)(iVar1 + 0xe38) & 0xffc00000) != 0)) {
      uVar3 = 0;
      if (((param_2 & 0xffffffff) != 0) && (*(int *)(iVar2 + 0x9dc) != 0)) {
        uVar3 = *(undefined4 *)(*(int *)(iVar2 + 0x9dc) + 0x3c);
      }
      uVar4 = (ulonglong)(*(uint *)(iVar1 + 0xe38) >> 0xc) & 0x3ff;
    }
    else {
      if ((param_2 & 0xffffffff) == 0) goto LAB_82b997f0;
      uVar3 = 0;
      if (*(int *)(iVar2 + 0x9dc) != 0) {
        uVar3 = *(undefined4 *)(*(int *)(iVar2 + 0x9dc) + 0x3c);
      }
      uVar4 = 0xffffffffffffffff;
    }
    func_0x82ef1b48(piRam83577768,*(undefined4 *)(iVar1 + 0x664),lVar5,uVar4,uVar3);
  }
LAB_82b997f0:
  uVar3 = func_0x82ef2e20(piRam83577768,*(undefined4 *)(iVar1 + 0x7248));
  *(undefined4 *)(iVar1 + 0x7248) = uVar3;
  uVar4 = func_0x82220188(0x1004);
  if ((uVar4 & 0xffffffff) == 0) {
    *(undefined4 *)(iVar1 + 0x6ee8) = 0;
  }
  else {
    uVar3 = func_0x82ef2c48(uVar4,*(undefined4 *)(iVar1 + 0x7248));
    *(undefined4 *)(iVar1 + 0x6ee8) = uVar3;
  }
  return;
}

