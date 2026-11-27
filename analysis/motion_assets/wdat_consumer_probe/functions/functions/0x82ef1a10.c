// rea decompile_all
// name: FUN_82ef1a10
// address: 0x82ef1a10
// body: available
// range: 0x82ef1a10-0x82ef1b43 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ef1a10(undefined8 param_1,int *param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined8 uVar3;
  int iVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined2 uVar7;
  int *piVar8;
  
  uVar3 = FUN_82efc904();
  if (param_2 != (int *)0x0) {
    iVar4 = *param_2;
    iVar5 = 0;
    if (0 < iVar4) {
      puVar6 = (undefined1 *)((int)param_2 + 10);
      do {
        if (puVar6[2] == '?') {
          puVar6[0x10] = 0x3f;
          puVar6[0x11] = 0x3f;
        }
        else {
          uVar1 = *puVar6;
          uVar2 = puVar6[1];
          *puVar6 = 0x3f;
          puVar6[1] = 0x3f;
          puVar6[0x10] = uVar1;
          puVar6[0x11] = uVar2;
        }
        iVar4 = *param_2;
        iVar5 = iVar5 + 1;
        puVar6 = puVar6 + 0x20;
      } while (iVar5 < iVar4);
    }
    iVar5 = 0;
    if (0 < iVar4) {
      piVar8 = param_2 + 3;
      do {
        if ((*(char *)piVar8 == '?') && (*(char *)((int)piVar8 + -2) != '?')) {
          iVar4 = FUN_82ef1818(uVar3);
          if (iVar4 != 0) {
            *piVar8 = *(int *)(iVar4 + 8);
            piVar8[1] = *(int *)(iVar4 + 0xc);
            if (*(char *)(iVar4 + 6) == '?') {
              uVar7 = *(undefined2 *)(iVar4 + 4);
            }
            else {
              uVar7 = *(undefined2 *)(iVar4 + 6);
            }
            *(undefined2 *)((int)piVar8 + -2) = uVar7;
          }
        }
        iVar5 = iVar5 + 1;
        piVar8 = piVar8 + 8;
      } while (iVar5 < *param_2);
    }
  }
  return;
}

