// rea decompile_all
// name: FUN_82cb7ad0
// address: 0x82cb7ad0
// body: available
// range: 0x82cb7ad0-0x82cb7bf7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cb7ad0(int param_1)

{
  int iVar1;
  int iVar3;
  undefined8 uVar2;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  
  iVar1 = DAT_8344ac50;
  iVar4 = 0;
  iVar6 = *(int *)(DAT_8344ac50 + 0x34);
  if (3 < iVar6) {
    iVar5 = 0;
    puVar7 = (undefined4 *)(param_1 + 0x7594);
    do {
      iVar4 = iVar4 + 4;
      iVar3 = iVar5 + *(int *)(iVar1 + 0x3c);
      *(undefined8 *)(puVar7 + -1) = *(undefined8 *)(iVar3 + 0x20);
      uVar2 = *(undefined8 *)(iVar3 + 0x28);
      *puVar7 = 0x42a00000;
      *(undefined8 *)(puVar7 + 1) = uVar2;
      iVar3 = iVar5 + *(int *)(iVar1 + 0x3c);
      *(undefined8 *)(puVar7 + 3) = *(undefined8 *)(iVar3 + 0x50);
      uVar2 = *(undefined8 *)(iVar3 + 0x58);
      puVar7[4] = 0x42a00000;
      *(undefined8 *)(puVar7 + 5) = uVar2;
      iVar3 = iVar5 + *(int *)(iVar1 + 0x3c);
      *(undefined8 *)(puVar7 + 7) = *(undefined8 *)(iVar3 + 0x80);
      uVar2 = *(undefined8 *)(iVar3 + 0x88);
      puVar7[8] = 0x42a00000;
      *(undefined8 *)(puVar7 + 9) = uVar2;
      iVar3 = iVar5 + *(int *)(iVar1 + 0x3c);
      *(undefined8 *)(puVar7 + 0xb) = *(undefined8 *)(iVar3 + 0xb0);
      iVar5 = iVar5 + 0xc0;
      uVar2 = *(undefined8 *)(iVar3 + 0xb8);
      puVar7[0xc] = 0x42a00000;
      *(undefined8 *)(puVar7 + 0xd) = uVar2;
      puVar7 = puVar7 + 0x10;
    } while (iVar4 < iVar6 + -3);
  }
  if (iVar4 < iVar6) {
    iVar5 = iVar4 * 0x30;
    puVar7 = (undefined4 *)(iVar4 * 0x10 + param_1 + 0x7594);
    iVar6 = iVar6 - iVar4;
    do {
      iVar6 = iVar6 + -1;
      iVar4 = iVar5 + *(int *)(iVar1 + 0x3c);
      iVar5 = iVar5 + 0x30;
      *(undefined8 *)(puVar7 + -1) = *(undefined8 *)(iVar4 + 0x20);
      uVar2 = *(undefined8 *)(iVar4 + 0x28);
      *puVar7 = 0x42a00000;
      *(undefined8 *)(puVar7 + 1) = uVar2;
      puVar7 = puVar7 + 4;
    } while (iVar6 != 0);
  }
  return;
}

