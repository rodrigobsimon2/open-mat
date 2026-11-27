// rea decompile_all
// name: FUN_827a0878
// address: 0x827a0878
// body: available
// range: 0x827a0878-0x827a097f inclusive
// range: 0x827a09bc-0x827a0a67 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e8955c3b604cc04a2a6585b056d4fe12790b60984f0e3690192c9bb1b210905a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/cage_and_yanm_probe/seeds.tsv (sha256 2a37ddcaeb963077828c787af6c8a87ba6114f8a8d56323462b74dd9ab03ebd4: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined8 FUN_827a0878(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  undefined1 *puVar1;
  ulonglong uVar2;
  int iVar3;
  uint uVar4;
  char *pcVar6;
  ulonglong uVar5;
  ulonglong uVar7;
  longlong lVar8;
  undefined1 *puVar9;
  undefined1 auStack_441 [1089];
  
  uVar2 = ZEXT48(&stack0x00000000);
  iVar3 = FUN_82efc8fc();
  if (((iVar3 != 0) && ((param_2 & 0xffffffff) != 0)) && ((param_3 & 0xffffffff) != 0)) {
    uVar7 = 0;
    if (((uVar2 - 0x440 & 0xffffffff) != 0) && (uVar5 = param_3, (uVar2 - 0x450 & 0xffffffff) != 0))
    {
      do {
        pcVar6 = (char *)uVar5;
        uVar5 = uVar5 + 1;
      } while (*pcVar6 != '\0');
      uVar5 = (uVar5 - param_3) - 1;
      iVar3 = (int)uVar5;
      if ((iVar3 != -1) && (iVar3 < 0x400)) {
        lVar8 = (uVar5 & 0xffffffff) + 1;
        FUN_82efcac0(uVar2 - 0x440,param_3,lVar8);
        auStack_441[(int)lVar8] = 0;
      }
    }
    iVar3 = func_0x8279fa20(uVar2 - 0x440);
    uVar5 = uVar2 - 0x440;
    puVar1 = &stack0x00000028;
    while (iVar3 != 0xf) {
      puVar9 = puVar1;
      switch(iVar3) {
      case 0:
      case 1:
      case 2:
      case 3:
      case 4:
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 10:
      case 0xb:
      case 0xc:
      case 0xd:
        uVar7 = func_0x82f02cf0(uVar5,0xffffffff820ebff8);
        puVar9 = puVar1 + 8;
        break;
      case 0xe:
        uVar7 = func_0x82f02cf0(uVar5,0xffffffff820010e0);
        puVar9 = puVar1 + 8;
        if (*(int *)(puVar1 + 4) == 0) {
          return 0xffffffffffffffff;
        }
      }
      if ((uVar7 & 0xffffffff) == 0) break;
      uVar7 = uVar7 + 1;
      iVar3 = func_0x8279fa20(uVar7);
      uVar5 = uVar7;
      puVar1 = puVar9;
    }
    uVar4 = func_0x82f027e8(uVar2 - 0x440,(int)param_3,&stack0x00000028);
    if ((-1 < (int)uVar4) && ((ulonglong)uVar4 < (param_2 & 0xffffffff))) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
  return 0xffffffffffffffff;
}

