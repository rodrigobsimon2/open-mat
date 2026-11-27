// rea decompile_all
// name: FUN_82ef2830
// address: 0x82ef2830
// body: available
// range: 0x82ef2830-0x82ef29af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dacfc6ee1495cbdaf89b904a2f3825f5a7299de0a46c8823bf648ee992a7d757
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_waza_descriptor_probe/seeds.tsv (sha256 4944f4d562097e3e8b0d235d22cba55ac9c84dd473f4688d36f2c33b942c5a0f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82ef2830(undefined8 param_1,int *param_2,int param_3,longlong param_4)

{
  char cVar1;
  int *piVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  undefined1 *puVar6;
  undefined *puVar7;
  int iVar8;
  longlong lVar9;
  undefined1 uStack_41;
  int local_40;
  short local_3c;
  
  uVar3 = FUN_82efc904();
  puVar6 = &uStack_41;
  lVar9 = 7;
  puVar7 = &UNK_82100b53;
  do {
    puVar7 = puVar7 + 1;
    puVar6 = puVar6 + 1;
    *puVar6 = *puVar7;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  local_40 = *param_2;
  uVar4 = func_0x82ef1738(uVar3,&local_40);
  if ((uVar4 & 0xffffffff) != 0) {
    uVar5 = ((ulonglong)*(uint *)param_4 & 0x7ffffff) * 0x20 + param_4 + 4;
    if ((uVar4 & 0xffffffff) != (uVar5 & 0xffffffff)) {
      do {
        if (*param_2 != *(int *)uVar4) {
          return 0;
        }
        iVar8 = 0;
        while (((char *)((int)&local_40 + iVar8))[param_3 - (int)&local_40] ==
               *(char *)((int)&local_40 + iVar8)) {
          iVar8 = iVar8 + 1;
          if (5 < iVar8) {
            cVar1 = *(char *)((int)(int *)uVar4 + 6);
            goto joined_r0x82ef2944;
          }
        }
        uVar4 = uVar4 + 0x20;
      } while ((uVar4 & 0xffffffff) != (uVar5 & 0xffffffff));
    }
  }
  return 0;
joined_r0x82ef2944:
  if (cVar1 == '?') {
LAB_82ef298c:
    return uVar4 + 0x10;
  }
  piVar2 = (int *)uVar4;
  local_3c = *(short *)((int)piVar2 + 6);
  if (*(short *)(piVar2 + 1) == local_3c) goto LAB_82ef298c;
  local_40 = *piVar2;
  uVar5 = func_0x82ef1738(uVar3,&local_40);
  if ((uVar5 & 0xffffffff) == 0) goto LAB_82ef298c;
  cVar1 = *(char *)((int)uVar5 + 6);
  uVar4 = uVar5;
  goto joined_r0x82ef2944;
}

