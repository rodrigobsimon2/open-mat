// rea decompile_all
// name: FUN_82d7e448
// address: 0x82d7e448
// body: available
// range: 0x82d7e448-0x82d7e65b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4814cb857058185a22eb49be90e629e7ddcb11db2fcdb8d94d8ae4915f48d955
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_slots_probe/seeds.tsv (sha256 95bcb7ac0b9f251526f20d963c14b96ab1ff868ca5c948c6925287ee7e2eca90: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d7e448(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char cVar6;
  int iVar4;
  int iVar5;
  longlong lVar7;
  longlong lVar8;
  ulonglong uVar9;
  int *piVar10;
  longlong lVar11;
  uint *puVar12;
  
  iVar1 = FUN_82efc8e8();
  if (*(int *)(iVar1 + 0x6f30) == 0) {
    return;
  }
  if ((int)param_2 < 0) {
    return;
  }
  if (1 < (int)param_2) {
    return;
  }
  lVar8 = -1;
  uVar9 = 0;
  iVar3 = -1;
  iVar2 = func_0x82ba4bd8();
  if (iVar2 != 0) {
    iVar3 = func_0x82ba4bd8(iVar1);
    iVar3 = *(int *)(iVar3 + 0x4c4);
  }
  iVar2 = *(int *)(iVar1 + 0x6ee4);
  if (iVar2 != 0) {
    lVar7 = (param_2 + 0x1d4 + (param_2 + 0x1d4 & 0x7fffffff) * 2 & 0x3fffffff) * 4;
    iVar4 = (int)lVar7;
    iVar5 = *(int *)(iVar4 + iVar2);
    if (iVar5 != 0) {
      if ((iVar5 == 4) && (iVar3 != 0x10)) {
        *(undefined4 *)(iVar4 + iVar2) = 1;
      }
      lVar8 = 0x10;
      uVar9 = (ulonglong)*(uint *)(iVar1 + 0x6ee4) + lVar7;
    }
  }
  lVar7 = 0;
  puVar12 = (uint *)(iVar1 + 0x6eec);
  iVar2 = iVar1 + 0x56b4;
  lVar11 = (param_2 + 0x1d4 + (param_2 + 0x1d4 & 0x7fffffff) * 2 & 0x3fffffff) * 4;
  do {
    iVar5 = (int)lVar11;
    if ((*(int *)(*puVar12 + iVar5) == 4) && (iVar3 != (int)lVar7)) {
      *(undefined4 *)(*puVar12 + iVar5) = 1;
    }
    cVar6 = func_0x82904660(iVar2);
    if (cVar6 == '\0') {
      iVar4 = func_0x82e30730(*(undefined4 *)(iVar1 + 0x6f30),param_2);
      if (iVar4 != (int)lVar7) {
        iVar4 = *puVar12 + iVar5;
        *(undefined4 *)(*puVar12 + iVar5) = 0;
        *(undefined4 *)(iVar4 + 4) = 0xffffffff;
        *(undefined4 *)(iVar4 + 8) = 0;
      }
    }
    else {
      iVar4 = func_0x82b9ed88(iVar1,lVar7,0,0);
      if ((iVar4 != 0) && (iVar5 = *(int *)(*puVar12 + iVar5), iVar5 != 0)) {
        if ((iVar5 == 1) || (iVar5 == 4)) {
          func_0x82b98d58(iVar1,lVar7);
          iVar5 = func_0x82e307d0(*(undefined4 *)(iVar1 + 0x6f30),
                                  *(undefined4 *)
                                   ((int)((param_2 + (param_2 & 0x7fffffff) * 2 & 0xffffffff) << 2)
                                    + *puVar12 + 0x15f4));
          if (iVar5 == 0) goto LAB_82d7e5e8;
        }
        uVar9 = (ulonglong)*puVar12 + lVar11;
        lVar8 = lVar7;
      }
    }
LAB_82d7e5e8:
    lVar7 = lVar7 + 1;
    puVar12 = puVar12 + 1;
    iVar2 = iVar2 + 0x50;
    if (0xf < (int)lVar7) {
      if (((uVar9 & 0xffffffff) != 0) && ((int)lVar8 != -1)) {
        piVar10 = (int *)uVar9;
        iVar3 = *piVar10;
        if ((iVar3 == 1) || (iVar3 == 4)) {
          func_0x82e30a48(*(undefined4 *)(iVar1 + 0x6f30),piVar10[1],lVar8,piVar10[2]);
          return;
        }
        if (iVar3 == 3) {
          return;
        }
      }
      func_0x82e30610(*(undefined4 *)(iVar1 + 0x6f30),param_2,1);
      return;
    }
  } while( true );
}

