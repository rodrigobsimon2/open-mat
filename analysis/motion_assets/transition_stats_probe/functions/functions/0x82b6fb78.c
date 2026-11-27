// rea decompile_all
// name: FUN_82b6fb78
// address: 0x82b6fb78
// body: available
// range: 0x82b6fb78-0x82b6fdc7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f00c8933f4a00bf039576b61e6423535bd41d90e8e538f889efbd09a8eb1aaee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/transition_stats_probe/seeds.tsv (sha256 b54bd36194a38a6debfbb03e481d5f5cd5795d4b17806a6f268cce3e9f5578e6: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82b6fb78(void)

{
  int iVar2;
  undefined8 uVar1;
  int iVar3;
  ulonglong uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  longlong lVar9;
  int iVar10;
  undefined1 auStack_60 [4];
  int iStack_5c;
  undefined4 uStack_54;
  
  iVar2 = FUN_82efc8f4();
  if (*(int *)(iVar2 + 0x124) == 0) {
    uVar1 = func_0x82b6e288();
    if ((int)uVar1 != -1) {
      func_0x82b6edb8(0x3ff0000000000000,iVar2,uVar1,0);
    }
    lVar9 = 0;
    uStack_54 = 0;
    iStack_5c = 0;
    iVar5 = 0;
    iVar6 = 0;
    iVar7 = 0;
    if (0 < *(int *)(iVar2 + 4)) {
      iVar8 = 0;
      do {
        iVar10 = iVar8 + *(int *)(iVar2 + 8);
        iVar3 = func_0x82b6eba0(iVar2,lVar9,auStack_60,0xffffffffffffffff);
        if (iVar3 != -1) {
          *(undefined4 *)((*(int *)(iVar2 + 0xc) + 0x28) * 8 + iVar10) = 0;
          iVar3 = *(int *)(iVar10 + 400);
          *(int *)(iVar10 + 400) = iVar3;
          if (*(int *)(iVar10 + 0x198) != 5) {
            iVar7 = iVar3 + iVar7;
          }
          *(int *)(*(int *)(iVar2 + 0xc) * 8 + iVar10 + 0x144) = iStack_5c;
          iVar3 = *(int *)(iVar10 + 0x194) + iStack_5c;
          *(int *)(iVar10 + 0x194) = iVar3;
          if (*(int *)(iVar10 + 0x198) != 5) {
            iVar5 = iVar3 + iVar5;
            iVar6 = iVar6 + iStack_5c;
          }
        }
        lVar9 = lVar9 + 1;
        iVar8 = iVar8 + 0x19c;
      } while ((int)lVar9 < *(int *)(iVar2 + 4));
    }
    iVar8 = iRam8344ac98;
    if (iRam8344ac98 != 0) {
      iVar3 = *(int *)(iVar2 + 0xc);
      if (iVar3 < 5) {
        func_0x8324bda4(iRam8344ac98);
        *(undefined4 *)((iVar3 + 0x13e6) * 4 + iVar8) = 0;
        *(undefined4 *)(iVar8 + 0x1c) = 0;
        func_0x8324bdb4(iVar8);
      }
      iVar8 = iRam8344ac98;
      func_0x8324bda4(iRam8344ac98);
      *(int *)(iVar8 + 0x4fac) = iVar7;
      *(undefined4 *)(iVar8 + 0x1c) = 0;
      func_0x8324bdb4(iVar8);
      iVar8 = iRam8344ac98;
      iVar7 = *(int *)(iVar2 + 0xc);
      if (iVar7 < 5) {
        func_0x8324bda4(iRam8344ac98);
        *(int *)((iVar7 + 0x13ec) * 4 + iVar8) = iVar6;
        *(undefined4 *)(iVar8 + 0x1c) = 0;
        func_0x8324bdb4(iVar8);
      }
      iVar6 = iRam8344ac98;
      func_0x8324bda4(iRam8344ac98);
      *(int *)(iVar6 + 0x4fc4) = iVar5;
      *(undefined4 *)(iVar6 + 0x1c) = 0;
      func_0x8324bdb4(iVar6);
    }
    iVar2 = iVar2 + 0x60;
    iVar6 = 0;
    iVar5 = iRam83574a08;
    do {
      if (((iVar5 == 0) || (iVar7 = *(int *)(iVar2 + -0x50), iVar7 < 0)) || (9 < iVar7)) {
        uVar4 = 0;
      }
      else {
        uVar4 = (ulonglong)*(uint *)((iVar7 + 0x5f) * 4 + iVar5);
      }
      if ((uVar4 != 0) && (iVar6 < 2)) {
        func_0x827a4840(iVar2,uVar4 + 0xf40,0x1c);
        iVar5 = iRam83574a08;
      }
      iVar6 = iVar6 + 1;
      iVar2 = iVar2 + 0x88;
    } while (iVar6 < 2);
  }
  return;
}

