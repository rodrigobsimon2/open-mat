// rea decompile_all
// name: FUN_82eb63a0
// address: 0x82eb63a0
// body: available
// range: 0x82eb63a0-0x82eb653b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 948d4fffae072beaac5e85bb59b019ec5350af8148bb8742cfc5f9c7753e3250
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/panel_index_probe/seeds.tsv (sha256 cb33017816bdc46eb65934a708c2e81620354794e3c547174a69f44f353de3de: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82eb63a0(void)

{
  bool bVar1;
  int iVar2;
  float fVar3;
  int iVar6;
  longlong lVar4;
  ulonglong uVar5;
  int iVar7;
  double dVar8;
  undefined3 local_30;
  undefined1 uStack_2d;
  undefined2 local_2c;
  undefined4 local_28;
  
  iVar6 = FUN_82efc90c();
  if (*(int *)(iVar6 + 0x664) == 1) {
    iVar2 = *(int *)(iVar6 + 0x74d4);
    *(undefined4 *)(iVar6 + 17000) = 0;
    if (iVar2 == 1) {
      dVar8 = (double)func_0x82bd8188(DAT_8344adc0,0x78);
      *(float *)(iVar6 + 0x74d8) = (float)dVar8;
      *(undefined4 *)(iVar6 + 0x74d4) = 2;
    }
    else if (iVar2 == 2) {
      fVar3 = -(DAT_833c80f0 * DAT_8333a044 - *(float *)(iVar6 + 0x74d8));
      *(float *)(iVar6 + 0x74d8) = fVar3;
      if (0.0 < fVar3) {
        iVar2 = *(int *)(iVar6 + 0x426c);
        iVar7 = iVar2 + 0x304;
        func_0x82c83308(&local_30);
        local_28 = 0x1000000;
        local_30 = 0x303030;
        uStack_2d = 0x31;
        local_2c = 0x3030;
        uVar5 = func_0x82e08bb0(DAT_835331a0,0,3);
        if ((uVar5 & 0xffffffff) < 4) {
          bVar1 = (int)uVar5 != 0;
          if (uVar5 == 1 && bVar1) {
            uStack_2d = 0x38;
          }
          else if (uVar5 == 2 && bVar1) {
            uStack_2d = 0x35;
          }
          else if (bVar1) {
            uStack_2d = 0x36;
          }
          else {
            uStack_2d = 0x31;
          }
        }
        func_0x82c8ffe0(iVar7);
        func_0x82c900e8(iVar7,&local_30);
        *(undefined4 *)(iVar2 + 0x310) = 1;
        func_0x82c90048(iVar7,1,1);
        func_0x82c1cbc0(iVar6 + 0x5220);
        func_0x82c1cbc0(iVar6 + 0x524c);
        func_0x82c1cbc0(iVar6 + 0x5278);
        *(undefined4 *)(iVar6 + 0x74d4) = 3;
      }
    }
    else if (iVar2 == 3) {
      lVar4 = func_0x82c8be48();
      func_0x82e61ad8(lVar4 + 0x74);
    }
  }
  return;
}

