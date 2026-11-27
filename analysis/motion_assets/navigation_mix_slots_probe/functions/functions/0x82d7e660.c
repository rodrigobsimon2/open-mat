// rea decompile_all
// name: FUN_82d7e660
// address: 0x82d7e660
// body: available
// range: 0x82d7e660-0x82d7e85b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4814cb857058185a22eb49be90e629e7ddcb11db2fcdb8d94d8ae4915f48d955
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_slots_probe/seeds.tsv (sha256 95bcb7ac0b9f251526f20d963c14b96ab1ff868ca5c948c6925287ee7e2eca90: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d7e660(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char cVar5;
  int iVar4;
  longlong lVar6;
  longlong lVar7;
  int *piVar8;
  longlong lVar9;
  int *piVar10;
  int iVar11;
  
  iVar1 = FUN_82efc8e8();
  iVar11 = 0x15f0;
  lVar6 = 0;
  do {
    if (((*(int *)(iVar1 + 0x6f30) != 0) && (-1 < (int)lVar6)) && ((int)lVar6 < 2)) {
      lVar7 = -1;
      piVar8 = (int *)0x0;
      iVar3 = -1;
      iVar2 = func_0x82ba4bd8(iVar1);
      if (iVar2 != 0) {
        iVar3 = func_0x82ba4bd8(iVar1);
        iVar3 = *(int *)(iVar3 + 0x4c4);
      }
      iVar2 = *(int *)(iVar1 + 0x6ee4);
      if ((iVar2 != 0) && (*(int *)(iVar11 + iVar2) != 0)) {
        if ((*(int *)(iVar11 + iVar2) == 4) && (iVar3 != 0x10)) {
          *(undefined4 *)(iVar11 + iVar2) = 1;
        }
        lVar7 = 0x10;
        piVar8 = (int *)(*(int *)(iVar1 + 0x6ee4) + iVar11);
      }
      lVar9 = 0;
      piVar10 = (int *)(iVar1 + 0x6eec);
      iVar2 = iVar1 + 0x56b4;
      do {
        if ((*(int *)(*piVar10 + iVar11) == 4) && (iVar3 != (int)lVar9)) {
          *(undefined4 *)(*piVar10 + iVar11) = 1;
        }
        cVar5 = func_0x82904660(iVar2);
        if (cVar5 == '\0') {
          iVar4 = func_0x82e30730(*(undefined4 *)(iVar1 + 0x6f30),lVar6);
          if (iVar4 != (int)lVar9) {
            iVar4 = *piVar10 + iVar11;
            *(undefined4 *)(*piVar10 + iVar11) = 0;
            *(undefined4 *)(iVar4 + 4) = 0xffffffff;
            *(undefined4 *)(iVar4 + 8) = 0;
          }
        }
        else {
          iVar4 = func_0x82b9ed88(iVar1,lVar9,0,0);
          if (iVar4 != 0) {
            iVar4 = *(int *)(*piVar10 + iVar11);
            if (iVar4 != 0) {
              if ((iVar4 == 1) || (iVar4 == 4)) {
                func_0x82b98d58(iVar1,lVar9);
                iVar4 = func_0x82e307d0(*(undefined4 *)(iVar1 + 0x6f30),
                                        *(undefined4 *)(*piVar10 + iVar11 + 4));
                if (iVar4 == 0) goto LAB_82d7e7dc;
              }
              piVar8 = (int *)(*piVar10 + iVar11);
              lVar7 = lVar9;
            }
          }
        }
LAB_82d7e7dc:
        lVar9 = lVar9 + 1;
        piVar10 = piVar10 + 1;
        iVar2 = iVar2 + 0x50;
      } while ((int)lVar9 < 0x10);
      if ((piVar8 == (int *)0x0) || ((int)lVar7 == -1)) {
LAB_82d7e834:
        func_0x82e30610(*(undefined4 *)(iVar1 + 0x6f30),lVar6,1);
      }
      else {
        iVar3 = *piVar8;
        if ((iVar3 == 1) || (iVar3 == 4)) {
          func_0x82e30a48(*(undefined4 *)(iVar1 + 0x6f30),piVar8[1],lVar7,piVar8[2]);
        }
        else if (iVar3 != 3) goto LAB_82d7e834;
      }
    }
    iVar11 = iVar11 + 0xc;
    lVar6 = lVar6 + 1;
    if (0x1607 < iVar11) {
      return;
    }
  } while( true );
}

