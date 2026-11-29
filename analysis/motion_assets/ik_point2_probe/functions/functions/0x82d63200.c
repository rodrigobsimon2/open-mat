// rea decompile_all
// name: FUN_82d63200
// address: 0x82d63200
// body: available
// range: 0x82d63200-0x82d633f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ee2722f7270572a97a7a9d3ea8d2a63d2fa3a03296b9497cec0faf7c9b4049be
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d633f4 to 0x82efc928 FUN_82efc928 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ik_point2_probe/seeds.tsv (sha256 5acc66f1e74851eb84a8a23c824384cf9ffc65a01c4ce784cd97e8ca9e753cf5: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d63200(undefined8 param_1,ulonglong param_2,int param_3)

{
  int iVar1;
  int *piVar2;
  undefined2 *puVar3;
  int iVar4;
  int iVar5;
  undefined2 *puVar6;
  int iVar7;
  int iVar8;
  undefined2 *puVar9;
  int iVar10;
  int *piVar11;
  int iVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  longlong lVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  
  piVar2 = (int *)FUN_82efc8d8();
  iVar8 = (int)param_2;
  *piVar2 = iVar8;
  piVar2[1] = param_3;
  piVar2[2] = 0;
  if (((param_2 & 0xffffffff) != 0) && (param_3 == 0)) {
    iVar1 = *(int *)(iVar8 + 0x14);
    iVar8 = *(int *)(iVar8 + 0x30);
    uVar13 = 0x80;
    puVar3 = (undefined2 *)func_0x827a9df0(0x100);
    iVar4 = func_0x827a9df0(0x168);
    piVar2[1] = iVar4;
    iVar4 = -2;
    piVar2[2] = 1;
    iVar10 = 0;
    do {
      uVar14 = 0;
      iVar7 = 0;
      if (iVar8 < 1) {
LAB_82d633c0:
        *(undefined4 *)(iVar10 + piVar2[1]) = 0;
      }
      else {
        iVar12 = 0;
        piVar11 = (int *)(iVar1 + 0x18);
        uVar16 = uVar13;
        do {
          uVar13 = uVar16;
          puVar6 = puVar3;
          if (*piVar11 == iVar4) {
            uVar14 = uVar14 + 1;
            *(short *)(iVar12 + (int)puVar3) = (short)iVar7 + 1;
            iVar12 = iVar12 + 2;
            if ((int)uVar16 <= (int)uVar14) {
              uVar13 = (uVar16 & 0x7fffffff) << 1;
              lVar15 = (uVar13 & 0x7fffffff) << 1;
              if (0x7fffffff < uVar13) {
                lVar15 = -1;
              }
              iVar5 = func_0x8279d3b0();
              if (iVar5 == 0) {
                puVar6 = (undefined2 *)func_0x8279dd90((lVar15 + 0xfU & 0xffffffff) >> 4,2);
              }
              else {
                puVar6 = (undefined2 *)func_0x8279cf88(lVar15);
              }
              if (0 < (int)uVar16) {
                puVar9 = puVar6;
                do {
                  *puVar9 = *(undefined2 *)(((int)puVar3 - (int)puVar6) + (int)puVar9);
                  puVar9 = puVar9 + 1;
                  uVar16 = uVar16 - 1;
                } while (uVar16 != 0);
              }
              if (puVar3 != (undefined2 *)0x0) {
                func_0x8279dfd0(puVar3,2);
              }
            }
          }
          puVar3 = puVar6;
          iVar7 = iVar7 + 1;
          piVar11 = piVar11 + 0xb;
          uVar16 = uVar13;
        } while (iVar7 < iVar8);
        if ((int)uVar14 < 1) goto LAB_82d633c0;
        lVar15 = (uVar14 + 1 & 0x7fffffff) << 1;
        if (0x7fffffff < (uVar14 + 1 & 0xffffffff)) {
          lVar15 = -1;
        }
        iVar7 = func_0x8279d3b0();
        if (iVar7 == 0) {
          puVar6 = (undefined2 *)func_0x8279dd90((lVar15 + 0xfU & 0xffffffff) >> 4,2);
        }
        else {
          puVar6 = (undefined2 *)func_0x8279cf88(lVar15);
        }
        uVar16 = 0;
        if (0 < (int)uVar14) {
          uVar17 = uVar14;
          puVar9 = puVar6;
          do {
            *puVar9 = *(undefined2 *)(((int)puVar3 - (int)puVar6) + (int)puVar9);
            puVar9 = puVar9 + 1;
            uVar17 = uVar17 - 1;
            uVar16 = uVar14;
          } while (uVar17 != 0);
        }
        *(undefined2 *)((int)((uVar16 & 0xffffffff) << 1) + (int)puVar6) = 0;
        *(undefined2 **)(iVar10 + piVar2[1]) = puVar6;
      }
      iVar10 = iVar10 + 4;
      iVar4 = iVar4 + 1;
    } while (iVar10 < 0x168);
    if (puVar3 != (undefined2 *)0x0) {
      func_0x8279dfd0(puVar3,2);
    }
  }
  FUN_82efc928(piVar2);
  return;
}

