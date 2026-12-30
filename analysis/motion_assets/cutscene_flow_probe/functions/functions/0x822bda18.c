// rea decompile_all
// name: FUN_822bda18
// address: 0x822bda18
// body: available
// range: 0x822bda18-0x822bdbc7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bda18(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  longlong lVar11;
  int iVar12;
  undefined1 auStack_190 [32];
  undefined1 auStack_170 [368];
  
  iVar4 = FUN_82efc8e8();
  if (*(int *)(iVar4 + 0x440) != 0) {
    func_0x827a8198(auStack_190);
    iVar10 = 0;
    if (0 < *(int *)(iVar4 + 0x43c)) {
      iVar12 = 0;
      do {
        uVar2 = *(uint *)(iVar12 + *(int *)(iVar4 + 0x440));
        uVar3 = (int)uVar2 / 100 + ((int)uVar2 >> 0x1f);
        FUN_82efe788(auStack_170,0xffffffff8200f46c,(int)uVar2 / 100,
                     (ulonglong)uVar2 + ((longlong)(int)uVar3 + (ulonglong)(uVar3 >> 0x1f)) * -100);
        piVar5 = (int *)func_0x82c67238(auStack_190,auStack_170);
        if (piVar5 != (int *)0x0) {
          iVar1 = *piVar5;
          *(undefined4 *)(iVar12 + *(int *)(iVar4 + 0x440) + 4) =
               *(undefined4 *)((int)piVar5 + iVar1 + 4);
          iVar6 = *(int *)(iVar4 + 0x440);
          if (*(int *)(iVar12 + iVar6 + 4) < 1) {
            *(undefined4 *)(iVar12 + iVar6) = 0xffffffff;
            *(undefined4 *)(iVar12 + *(int *)(iVar4 + 0x440) + 4) = 0;
            *(undefined4 *)(iVar12 + *(int *)(iVar4 + 0x440) + 8) = 0;
          }
          else {
            uVar2 = *(uint *)(iVar12 + iVar6 + 4);
            lVar11 = ((ulonglong)uVar2 & 0x3fffffff) << 2;
            if (0x3fffffff < uVar2) {
              lVar11 = -1;
            }
            iVar6 = func_0x8279d3b0();
            if (iVar6 == 0) {
              uVar7 = func_0x8279dd90((lVar11 + 0xfU & 0xffffffff) >> 4,2);
            }
            else {
              uVar7 = func_0x8279cf88(lVar11);
            }
            iVar6 = 0;
            *(undefined4 *)(iVar12 + *(int *)(iVar4 + 0x440) + 8) = uVar7;
            iVar8 = iVar12 + *(int *)(iVar4 + 0x440);
            if (0 < *(int *)(iVar8 + 4)) {
              iVar9 = 0;
              do {
                iVar6 = iVar6 + 1;
                *(undefined4 *)(*(int *)(iVar8 + 8) + iVar9) =
                     *(undefined4 *)((int)piVar5 + iVar9 + iVar1 + 8);
                iVar9 = iVar9 + 4;
                iVar8 = iVar12 + *(int *)(iVar4 + 0x440);
              } while (iVar6 < *(int *)(iVar8 + 4));
            }
          }
        }
        iVar10 = iVar10 + 1;
        iVar12 = iVar12 + 0xc;
      } while (iVar10 < *(int *)(iVar4 + 0x43c));
    }
    func_0x827a8250(auStack_190);
  }
  return;
}

