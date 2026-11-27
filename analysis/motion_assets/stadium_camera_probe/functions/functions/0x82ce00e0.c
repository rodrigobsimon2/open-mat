// rea decompile_all
// name: FUN_82ce00e0
// address: 0x82ce00e0
// body: available
// range: 0x82ce00e0-0x82ce02d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 901ec8eb8c8b13d8ccd8bad92f6db00f4f27ab759021f4c431e9ae225b0f984b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stadium_camera_probe/seeds.tsv (sha256 767e25c3378249a538b8771c0be7921fbc353dcdfe2cdf061b7eb5509f7cede0: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_82ce00e0(void)

{
  int iVar1;
  undefined4 *puVar5;
  longlong lVar2;
  char cVar8;
  ulonglong uVar3;
  undefined8 uVar4;
  int iVar6;
  undefined4 uVar7;
  undefined1 local_70;
  undefined1 auStack_6f [111];
  
  puVar5 = (undefined4 *)FUN_82efc904();
  if ((puVar5[4] != 0) || (puVar5[2] == 0)) {
    return 1;
  }
  lVar2 = func_0x82b3edf8(*puVar5,puVar5[5]);
  cVar8 = func_0x8223c308(lVar2 + 0x50);
  if ((cVar8 != '\0') && (uVar3 = func_0x82cdfb68(puVar5,lVar2 + 0x50), (int)uVar3 != -1)) {
    if (puVar5[3] != 0) {
      if (puVar5[3] == 1) {
        uVar4 = func_0x8279c6c8();
        func_0x8279d358(9);
        local_70 = 0;
        FUN_82efca20(auStack_6f,0,0x3f);
        iVar1 = (int)((uVar3 & 0x3fffffff) << 2);
        func_0x827a0878(&local_70,0x40,0xffffffff82143be4,
                        *(undefined4 *)((int)&PTR_s_be000_83335f68 + iVar1));
        iVar6 = func_0x8224cf78(*(undefined4 *)(iVar1 + puVar5[2]),&local_70,0,1,0x15,puVar5[6]);
        if (iVar6 != -1) {
          if (*(int *)(iVar1 + puVar5[2]) != 0) {
            func_0x8223c8a8(puVar5[7],*(int *)(iVar1 + puVar5[2]),0);
          }
          puVar5[3] = 2;
        }
        func_0x8279d358(uVar4);
      }
      goto LAB_82ce0270;
    }
    iVar1 = (int)((uVar3 & 0xffffffff) << 2);
    if (*(int *)(iVar1 + puVar5[2]) == 0) {
      uVar4 = func_0x8279c6c8();
      func_0x8279d358(9);
      iVar6 = func_0x82220188(0x1a4);
      if (iVar6 == 0) {
        uVar7 = 0;
      }
      else {
        uVar7 = func_0x8224cf18();
      }
      *(undefined4 *)(iVar1 + puVar5[2]) = uVar7;
      puVar5[3] = 1;
      func_0x8279d358(uVar4);
      goto LAB_82ce0270;
    }
  }
  puVar5[3] = 2;
LAB_82ce0270:
  if (puVar5[3] == 2) {
    iVar1 = puVar5[5];
    puVar5[3] = 0;
    puVar5[5] = iVar1 + 1;
    if (9 < iVar1 + 1) {
      func_0x8223c0f8(puVar5[8],puVar5[7]);
      func_0x8223c0f8(puVar5[9],puVar5[7]);
      if (puVar5[6] != 0) {
        func_0x8279dfd0(puVar5[6],1);
      }
      puVar5[6] = 0;
      puVar5[4] = 1;
    }
  }
  return puVar5[4];
}

