// rea decompile_all
// name: FUN_82905408
// address: 0x82905408
// body: available
// range: 0x82905408-0x8290565f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ef31c75ba320ef8b356ba0255e39e92f8d89692246157c5969f13deca712b778
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_to_action_probe/seeds.tsv (sha256 d5569d5c7c702f93ebebf0cac29265b6640170145220ae1c935136e02ca12b80: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82905408(undefined8 param_1,ulonglong param_2,longlong param_3)

{
  longlong lVar1;
  undefined8 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  longlong lVar6;
  longlong lVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 auStack_6a0 [4];
  undefined1 auStack_690 [512];
  undefined1 auStack_490 [512];
  undefined1 auStack_290 [656];
  
  lVar1 = FUN_82efc8d8();
  lVar6 = ((param_2 & 0x1ffffff) * 0x80 + param_3) * 0x354 + lVar1;
  lVar7 = lVar6 + 0x10;
  uVar2 = func_0x829068f8(lVar7);
  iVar9 = 0;
  iVar3 = *(int *)(iRam83577bb4 + 8);
  iVar8 = 0;
  if (0 < iVar3) {
    iVar10 = 0;
    do {
      if (((iVar9 < 0) || (iVar3 <= iVar9)) || (*(int *)(iRam83577bb4 + 0xc) == 0)) {
        uVar5 = 0;
      }
      else {
        uVar5 = *(undefined4 *)(iVar10 + *(int *)(iRam83577bb4 + 0xc));
      }
      iVar3 = func_0x827a0308(lVar7,uVar5,4);
      iVar8 = iVar9;
      if (iVar3 == 0) break;
      iVar3 = *(int *)(iRam83577bb4 + 8);
      iVar9 = iVar9 + 1;
      iVar10 = iVar10 + 4;
      iVar8 = 0;
    } while (iVar9 < iVar3);
  }
  iVar9 = iRam83577bb4;
  auStack_6a0[0] = 0;
  FUN_82efca20(auStack_690,0,0x200);
  FUN_82efca20(auStack_490,0,0x200);
  FUN_82efca20(auStack_290,0xff,0x200);
  iVar3 = *(int *)(iVar9 + 8);
  if (iVar8 < iVar3) {
    iVar10 = iVar8 << 2;
    do {
      if (((iVar8 < 0) || (iVar3 <= iVar8)) || (*(int *)(iVar9 + 0xc) == 0)) {
        iVar3 = 0;
      }
      else {
        iVar3 = *(int *)(iVar10 + *(int *)(iVar9 + 0xc));
      }
      if ((*(uint *)(iVar3 + 0xc) & 0xc) != 0) {
        iVar4 = func_0x827a0308(lVar7,iVar3,4);
        iVar9 = iRam83577bb4;
        if (iVar4 != 0) break;
        FUN_82904738(lVar1,param_2,iVar3,auStack_690,auStack_6a0,*(char *)((int)lVar6 + 0x13) == '1'
                     ,uVar2);
        iVar9 = iRam83577bb4;
      }
      iVar3 = *(int *)(iVar9 + 8);
      iVar8 = iVar8 + 1;
      iVar10 = iVar10 + 4;
    } while (iVar8 < iVar3);
  }
  iVar3 = *(int *)(iVar9 + 8);
  iVar10 = 0;
  iVar8 = 0;
  if (0 < iVar3) {
    iVar4 = 0;
    do {
      if (((iVar10 < 0) || (iVar3 <= iVar10)) || (*(int *)(iVar9 + 0xc) == 0)) {
        uVar5 = 0;
      }
      else {
        uVar5 = *(undefined4 *)(iVar4 + *(int *)(iVar9 + 0xc));
      }
      iVar3 = func_0x827a0308(0xffffffff820f9fa0,uVar5,4);
      iVar8 = iVar10;
      iVar9 = iRam83577bb4;
      if (iVar3 == 0) break;
      iVar3 = *(int *)(iRam83577bb4 + 8);
      iVar10 = iVar10 + 1;
      iVar4 = iVar4 + 4;
      iVar8 = 0;
    } while (iVar10 < iVar3);
  }
  if (*(int *)(iVar9 + 8) <= iVar8) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (((-1 < iVar8) && (iVar8 < *(int *)(iVar9 + 8))) && (*(int *)(iVar9 + 0xc) != 0)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

