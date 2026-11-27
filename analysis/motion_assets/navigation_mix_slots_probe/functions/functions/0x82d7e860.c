// rea decompile_all
// name: FUN_82d7e860
// address: 0x82d7e860
// body: available
// range: 0x82d7e860-0x82d7eb5f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4814cb857058185a22eb49be90e629e7ddcb11db2fcdb8d94d8ae4915f48d955
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_slots_probe/seeds.tsv (sha256 95bcb7ac0b9f251526f20d963c14b96ab1ff868ca5c948c6925287ee7e2eca90: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d7e860(undefined8 param_1,ulonglong param_2,undefined8 param_3)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  char cVar6;
  int iVar5;
  int iVar7;
  undefined4 *puVar8;
  int *piVar9;
  int iVar10;
  longlong lVar11;
  longlong lVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  
  iVar3 = FUN_82efc8e8();
  if (((*(int *)(iVar3 + 0x6ee0) != 0) && (iVar7 = (int)param_2, -1 < iVar7)) && (iVar7 < 6)) {
    iVar4 = *(int *)(iVar3 + 0x6ee4);
    iVar10 = 0;
    dVar14 = 1.0;
    lVar11 = -1;
    dVar15 = 0.0;
    bVar2 = true;
    if ((iVar4 != 0) &&
       (iVar1 = (int)((param_2 + 0x2fa & 0xffffffff) << 2), *(int *)(iVar1 + iVar4) != 0)) {
      iVar5 = *(int *)(iVar3 + 0x6ee4);
      lVar11 = 0x10;
      iVar10 = *(int *)(iVar5 + iVar1);
      dVar13 = (double)(*(float *)(iVar5 + 0x1d4) + *(float *)(iVar5 + 0x1d0));
      if (dVar13 < 0.0) {
        dVar13 = dVar15;
      }
      if (((dVar13 < (double)*(float *)(iVar5 + 0x1cc)) &&
          ((float)(dVar13 / (double)*(float *)(iVar5 + 0x1cc)) < 1.0)) ||
         ((iVar4 = func_0x82c1e0b8(0,iVar4,0x12,param_3,0), iVar4 != 0 &&
          (*(float *)(*(int *)(iVar3 + 0x6ee4) + 0x30) - (float)*(ushort *)(iVar4 + 2) <=
           (float)(longlong)*(int *)(iVar4 + 4))))) {
        bVar2 = false;
      }
    }
    lVar12 = 0;
    iVar4 = iVar3 + 0x56b4;
    piVar9 = (int *)(iVar3 + 0x6eec);
    do {
      iVar1 = *piVar9;
      if (iVar1 != 0) {
        cVar6 = func_0x82904660(iVar4);
        if (((cVar6 == '\0') || (dVar13 = (double)func_0x82b98d58(iVar3,lVar12), dVar13 <= dVar15))
           || (iVar5 = *(int *)((int)((param_2 + 0x2fa & 0xffffffff) << 2) + iVar1), iVar5 == 0)) {
          if (*(int *)((int)((param_2 + 0x2fa & 0xffffffff) << 2) + iVar1) == 1) {
            bVar2 = true;
            iVar10 = 2;
            lVar11 = lVar12;
          }
        }
        else {
          bVar2 = true;
          lVar11 = lVar12;
          iVar10 = iVar5;
          if (iVar5 == 1) {
            dVar13 = (double)(*(float *)(iVar1 + 0x1d4) + *(float *)(iVar1 + 0x1d0));
            if (dVar13 < 0.0) {
              dVar13 = dVar15;
            }
            if (((double)*(float *)(iVar1 + 0x1cc) <= dVar13) ||
               (dVar14 <= (double)(float)(dVar13 / (double)*(float *)(iVar1 + 0x1cc)))) {
              iVar5 = func_0x82c1e0b8(dVar15,iVar1,0x12,param_3,0);
              if ((iVar5 != 0) &&
                 (*(float *)(iVar1 + 0x30) - (float)*(ushort *)(iVar5 + 2) <=
                  (float)(longlong)*(int *)(iVar5 + 4))) {
                bVar2 = false;
              }
            }
            else {
              bVar2 = false;
            }
          }
        }
      }
      lVar12 = lVar12 + 1;
      piVar9 = piVar9 + 1;
      iVar4 = iVar4 + 0x50;
    } while ((int)lVar12 < 0x10);
    if (iVar10 == 1) {
      if (((bVar2) && ((int)lVar11 != -1)) &&
         (iVar4 = func_0x82e72030(*(undefined4 *)(iVar3 + 0x6ee0),param_2), iVar4 == 0)) {
        iVar4 = (iVar7 + 0x40f) * 0x10;
        iVar7 = iVar4 + iVar3;
        *(undefined4 *)(iVar4 + iVar3) = 0xffffffff;
        *(undefined4 *)(iVar7 + 4) = 0;
        *(undefined4 *)(iVar7 + 8) = 0;
        *(undefined4 *)(iVar7 + 0xc) = 2;
        *(int *)(iVar4 + iVar3) = (int)lVar11;
        *(undefined4 *)((int)((param_2 & 0xffffffff) << 4) + iVar3 + 0x40f4) = 1;
      }
    }
    else {
      iVar4 = func_0x82e72030(*(undefined4 *)(iVar3 + 0x6ee0),param_2);
      if (iVar4 != 0) {
        func_0x82e721d8(*(undefined4 *)(iVar3 + 0x6ee0),param_2);
        puVar8 = (undefined4 *)((iVar7 + 0x40f) * 0x10 + iVar3);
        *puVar8 = 0xffffffff;
        puVar8[1] = 0;
        puVar8[2] = 0;
        puVar8[3] = 2;
      }
    }
  }
  return;
}

