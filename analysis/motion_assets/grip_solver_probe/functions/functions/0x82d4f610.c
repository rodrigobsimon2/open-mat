// rea decompile_all
// name: FUN_82d4f610
// address: 0x82d4f610
// body: available
// range: 0x82d4f610-0x82d4f7ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d4f7fc to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d4f610(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined8 uVar5;
  uint uVar6;
  uint uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  longlong lVar11;
  int *piVar12;
  int *piVar13;
  double dVar14;
  double dVar15;
  
  iVar3 = FUN_82efc8e8();
  uVar8 = 0;
  dVar15 = 0.0;
  do {
    if (*(int *)(iVar3 + 0x6f30) == 0) {
LAB_82d4f678:
      iVar4 = func_0x82b57268(iVar3,2);
      if (iVar4 == 0) {
        iVar4 = (int)((uVar8 + 0x10a & 0xffffffff) << 4);
        uVar6 = *(uint *)(*(int *)(iVar3 + 0x6ee4) + iVar4);
        uVar9 = 0xffffffffffffffff;
        if (uVar6 != 0xffffffff) {
          uVar9 = (ulonglong)uVar6;
        }
        iVar2 = (int)((uVar8 & 0xffffffff) << 4);
        uVar6 = *(uint *)(iVar2 + *(int *)(iVar3 + 0x6ee4) + 0x10a4);
        uVar10 = 0xffffffffffffffff;
        if (uVar6 != 0xffffffff) {
          uVar10 = (ulonglong)uVar6;
        }
        lVar11 = 0;
        piVar12 = (int *)(iVar3 + 0x6eec);
        piVar13 = (int *)(iVar3 + 0x56b4);
        do {
          if (piVar13[1] == 1) {
            if ((uRam8335645c & 1) == 0) {
              iRam83356458 = -1;
              uRam8335645c = uRam8335645c | 1;
            }
            if (*piVar13 == iRam83356458) goto LAB_82d4f714;
LAB_82d4f740:
            bVar1 = true;
          }
          else {
LAB_82d4f714:
            if (((piVar13[1] == 2) && (*piVar13 != -1)) || ((piVar13[1] == 3 && (*piVar13 != 0))))
            goto LAB_82d4f740;
            bVar1 = false;
          }
          if ((bVar1) && (dVar14 = (double)func_0x82b98d58(iVar3,lVar11), dVar15 < dVar14)) {
            uVar6 = *(uint *)(*piVar12 + iVar4);
            if (uVar6 != 0xffffffff) {
              uVar9 = (ulonglong)uVar6;
            }
            uVar6 = *(uint *)(*piVar12 + iVar2 + 0x10a4);
            if (uVar6 != 0xffffffff) {
              uVar10 = (ulonglong)uVar6;
            }
          }
          lVar11 = lVar11 + 1;
          piVar12 = piVar12 + 1;
          piVar13 = piVar13 + 0x14;
        } while ((int)lVar11 < 0x10);
        uVar7 = -(uint)(uVar9 != 0xffffffffffffffff) & (uint)uVar9;
        uVar6 = -(uint)(uVar10 != 0xffffffffffffffff) & (uint)uVar10;
      }
      else {
        uVar7 = 1;
        uVar6 = 1;
      }
      *(uint *)((int)((uVar8 + 0x2fcc & 0xffffffff) << 2) + *(int *)(iVar3 + 0xbb4)) = uVar7;
      *(uint *)((int)((uVar8 + 0x2fd0 & 0xffffffff) << 2) + *(int *)(iVar3 + 0xbb4)) = uVar6;
    }
    else {
      if ((int)uVar8 == 0) {
        uVar5 = 1;
      }
      else {
        if ((int)uVar8 != 1) goto LAB_82d4f678;
        uVar5 = 0;
      }
      iVar4 = func_0x82e306b8(*(int *)(iVar3 + 0x6f30),uVar5);
      if (iVar4 == 0) goto LAB_82d4f678;
    }
    uVar8 = uVar8 + 1;
    if (1 < (int)uVar8) {
      FUN_82efc938();
      return;
    }
  } while( true );
}

