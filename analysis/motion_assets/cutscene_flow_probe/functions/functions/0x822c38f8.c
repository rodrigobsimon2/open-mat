// rea decompile_all
// name: FUN_822c38f8
// address: 0x822c38f8
// body: available
// range: 0x822c38f8-0x822c3b3f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_822c38f8(undefined8 param_1,longlong param_2,longlong param_3,int param_4)

{
  float fVar1;
  int iVar4;
  longlong lVar2;
  ulonglong uVar3;
  int iVar5;
  bool bVar6;
  ulonglong uVar7;
  bool bVar8;
  
  iVar4 = FUN_82efc90c();
  if (((((int)param_2 < 0) || (1 < (int)param_2)) || ((int)param_3 < 0)) || (1 < (int)param_3)) {
    lVar2 = -1;
  }
  else {
    fVar1 = *(float *)((int)((param_2 + 0x47U & 0xffffffff) << 2) + iVar4) -
            *(float *)((int)((param_3 + 0x47U & 0xffffffff) << 2) + iVar4);
    uVar7 = -(ulonglong)(param_2 != 0) & 100;
    bVar8 = 0.0 <= fVar1;
    if (!bVar8) {
      fVar1 = -fVar1;
    }
    if (fVar1 < (float)(longlong)*(int *)(iVar4 + 0x100)) {
      if (fVar1 < (float)(longlong)*(int *)(iVar4 + 0x104)) {
        if (fVar1 < (float)(longlong)*(int *)(iVar4 + 0x108)) {
          if ((param_4 == 0) || (iVar5 = func_0x822c2f98(iVar4), iVar5 == 0)) {
            uVar3 = func_0x82ecf7e8(0x16,0);
            return ((ulonglong)(uVar3 + ((uVar3 & 0xffffffff) / 100) * -100 < 0x47) ^ 1) + 2 + uVar7
            ;
          }
          if ((*(int *)((int)((param_2 + 0x43U & 0xffffffff) << 2) + iVar4) != 0) &&
             (*(int *)((int)((param_3 + 0x43U & 0xffffffff) << 2) + iVar4) != 0)) {
            return 0xc9;
          }
          return 200;
        }
        uVar3 = func_0x82ecf7e8(0x16,0);
        bVar6 = 0x46 < uVar3 + ((uVar3 & 0xffffffff) / 100) * -100;
      }
      else {
        uVar3 = func_0x82ecf7e8(0x16,0);
        bVar6 = 0x46 < uVar3 + ((uVar3 & 0xffffffff) / 100) * -100;
        if (!bVar8) {
          return (-(ulonglong)bVar6 & 2) + uVar7;
        }
      }
      lVar2 = (ulonglong)!bVar6 + 1 + uVar7;
    }
    else {
      lVar2 = (-(ulonglong)bVar8 & 3) + uVar7;
    }
  }
  return lVar2;
}

