// rea decompile_all
// name: FUN_82e61c40
// address: 0x82e61c40
// body: available
// range: 0x82e61c40-0x82e61def inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cbd60f5649f6c469191a9c7a691f627da6f6edf8b02aabd95b37a8d1029af878
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_cond2_probe/seeds.tsv (sha256 cafb3306804a5b5dffa73176a84fba8dfe8f934fed8880337579cac6fc0a3131: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e61c40(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  uint uVar1;
  longlong lVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  int iVar8;
  undefined4 auStack_50 [20];
  
  lVar2 = FUN_82efc90c();
  puVar3 = (undefined4 *)lVar2;
  *puVar3 = (int)param_3;
  iVar8 = (int)param_2;
  puVar3[1] = *(undefined4 *)(iVar8 + 0x5158);
  uVar4 = func_0x82c911b0(*(undefined4 *)(iVar8 + 0x426c));
  puVar3[2] = uVar4;
  iVar5 = func_0x82d70fb0(param_3);
  auStack_50[2] = 4;
  auStack_50[0] = 0xffffffff;
  iVar6 = *(int *)(&UNK_82158590 + iVar5 * 4);
  auStack_50[1] = 0;
  auStack_50[3] = 6;
  auStack_50[4] = 2;
  auStack_50[5] = 1;
  auStack_50[6] = 3;
  auStack_50[7] = 7;
  auStack_50[8] = 5;
  if (iVar6 != -1) {
    if (DAT_8333b254 == 0) {
      *(char *)(puVar3 + 8) = (char)auStack_50[iVar5];
      iVar8 = 0;
      do {
        *(undefined1 *)((int)puVar3 + iVar8 + 0x21) =
             *(undefined1 *)(iVar6 * 0xc + -0x7ccc4d8c + iVar8);
        iVar5 = iVar8 + 2;
        iVar8 = iVar8 + 1;
      } while (iVar5 < 0xc);
      puVar3[0xb] = 1;
    }
    else if (DAT_8333b254 == 1) {
      uVar1 = *(uint *)(*(int *)(iVar8 + 0x426c) + 0x2ec);
      if (((uVar1 < 8) && (uVar1 != 1)) && (uVar1 != 2)) {
        if ((uVar1 == 3) || (uVar1 == 4)) {
          puVar3[0xe] = 1;
        }
        else if ((uVar1 != 5) && (uVar1 != 6)) {
          puVar3[0xe] = 0;
          puVar3[0xb] = 0;
          return;
        }
      }
      puVar3[0xb] = 0;
    }
    else if (DAT_8333b254 == 2) {
      lVar7 = lVar2 + 0x30;
      *(undefined4 *)(*(int *)(iVar8 + 0x426c) + 0x2f8) = 1;
      puVar3[0xb] = 0xffffffff;
      puVar3[0xc] = 0xffffffff;
      iVar6 = func_0x82e618a0(0xbff0000000000000,lVar2 + 0x2c,lVar7,param_2,0);
      if ((iVar6 == 2) && (puVar3[7] != 0)) {
        puVar3[5] = 1;
      }
      puVar3[0xd] = *(undefined4 *)lVar7;
    }
  }
  return;
}

