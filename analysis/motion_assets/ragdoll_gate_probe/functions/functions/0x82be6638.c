// rea decompile_all
// name: FUN_82be6638
// address: 0x82be6638
// body: available
// range: 0x82be6638-0x82be671f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be6638(void)

{
  float fVar1;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  longlong lVar7;
  float *pfVar8;
  longlong lVar9;
  double dVar10;
  undefined4 uStack_54;
  float local_50;
  float local_4c;
  undefined4 local_48;
  
  iVar3 = FUN_82efc908();
  pfVar8 = (float *)(iVar3 + 0x180);
  lVar7 = 0x1b;
  dVar10 = 0.0;
  do {
    fVar1 = pfVar8[-0x1b];
    if (fVar1 != -NAN) {
      uVar4 = (ulonglong)*(uint *)(*(int *)(*(int *)(iVar3 + 0xc) + 0x20) + (int)fVar1 * 4) - 1;
      if ((-1 < (longlong)uVar4) &&
         (*(int *)((int)((uVar4 & 0xffffffff) << 2) + *(int *)(*(int *)(iVar3 + 0xc) + 0x14)) != 0))
      {
        local_50 = (float)dVar10;
        local_4c = (float)dVar10;
        puVar5 = &uStack_54;
        local_48 = 0xffffffff;
        puVar6 = (undefined4 *)((int)fVar1 * 0x20 + *(int *)(iVar3 + 0x34) + -4);
        lVar9 = 8;
        do {
          puVar6 = puVar6 + 1;
          puVar5 = puVar5 + 1;
          *puVar5 = *puVar6;
          lVar9 = lVar9 + -1;
        } while (lVar9 != 0);
        *pfVar8 = local_4c;
        uVar4 = (ulonglong)*(uint *)(*(int *)(*(int *)(iVar3 + 0xc) + 0x20) + (int)fVar1 * 4) - 1;
        if (-1 < (longlong)uVar4) {
          iVar2 = *(int *)((int)((uVar4 & 0xffffffff) << 2) + *(int *)(*(int *)(iVar3 + 0xc) + 0x14)
                          );
          if (iVar2 != 0) {
            func_0x82e171d8(&local_50,*(undefined4 *)(iVar2 + 0xc));
          }
        }
      }
    }
    lVar7 = lVar7 + -1;
    pfVar8 = pfVar8 + 1;
  } while (lVar7 != 0);
  return;
}

