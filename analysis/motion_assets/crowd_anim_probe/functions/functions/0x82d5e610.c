// rea decompile_all
// name: FUN_82d5e610
// address: 0x82d5e610
// body: available
// range: 0x82d5e610-0x82d5e803 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82d5e610(undefined8 param_1,ulonglong param_2)

{
  uint uVar1;
  uint uVar2;
  int *piVar3;
  ulonglong uVar4;
  char cVar5;
  int *piVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  
  uVar4 = FUN_82efc90c();
  if ((uVar4 & 0xffffffff) != (param_2 & 0xffffffff)) {
    piVar6 = (int *)param_2;
    puVar8 = (undefined4 *)*piVar6;
    puVar9 = (undefined4 *)piVar6[1];
    uVar2 = ((int)puVar9 - (int)puVar8) / 0xc;
    if (uVar2 == 0) {
      func_0x82d5e5c0();
    }
    else {
      piVar3 = (int *)uVar4;
      puVar7 = (undefined4 *)*piVar3;
      uVar1 = (piVar3[1] - (int)puVar7) / 0xc;
      if (uVar1 < uVar2) {
        if ((uint)((piVar3[2] - (int)puVar7) / 0xc) < uVar2) {
          if (puVar7 != (undefined4 *)0x0) {
            func_0x8279dfd0(puVar7,1);
          }
          cVar5 = FUN_82d5e180(uVar4,(piVar6[1] - *piVar6) / 0xc);
          if (cVar5 == '\0') {
            return uVar4;
          }
          puVar9 = (undefined4 *)piVar6[1];
          puVar8 = (undefined4 *)*piVar3;
          for (puVar7 = (undefined4 *)*piVar6; puVar7 != puVar9; puVar7 = puVar7 + 3) {
            if (puVar8 != (undefined4 *)0x0) {
              *puVar8 = *puVar7;
              puVar8[1] = puVar7[1];
              puVar8[2] = puVar7[2];
            }
            puVar8 = puVar8 + 3;
          }
        }
        else {
          puVar9 = puVar8 + uVar1 * 3;
          for (; puVar8 != puVar9; puVar8 = puVar8 + 3) {
            *puVar7 = *puVar8;
            puVar7[1] = puVar8[1];
            puVar7[2] = puVar8[2];
            puVar7 = puVar7 + 3;
          }
          puVar7 = (undefined4 *)piVar6[1];
          puVar8 = (undefined4 *)piVar3[1];
          if (puVar9 != puVar7) {
            do {
              if (puVar8 != (undefined4 *)0x0) {
                *puVar8 = *puVar9;
                puVar8[1] = puVar9[1];
                puVar8[2] = puVar9[2];
              }
              puVar9 = puVar9 + 3;
              puVar8 = puVar8 + 3;
            } while (puVar9 != puVar7);
            piVar3[1] = (int)puVar8;
            return uVar4;
          }
        }
        piVar3[1] = (int)puVar8;
      }
      else {
        for (; puVar8 != puVar9; puVar8 = puVar8 + 3) {
          *puVar7 = *puVar8;
          puVar7[1] = puVar8[1];
          puVar7[2] = puVar8[2];
          puVar7 = puVar7 + 3;
        }
        piVar3[1] = ((piVar6[1] - *piVar6) / 0xc) * 0xc + *piVar3;
      }
    }
  }
  return uVar4;
}

