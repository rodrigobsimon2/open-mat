// rea decompile_all
// name: FUN_82902f30
// address: 0x82902f30
// body: available
// range: 0x82902f30-0x829030a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 348a6032771226ab2a14750f881bd65a2957158612cf2cb72544f52cc26b3b5e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/alist_flow_probe/seeds.tsv (sha256 14a7f77e8be22b4f3d89b4314e8f36ef29364f87b4cccd11c545abf96329da17: 15 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 14 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82902f30(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  int iVar5;
  longlong lVar6;
  longlong lVar7;
  int iVar8;
  
  iVar1 = FUN_82efc900();
  lVar6 = 0;
  lVar7 = 0;
  iVar2 = *(int *)(DAT_8357498c + 4);
  if (0 < iVar2) {
    iVar5 = 0;
    do {
      iVar8 = (int)lVar7;
      if ((((*(int *)(DAT_8357498c + 8) == 0) || (iVar2 == 0)) || (iVar8 < 0)) || (iVar2 <= iVar8))
      {
        iVar2 = 0;
      }
      else {
        iVar2 = iVar5 + *(int *)(DAT_8357498c + 8);
      }
      iVar2 = func_0x8296b1f8(iVar2);
      if (iVar2 == 0) {
        iVar2 = func_0x82909370(param_2,lVar7,4);
        if (iVar2 != 0) {
          iVar2 = ((int)param_2 * 0x80 + (int)lVar6) * 0x354 + iVar1;
          puVar3 = (undefined1 *)(iVar2 + 0x10);
          *(int *)(iVar2 + 0xc) = iVar8;
          if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
             ((iVar8 < 0 || (*(int *)(DAT_8357498c + 4) <= iVar8)))) goto LAB_8290305c;
          puVar4 = (undefined1 *)(iVar5 + *(int *)(DAT_8357498c + 8));
          goto LAB_82903060;
        }
      }
      else {
        iVar2 = ((int)param_2 * 0x80 + (int)lVar6) * 0x354 + iVar1;
        puVar3 = (undefined1 *)(iVar2 + 0x10);
        *(int *)(iVar2 + 0xc) = iVar8;
        if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
           ((iVar8 < 0 || (*(int *)(DAT_8357498c + 4) <= iVar8)))) {
LAB_8290305c:
          puVar4 = (undefined1 *)0x0;
        }
        else {
          puVar4 = (undefined1 *)(iVar5 + *(int *)(DAT_8357498c + 8));
        }
LAB_82903060:
        lVar6 = lVar6 + 1;
        *puVar3 = *puVar4;
        puVar3[1] = puVar4[1];
        puVar3[2] = puVar4[2];
        puVar3[3] = puVar4[3];
      }
      lVar7 = lVar7 + 1;
      iVar5 = iVar5 + 8;
      iVar2 = *(int *)(DAT_8357498c + 4);
    } while ((int)lVar7 < iVar2);
  }
  return lVar6;
}

