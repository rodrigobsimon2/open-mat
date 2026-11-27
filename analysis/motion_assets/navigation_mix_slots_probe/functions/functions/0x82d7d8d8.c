// rea decompile_all
// name: FUN_82d7d8d8
// address: 0x82d7d8d8
// body: available
// range: 0x82d7d8d8-0x82d7db83 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4814cb857058185a22eb49be90e629e7ddcb11db2fcdb8d94d8ae4915f48d955
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_slots_probe/seeds.tsv (sha256 95bcb7ac0b9f251526f20d963c14b96ab1ff868ca5c948c6925287ee7e2eca90: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d7d8d8(void)

{
  int iVar1;
  bool bVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  int *piVar10;
  longlong lVar11;
  longlong lVar12;
  int *piVar13;
  int *piVar14;
  longlong lVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  
  iVar4 = FUN_82efc8dc();
  iVar8 = 0x2d0;
  dVar17 = -0.125;
  iVar7 = 0;
  dVar18 = 0.0;
  piVar10 = (int *)(iVar4 + 0x3f70);
  do {
    if ((-1 < iVar7) && (iVar7 < 4)) {
      iVar1 = *(int *)(iVar4 + 0x6ee4);
      lVar11 = -1;
      piVar13 = (int *)0x0;
      piVar9 = (int *)0x0;
      if ((iVar1 != 0) && (dVar16 = (double)*(float *)(iVar8 + iVar1 + 0xc), dVar16 != dVar18)) {
        piVar5 = (int *)(iVar8 + iVar1);
        if (*piVar5 == -1) {
          if (dVar16 < dVar18) {
            piVar9 = piVar5;
          }
        }
        else {
          lVar11 = 0x10;
          piVar13 = piVar5;
        }
      }
      lVar15 = 0;
      piVar5 = (int *)(iVar4 + 0x6eec);
      piVar14 = (int *)(iVar4 + 0x56b4);
      do {
        if (piVar14[1] == 1) {
          if ((DAT_8335645c & 1) == 0) {
            DAT_83356458 = -1;
            DAT_8335645c = DAT_8335645c | 1;
          }
          if (*piVar14 == DAT_83356458) goto LAB_82d7d9c8;
LAB_82d7d9f4:
          bVar2 = true;
        }
        else {
LAB_82d7d9c8:
          if (((piVar14[1] == 2) && (*piVar14 != -1)) || ((piVar14[1] == 3 && (*piVar14 != 0))))
          goto LAB_82d7d9f4;
          bVar2 = false;
        }
        lVar12 = lVar11;
        piVar3 = piVar13;
        if (((((bVar2) && (dVar16 = (double)func_0x82b98d58(iVar4,lVar15), dVar18 < dVar16)) &&
             (iVar1 = *piVar5, iVar1 != 0)) &&
            ((dVar16 = (double)*(float *)(iVar8 + iVar1 + 0xc), dVar16 != dVar18 &&
             (piVar6 = (int *)(iVar8 + iVar1), lVar12 = lVar15, piVar3 = piVar6, *piVar6 == -1))))
           && ((lVar12 = lVar11, piVar3 = piVar13, dVar16 < dVar18 &&
               ((piVar9 == (int *)0x0 || (dVar16 < (double)(float)piVar9[3])))))) {
          piVar9 = piVar6;
        }
        piVar13 = piVar3;
        lVar15 = lVar15 + 1;
        piVar5 = piVar5 + 1;
        piVar14 = piVar14 + 0x14;
        lVar11 = lVar12;
      } while ((int)lVar15 < 0x10);
      if (piVar13 != (int *)0x0) {
        bVar2 = false;
        if (((*piVar13 != piVar10[1]) || (piVar13[1] != piVar10[2])) || (piVar13[2] != piVar10[3]))
        {
          bVar2 = true;
        }
        if ((int)lVar12 == 0x10) {
          if (*piVar10 != 0x10) {
LAB_82d7daec:
            bVar2 = true;
          }
        }
        else if (*piVar10 == 0x10) goto LAB_82d7daec;
        *piVar10 = (int)lVar12;
        piVar5 = piVar13 + -1;
        lVar11 = 6;
        piVar14 = piVar10;
        do {
          piVar5 = piVar5 + 1;
          piVar14 = piVar14 + 1;
          *piVar14 = *piVar5;
          lVar11 = lVar11 + -1;
        } while (lVar11 != 0);
        if (bVar2) {
          piVar10[0x14] = 0;
        }
      }
      if (piVar9 != (int *)0x0) {
        piVar10[4] = piVar9[3];
      }
      if (((piVar13 == (int *)0x0) && (piVar9 == (int *)0x0)) &&
         ((dVar16 = (double)(float)piVar10[4], dVar16 != dVar18 &&
          ((piVar10[0x15] = 1, dVar18 < dVar16 || (dVar16 < dVar17)))))) {
        piVar10[4] = (int)(float)dVar17;
      }
    }
    iVar8 = iVar8 + 0x18;
    iVar7 = iVar7 + 1;
    piVar10 = piVar10 + 0x18;
    if (0x32f < iVar8) {
      return;
    }
  } while( true );
}

