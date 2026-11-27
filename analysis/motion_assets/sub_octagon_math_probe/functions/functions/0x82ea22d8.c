// rea decompile_all
// name: FUN_82ea22d8
// address: 0x82ea22d8
// body: available
// range: 0x82ea22d8-0x82ea2487 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7525d0bfcebf58f46aaa85865c852f9b14a4ad94f245d355c3ab6a18b73a672b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_octagon_math_probe/seeds.tsv (sha256 3247db60c20dee5c1f49b8edb8d7b6a98416c8cbb33a8bb76367bea5fde590b1: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82ea22d8(undefined8 param_1,undefined8 param_2)

{
  undefined4 uVar1;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined2 uVar8;
  int iVar7;
  double dVar9;
  undefined1 auStack_90 [144];
  
  puVar4 = (undefined4 *)FUN_82efc904();
  iVar7 = (int)param_2;
  uVar1 = *(undefined4 *)(iVar7 + 4);
  dVar9 = 0.0;
  puVar4[4] = 0;
  puVar4[7] = 0;
  puVar4[2] = 0;
  *puVar4 = 0xffffffff;
  puVar4[1] = 2;
  puVar4[3] = 0xffffffff;
  puVar4[5] = 0;
  puVar4[6] = 0;
  puVar4[8] = 8;
  puVar4[9] = 1;
  puVar4[10] = 0;
  puVar4[0xb] = 0xffffffff;
  puVar4[0xc] = 0;
  puVar4[0xd] = 0;
  puVar4[0xe] = 0;
  puVar4[0xf] = 0xffffffff;
  puVar4[0x10] = 0xffffffff;
  puVar4[0x11] = 0xffffffff;
  puVar4[0x12] = 0;
  puVar4[0x13] = 0;
  iVar5 = func_0x822c2840(uVar1);
  if ((iVar5 != 0) && (*(short *)(iVar5 + 6) == 0x4b0)) {
    iVar5 = func_0x82ea1808(*(undefined4 *)(iVar7 + 4));
    if (dVar9 < (double)*(float *)(iVar5 + 0x23c)) {
      if (*(int *)(iVar7 + 0x60) == 0) {
        FUN_82ea1a08(param_2);
      }
      else {
        FUN_82ea1bc8();
      }
    }
    iVar6 = func_0x82c8be68(*(undefined4 *)(iVar7 + 4));
    if (*(int *)(iVar6 + 0x130) != 0) {
      if ((double)*(float *)(iVar5 + 0x23c) <= dVar9) {
        uVar2 = func_0x82cf3d40(iVar5);
        uVar3 = FUN_82ea1d78(auStack_90,param_2,uVar2);
        FUN_82efcac0(puVar4,uVar3,0x50);
        *(int *)(iVar5 + 0x248) = (int)uVar2;
        uVar1 = DAT_83576fd8;
        uVar8 = func_0x82c5d490(*(undefined4 *)(iVar7 + 4));
        iVar6 = func_0x82eddc18(uVar1,4,0x26,uVar8,0,*(undefined4 *)(iVar7 + 4),0);
        *(float *)(iVar5 + 0x23c) = (float)(longlong)iVar6;
        *(undefined4 *)(iVar5 + 0x240) = 6;
        *(undefined4 *)(iVar5 + 0x244) = 6;
        *(undefined4 *)(iVar7 + 0x60) = 0;
        *(undefined4 *)(iVar7 + 100) = 0xfffffffe;
        iVar7 = func_0x82c8be48(*(undefined4 *)(iVar7 + 4));
        *(undefined4 *)(iVar7 + 0x18c) = 0;
        func_0x82dd2d48(iVar7,5);
        *(undefined4 *)(iVar7 + 0x14c) = 3;
        func_0x82e62060(iVar7 + 0x120);
                    /* WARNING: Bad instruction - Truncating control flow here */
        halt_baddata();
      }
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

