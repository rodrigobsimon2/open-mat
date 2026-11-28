// rea decompile_all
// name: FUN_827df778
// address: 0x827df778
// body: available
// range: 0x827df778-0x827df9ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db54660a8314e2310d2b053f9677c92b4decc148b98c8cc9ebec204ae8f8f6b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure2_probe/seeds.tsv (sha256 403ae4075b606576f6a50cfed8066ec7901a894b0d4d4e7359f39cbb0342ea54: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_827df778(void)

{
  undefined4 uVar1;
  bool bVar2;
  bool bVar3;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar4;
  
  iVar5 = FUN_82efc8fc();
  iVar7 = iRam834458f8;
  bVar2 = false;
  if ((*(int *)(*(int *)(iVar5 + 0x42c) + 0x358) == 0) &&
     (*(int *)(*(int *)(iVar5 + 0x42c) + 0x2fc) != 0)) {
    bVar2 = true;
  }
  if (iRam834458f8 != 0) {
    if ((*(int *)(iVar5 + 0x2ed10) == 0) || (bVar3 = true, bVar2)) {
      bVar3 = false;
    }
    iVar6 = func_0x82ee8c78(uRam83574a00);
    if (iVar6 == 0) {
      if (bVar3) {
        *(undefined4 *)(iVar7 + 0xcc) = 1;
      }
      else {
        *(undefined4 *)(iVar7 + 0xcc) = 0;
      }
    }
    iVar6 = func_0x823d6b38(uRam83574a00);
    if (iVar6 == 0) {
      if (bVar3) {
        *(undefined4 *)(iVar7 + 0xd0) = 1;
      }
      else {
        *(undefined4 *)(iVar7 + 0xd0) = 0;
      }
    }
  }
  iVar7 = func_0x8279f778(uRam8333a048);
  if ((((*(uint *)(iVar7 + 4) & 0x800) != 0) && ((*(uint *)(iVar7 + 0xc) & 0x100) != 0)) && (bVar2))
  {
    FUN_827dd538(iVar5,*(uint *)(iVar5 + 0x490) ^ 1);
  }
  iVar7 = *(int *)(iVar5 + 0x430);
  if ((iVar7 != 0) && (*(int *)(iVar5 + 0x43c) != 0)) {
    if (*(int *)(iVar5 + 0x490) == 0) {
      uVar1 = 0x3f800000;
    }
    else {
      uVar1 = 0;
    }
    *(undefined4 *)(iVar7 + 0x2ddc) = uVar1;
    if (*(int *)(iVar7 + 0x78c) != 0) {
      *(uint *)(*(int *)(iVar7 + 0x78c) + 0xb8) = (uint)LZCOUNT(*(undefined4 *)(iVar5 + 0x490)) >> 5
      ;
    }
  }
  if (((*(int *)(iVar5 + 0x430) != 0) && (*(int *)(iVar5 + 0x43c) != 0)) &&
     ((*(int *)(iVar5 + 0x438) != 0 && (*(int *)(iVar5 + 0x3f334) == 0)))) {
    *(float *)(iVar5 + 0x488) =
         (float)((*(uint *)(*(int *)(*(int *)(iVar5 + 0x438) + 0xec) + 4) >> 0x1a) + 0xa5) *
         0.0054054055;
    func_0x827f01b8();
    *(undefined4 *)(*(int *)(*(int *)(iVar5 + 0x438) + 0xe8) + 4) = *(undefined4 *)(iVar5 + 0x488);
  }
  if (*(int *)(iVar5 + 0x2ed14) != 0) {
    if (*(int *)(iVar5 + 0x430) != 0) {
      uVar4 = func_0x82bcdec8(*(undefined4 *)(*(int *)(iVar5 + 0x430) + 0x68c));
      func_0x827e42e8(uVar4,*(undefined4 *)(iVar5 + 0x2ed18));
      func_0x82b5c628(*(undefined4 *)(iVar5 + 0x430),0x783);
    }
    *(int *)(iVar5 + 0x2ed14) = 0;
  }
  if ((*(int **)(iVar5 + 0x430) != (int *)0x0) && (*(int *)(iVar5 + 0x43c) != 0)) {
    (**(code **)(**(int **)(iVar5 + 0x430) + 0x144))();
    if (*(int *)(iVar5 + 0x2ec00) == -1) {
      func_0x827f87d8(*(undefined4 *)(iVar5 + 0x42c));
    }
  }
  if (*(int *)(iVar5 + 0x3f2f8) != 0) {
    func_0x82366620();
  }
  return 0;
}

