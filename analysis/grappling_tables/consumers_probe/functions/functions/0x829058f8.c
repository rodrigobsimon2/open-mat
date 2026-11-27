// rea decompile_all
// name: FUN_829058f8
// address: 0x829058f8
// body: available
// range: 0x829058f8-0x82905c43 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82905c30 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82905c40 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829058f8(undefined8 param_1,longlong param_2,ulonglong param_3,uint param_4,int param_5,
                 ulonglong param_6)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  longlong lVar4;
  int iVar7;
  undefined8 uVar5;
  undefined4 uVar8;
  int iVar9;
  ulonglong uVar6;
  int iVar10;
  int iVar11;
  longlong lVar12;
  ulonglong uVar13;
  int *piVar14;
  longlong lVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  longlong lVar18;
  longlong lVar19;
  int iVar21;
  longlong lVar20;
  
  lVar4 = FUN_82efc8d0();
  iVar11 = (int)param_3;
  if (iVar11 != 0) {
    lVar4 = param_2 * 0x1a0 + lVar4 + 0x35428;
    iVar7 = func_0x8279d3b0();
    func_0x8279c6c8();
    func_0x8279c748(1);
    uVar5 = func_0x8279c638();
    uVar8 = func_0x8279c6c8();
    func_0x8279d358(uVar5);
    iVar9 = func_0x827a9df0(0x1a00);
    if (iVar9 == 0) {
      iVar9 = 0;
    }
    else {
      lVar18 = 0xf;
      iVar21 = iVar9 + 0x104;
      do {
        *(undefined4 *)(iVar21 + -0x104) = 0;
        FUN_82efca20(iVar21 + -0x100,0,0x100);
        FUN_82efca20(iVar21,0,0x80);
        *(undefined4 *)(iVar21 + 0x80) = 0;
        *(undefined4 *)(iVar21 + 0x84) = 10;
        lVar18 = lVar18 + -1;
        *(undefined4 *)(iVar21 + 0x88) = 0xffffffff;
        *(undefined4 *)(iVar21 + 0x8c) = 0;
        *(undefined1 *)(iVar21 + 0x90) = 0;
        *(undefined1 *)(iVar21 + 0x96) = 0;
        iVar21 = iVar21 + 0x1a0;
      } while (-1 < lVar18);
    }
    lVar18 = (param_3 & 0x3fffffff) << 2;
    if (0x3fffffff < (param_3 & 0xffffffff)) {
      lVar18 = -1;
    }
    uVar6 = func_0x827a9df0(lVar18);
    lVar12 = 0;
    lVar18 = lVar4;
    uVar13 = param_6;
    if (0 < iVar11) {
LAB_82905a18:
      if (*(int *)lVar18 == 1) {
        uVar1 = ((int *)lVar18)[99];
        lVar15 = 0;
        uVar16 = lVar12 + 1;
        FUN_82efca20(uVar6,0,(param_3 & 0x3fffffff) << 2);
        if (0 < (int)uVar13) {
          piVar14 = (int *)(param_5 + 0x14);
          iVar21 = iVar9;
LAB_82905a54:
          iVar2 = *piVar14;
          uVar3 = *(uint *)(iVar2 + 0xc) >> 4;
          if ((param_4 == uVar3 / 100) && (uVar1 == uVar3 % 100)) {
            if ((int)uVar16 < iVar11) {
              lVar19 = (uVar16 & 0x3fffffff) * 4 + uVar6;
              lVar20 = uVar16 * 0x1a0 + lVar4;
              uVar17 = uVar16;
              do {
                if ((*(int *)lVar20 == 1) || (uVar1 != ((int *)lVar20)[99])) break;
                if ((*(int *)lVar19 != 1) &&
                   (iVar10 = func_0x827a0308(iVar2 + 6,lVar20 + 0x19a,6), iVar10 == 0))
                goto LAB_82905b70;
                uVar17 = uVar17 + 1;
                lVar20 = lVar20 + 0x1a0;
                lVar19 = lVar19 + 4;
              } while ((int)uVar17 < iVar11);
            }
            if ((int)uVar16 < iVar11) {
              lVar19 = (uVar16 & 0x3fffffff) * 4 + uVar6;
              lVar20 = uVar16 * 0x1a0 + lVar4;
              uVar17 = uVar16;
              do {
                if ((*(int *)lVar20 == 1) || (uVar1 != ((int *)lVar20)[99])) break;
                if ((*(int *)lVar19 != 1) &&
                   (iVar10 = func_0x827a0308(iVar2,lVar20 + 0x194,6), iVar10 == 0))
                goto LAB_82905b70;
                uVar17 = uVar17 + 1;
                lVar20 = lVar20 + 0x1a0;
                lVar19 = lVar19 + 4;
              } while ((int)uVar17 < iVar11);
            }
          }
          goto LAB_82905b90;
        }
      }
      goto LAB_82905bd4;
    }
LAB_82905be8:
    if ((uVar6 & 0xffffffff) != 0) {
      func_0x8279dfd0(uVar6,2);
    }
    if (iVar9 != 0) {
      func_0x8279dfd0(iVar9,2);
    }
    func_0x8279d358(uVar8);
    if (iVar7 == 0) {
      if (iVar7 == 0) {
        func_0x8279c748(1);
        FUN_82efc920();
        return;
      }
    }
    else {
      func_0x8279c748(0);
    }
  }
  FUN_82efc920();
  return;
LAB_82905b70:
  FUN_82efcac0(iVar21,lVar20,0x1a0);
  iVar21 = iVar21 + 0x1a0;
  lVar15 = lVar15 + 1;
  *(undefined4 *)((int)((uVar17 & 0xffffffff) << 2) + (int)uVar6) = 1;
LAB_82905b90:
  uVar13 = uVar13 - 1;
  piVar14 = piVar14 + 9;
  if (uVar13 == 0) goto code_r0x82905b9c;
  goto LAB_82905a54;
code_r0x82905b9c:
  if (0 < (int)lVar15) {
    lVar19 = uVar16 * 0x1a0 + lVar4;
    iVar21 = iVar9;
    do {
      FUN_82efcac0(lVar19,iVar21,0x1a0);
      lVar15 = lVar15 + -1;
      lVar19 = lVar19 + 0x1a0;
      iVar21 = iVar21 + 0x1a0;
    } while (lVar15 != 0);
  }
LAB_82905bd4:
  lVar12 = lVar12 + 1;
  if (iVar11 <= (int)lVar12) goto LAB_82905be8;
  lVar18 = lVar18 + 0x1a0;
  uVar13 = param_6 & 0xffffffff;
  goto LAB_82905a18;
}

