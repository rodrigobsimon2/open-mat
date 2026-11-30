// rea decompile_all
// name: entry
// address: 0x82b3cbb8
// body: available
// range: 0x82b3cbb8-0x82b3ce03 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82b3ce00 to 0x82efc93c FUN_82efc93c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  short sVar1;
  int *piVar2;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  longlong lVar3;
  char cVar9;
  longlong lVar10;
  bool bVar11;
  undefined1 auStack_b0 [176];
  
  iVar4 = FUN_82efc8ec();
  if (DAT_83574a08 != 0) {
    iVar5 = func_0x82b7baa8(DAT_83574a08,0);
    if ((iVar5 != 0) && (*(int *)(iVar5 + 0x76a8) == 0)) {
      lVar10 = 0;
      do {
        if ((-1 < (int)lVar10) && ((int)lVar10 < 10)) {
          piVar2 = *(int **)((int)((lVar10 + 0x5fU & 0xffffffff) << 2) + DAT_83574a08);
          if (piVar2 != (int *)0x0) {
            FUN_82efcac0(auStack_b0,(ulonglong)(uint)piVar2[0x1bb9] + 0x330,0x50);
            iVar5 = func_0x822c1278(piVar2,auStack_b0);
            if ((iVar5 == 0) ||
               (((sVar1 = *(short *)(iVar5 + 6), sVar1 != 0x192 && (sVar1 != 0x19e)) &&
                (sVar1 != 0x19f)))) {
              bVar11 = false;
            }
            else {
              bVar11 = true;
            }
            if ((piVar2[0xe65] != 0) && (bVar11)) {
              iVar5 = (int)((lVar10 + 0x95U & 0x3fffffff) << 2);
              if (*(int *)(iVar5 + iVar4) == 0) {
                if (*(int *)(iVar4 + 0x264) == 0) {
                  *(undefined4 *)(iVar5 + iVar4) = 1;
                }
                else {
                  *(undefined4 *)(iVar5 + iVar4) = 4;
                  func_0x82cce168(iVar4 + 0x80,6,lVar10);
                  *(undefined4 *)(iVar4 + 0x264) = 0;
                }
              }
            }
            iVar5 = (int)((lVar10 + 0x95U & 0x3fffffff) << 2);
            if (((*(int *)(iVar5 + iVar4) == 2) || (*(int *)(iVar5 + iVar4) == 4)) && (!bVar11)) {
              iVar6 = (**(code **)(*piVar2 + 0xbc))(piVar2);
              if ((iVar6 < 0) || (9 < iVar6)) {
                iVar6 = 0;
              }
              else {
                iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
              }
              iVar7 = func_0x82c8be58(iVar6);
              bVar11 = true;
              iVar7 = *(int *)(iVar7 + 0x144);
              func_0x822c2840(iVar6);
              iVar8 = func_0x82b33120();
              if ((iVar8 != 0) &&
                 (iVar6 = func_0x82b9c870(iVar6,(ulonglong)*(uint *)(iVar6 + 0x6ee4) + 0x330),
                 iVar6 != 0)) {
                bVar11 = (*(uint *)(iVar6 + 0x5c) & 0xfc000000) != 0x74000000;
              }
              lVar3 = func_0x82cce0f8(iVar4 + 0x80,0);
              if ((iVar7 == -1) && ((bool)(lVar3 == 0 & bVar11))) {
                if (*(int *)(iVar5 + iVar4) == 2) {
                  func_0x82b3b8c8();
                }
                else {
                  func_0x82b3b0b0(iVar4);
                  *(undefined4 *)(iVar4 + 0x264) = 0;
                }
              }
              *(undefined4 *)(iVar5 + iVar4) = 0;
              func_0x82c39840(iVar4);
            }
          }
        }
        cVar9 = (char)lVar10 + '\x01';
        lVar10 = (longlong)cVar9;
      } while (cVar9 < '\x02');
    }
  }
  FUN_82efc93c();
  return;
}

