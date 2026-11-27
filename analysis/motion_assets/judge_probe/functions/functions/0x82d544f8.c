// rea decompile_all
// name: FUN_82d544f8
// address: 0x82d544f8
// body: available
// range: 0x82d544f8-0x82d54647 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d544f8(undefined8 param_1,longlong param_2,undefined8 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  longlong lVar4;
  int iVar5;
  undefined2 uVar6;
  longlong lVar7;
  ulonglong uVar8;
  longlong lVar9;
  int *piVar10;
  undefined4 local_40 [16];
  
  lVar4 = FUN_82efc900();
  lVar7 = param_2 * 0x4c8 + lVar4;
  lVar9 = lVar7 + 0xb04;
  iVar2 = (int)lVar7;
  uVar8 = (ulonglong)*(uint *)(iVar2 + 0xb04);
  if (99 < (int)*(uint *)(iVar2 + 0xb04)) {
    uVar8 = 99;
  }
  if (0 < (int)uVar8) {
    lVar7 = (uVar8 + (uVar8 & 0x7fffffff) * 2 & 0x3fffffff) * 4 + lVar9 + 4;
    do {
      puVar3 = (undefined4 *)lVar7;
      uVar8 = uVar8 - 1;
      *puVar3 = puVar3[-3];
      puVar3[1] = puVar3[-2];
      puVar3[2] = puVar3[-1];
      lVar7 = lVar7 + -0xc;
    } while (uVar8 != 0);
  }
  piVar10 = (int *)lVar9;
  iVar5 = *piVar10;
  iVar1 = *(int *)(iVar2 + 0xfb8);
  *(int *)(iVar2 + 0xb08) = (int)param_3;
  *(undefined4 *)(iVar2 + 0xb0c) = param_4;
  local_40[0] = 0;
  *(undefined4 *)(iVar2 + 0xb10) = param_5;
  *piVar10 = iVar5 + 1;
  if ((iVar1 == 0) && (iVar5 = FUN_82d53e28(lVar4,param_2,local_40), iVar5 != 0)) {
    *(undefined4 *)(iVar2 + 0xfb8) = 1;
    *(undefined4 *)(iVar2 + 0xfbc) = local_40[0];
  }
  local_40[0] = 0;
  if ((*(int *)(iVar2 + 0xfc0) == 0) && (iVar5 = FUN_82d53f78(lVar4,param_2,local_40), iVar5 != 0))
  {
    *(undefined4 *)(iVar2 + 0xfc0) = 1;
    *(undefined4 *)(iVar2 + 0xfc4) = local_40[0];
  }
  if ((DAT_8335d4a0 != 0) && (DAT_83577ba8 != 0)) {
    uVar6 = func_0x822f8e98(*(undefined4 *)(DAT_8335d4a0 + 0x3c));
    iVar5 = func_0x82ef4478(DAT_83577ba8,uVar6,param_3);
    if (iVar5 != 0) {
      *(undefined4 *)(iVar2 + 0xfc8) = 1;
    }
  }
  return;
}

