// rea decompile_all
// name: FUN_82c36e30
// address: 0x82c36e30
// body: available
// range: 0x82c36e30-0x82c36f93 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c36e30(undefined8 param_1,longlong param_2,ulonglong param_3)

{
  ulonglong uVar1;
  undefined8 uVar2;
  int iVar4;
  ulonglong uVar3;
  int iVar5;
  int *piVar6;
  int iVar7;
  longlong lVar8;
  int iVar9;
  longlong lVar10;
  ulonglong uVar11;
  
  FUN_82efc908();
  uVar2 = func_0x8279c6c8();
  func_0x8279d358(0x15);
  lVar10 = (param_3 & 0x3fffffff) << 2;
  if (0x3fffffff < (param_3 & 0xffffffff)) {
    lVar10 = -1;
  }
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    uVar3 = func_0x8279dd90((lVar10 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar3 = func_0x8279cf88(lVar10);
  }
  if ((uVar3 & 0xffffffff) != 0) {
    iVar4 = (int)param_3;
    if (0 < iVar4) {
      lVar10 = uVar3 - 4;
      uVar11 = param_3;
      uVar1 = param_3 & 0xffffffff;
      while (uVar1 != 0) {
        lVar10 = lVar10 + 4;
        *(undefined4 *)lVar10 = 0;
        uVar11 = uVar11 - 1;
        uVar1 = uVar11;
      }
    }
    iVar7 = 0;
    if (0 < iVar4) {
      lVar10 = param_2;
      do {
        iVar9 = 0;
        piVar6 = (int *)lVar10;
        if (0 < iVar7) {
          uVar11 = uVar3;
LAB_82c36eec:
          if (*(uint *)(*(int *)uVar11 + 0x20) <= *(uint *)(*piVar6 + 0x20)) goto code_r0x82c36efc;
          if (iVar9 < iVar7) {
            iVar5 = iVar7 - iVar9;
            lVar8 = (uVar3 - param_2) + lVar10;
            do {
              *(undefined4 *)lVar8 = ((undefined4 *)lVar8)[-1];
              lVar8 = lVar8 + -4;
              iVar5 = iVar5 + -1;
            } while (iVar5 != 0);
          }
          *(int *)(iVar9 * 4 + (int)uVar3) = *piVar6;
          goto LAB_82c36f14;
        }
LAB_82c36f0c:
        *(int *)((int)(uVar3 - param_2) + (int)piVar6) = *piVar6;
LAB_82c36f14:
        iVar7 = iVar7 + 1;
        lVar10 = lVar10 + 4;
      } while (iVar7 < iVar4);
      if (0 < iVar4) {
        iVar4 = (int)param_2;
        do {
          *(undefined4 *)param_2 =
               *(undefined4 *)((int)(undefined4 *)param_2 + ((int)uVar3 - iVar4));
          param_2 = param_2 + 4;
          param_3 = param_3 - 1;
        } while (param_3 != 0);
      }
    }
    func_0x8279dfd0(uVar3,2);
  }
  func_0x8279d358(uVar2);
  return;
code_r0x82c36efc:
  iVar9 = iVar9 + 1;
  uVar11 = uVar11 + 4;
  if (iVar7 <= iVar9) goto LAB_82c36f0c;
  goto LAB_82c36eec;
}

