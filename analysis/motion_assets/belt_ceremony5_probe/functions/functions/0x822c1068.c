// rea decompile_all
// name: entry
// address: 0x822c1068
// body: available
// range: 0x822c1068-0x822c1213 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 20ef01729c8cbbc0a14e64cb0ec53f800fffafbb88150e01c0ce2f9ce5313c9c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony5_probe/seeds.tsv (sha256 83ebfa96be2c29bc104f32ff3b844468f7cb08dee8703c37d99532b03614f58a: 17 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 16 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void entry(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined8 uVar8;
  
  uVar8 = FUN_82efc904();
  iVar1 = (int)((ulonglong)uVar8 >> 0x20);
  puVar4 = (undefined4 *)uVar8;
  *(undefined4 *)(iVar1 + 0x4c8) = 1;
  if (((int)puVar4[2] < 1) || (puVar4[5] == 0)) {
    *(undefined4 *)(iVar1 + 0x4c8) = 5;
  }
  else {
    if ((*(int *)(iVar1 + 0xc) != 0) || (*(int *)(iVar1 + 0x18) != 0)) {
      *(undefined4 *)(iVar1 + 0xc) = 0;
      if (*(int *)(iVar1 + 0x18) != 0) {
        func_0x8279dfd0(*(int *)(iVar1 + 0x18),1);
      }
      *(undefined4 *)(iVar1 + 0x18) = 0;
    }
    uVar2 = func_0x8279c6c8();
    func_0x8279d358(0x1b);
    *(undefined4 *)(iVar1 + 4) = *puVar4;
    *(undefined4 *)(iVar1 + 8) = puVar4[1];
    uVar5 = puVar4[2];
    *(uint *)(iVar1 + 0xc) = uVar5;
    iVar3 = uVar5 * 0x88;
    *(undefined4 *)(iVar1 + 0x10) = puVar4[3];
    if (0x1e1e1e1 < uVar5) {
      iVar3 = -1;
    }
    iVar3 = func_0x827a9df0(iVar3);
    *(int *)(iVar1 + 0x18) = iVar3;
    if (iVar3 == 0) {
      *(undefined4 *)(iVar1 + 0x4c8) = 5;
      func_0x8279d358(uVar2);
    }
    else {
      FUN_82efcac0(iVar3,puVar4[5],*(int *)(iVar1 + 0xc) * 0x88);
      puVar7 = puVar4 + 5;
      puVar6 = (undefined4 *)(iVar1 + 0x18);
      iVar3 = 9;
      do {
        puVar7 = puVar7 + 1;
        puVar6 = puVar6 + 1;
        *puVar6 = *puVar7;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
      FUN_82efcac0(iVar1 + 0x40,param_3,0x2e8);
      puVar7 = (undefined4 *)(param_3 + 0x2e4);
      puVar6 = (undefined4 *)(iVar1 + 0x324);
      iVar3 = 7;
      do {
        puVar7 = puVar7 + 1;
        puVar6 = puVar6 + 1;
        *puVar6 = *puVar7;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
      FUN_82efcac0(iVar1 + 0x344,param_3 + 0x304,0xf0);
      *(undefined4 *)(iVar1 + 0x4d4) = puVar4[4];
      if (DAT_83575e80 != 0) {
        func_0x822c0d48(iVar1);
        FUN_82efcac0(param_3 + 0x304,iVar1 + 0x344,0xf0);
      }
      func_0x8279d358(uVar2);
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

