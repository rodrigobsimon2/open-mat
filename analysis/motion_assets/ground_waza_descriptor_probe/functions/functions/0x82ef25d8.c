// rea decompile_all
// name: FUN_82ef25d8
// address: 0x82ef25d8
// body: available
// range: 0x82ef25d8-0x82ef2713 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dacfc6ee1495cbdaf89b904a2f3825f5a7299de0a46c8823bf648ee992a7d757
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_waza_descriptor_probe/seeds.tsv (sha256 4944f4d562097e3e8b0d235d22cba55ac9c84dd473f4688d36f2c33b942c5a0f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82ef25d8(undefined8 param_1,int *param_2,int param_3,longlong param_4)

{
  undefined8 uVar1;
  ulonglong uVar2;
  int *piVar3;
  ulonglong uVar4;
  undefined1 *puVar5;
  undefined *puVar6;
  int iVar7;
  longlong lVar8;
  undefined1 uStack_31;
  char local_30 [48];
  
  uVar1 = FUN_82efc90c();
  puVar5 = &uStack_31;
  lVar8 = 7;
  puVar6 = &UNK_82100b53;
  do {
    puVar6 = puVar6 + 1;
    puVar5 = puVar5 + 1;
    *puVar5 = *puVar6;
    lVar8 = lVar8 + -1;
  } while (lVar8 != 0);
  local_30[0] = *(char *)param_2;
  local_30[1] = *(undefined1 *)((int)param_2 + 1);
  local_30[2] = *(undefined1 *)((int)param_2 + 2);
  local_30[3] = (char)*param_2;
  uVar2 = func_0x82ef1738(uVar1,local_30);
  if ((uVar2 & 0xffffffff) != 0) {
    uVar4 = ((ulonglong)*(uint *)param_4 & 0x7ffffff) * 0x20 + param_4 + 4;
    if ((uVar2 & 0xffffffff) != (uVar4 & 0xffffffff)) {
      while (piVar3 = (int *)uVar2, *param_2 == *piVar3) {
        iVar7 = 0;
        while ((local_30 + iVar7)[param_3 - (int)local_30] == local_30[iVar7]) {
          iVar7 = iVar7 + 1;
          if (5 < iVar7) {
            if (piVar3[6] != 0) {
              return uVar2;
            }
            if (piVar3[7] == 0) {
              return 0;
            }
            return uVar2;
          }
        }
        uVar2 = uVar2 + 0x20;
        if ((uVar2 & 0xffffffff) == (uVar4 & 0xffffffff)) {
          return 0;
        }
      }
    }
  }
  return 0;
}

