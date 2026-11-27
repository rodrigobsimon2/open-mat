// rea decompile_all
// name: FUN_82238d88
// address: 0x82238d88
// body: available
// range: 0x82238d88-0x82238ee3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 26390b7d8dd9a22cea7402cc93b1ef1b020d398c544655c0aa0e814b02c704ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_comp_probe/seeds.tsv (sha256 12fedae8044153aade6f35872d2f828df4cb6543bfaf9b7a06df61013e78bb86: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82238d88(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  longlong lVar5;
  undefined1 auVar6 [16];
  
  auVar6 = vectorSplatImmediateSignedWord128(0);
  puVar4 = param_1 + 9;
  auVar6 = vectorUnpackD3D128(auVar6,4);
  *param_1 = 0;
  lVar5 = 0x1d;
  uVar1 = auVar6._12_4_;
  uVar2 = auVar6._8_4_;
  do {
    puVar4[-3] = 0;
    puVar4[-4] = 0;
    puVar4[-5] = 0;
    puVar4[-2] = 0x3f800000;
    puVar4[1] = 0;
    *puVar4 = 0;
    puVar4[-1] = 0;
    puVar4[2] = 0x3f800000;
    puVar3 = (undefined4 *)((uint)(puVar4 + 3) & 0xfffffff0);
    *puVar3 = uVar1;
    puVar3[1] = uVar1;
    puVar3[2] = uVar1;
    puVar3[3] = uVar1;
    puVar3 = (undefined4 *)((uint)(puVar4 + 7) & 0xfffffff0);
    *puVar3 = uVar1;
    puVar3[1] = uVar1;
    puVar3[2] = uVar1;
    puVar3[3] = uVar2;
    puVar3 = (undefined4 *)((uint)(puVar4 + 0xb) & 0xfffffff0);
    *puVar3 = uVar1;
    puVar3[1] = uVar1;
    puVar3[2] = uVar1;
    puVar3[3] = uVar2;
    puVar3 = (undefined4 *)((uint)(puVar4 + 0xf) & 0xfffffff0);
    *puVar3 = uVar1;
    puVar3[1] = uVar1;
    puVar3[2] = uVar1;
    puVar3[3] = uVar2;
    puVar4[0x13] = 0;
    puVar4[0x14] = 0xffffffff;
    puVar4[0x15] = 0xffffffff;
    puVar4[0x16] = 0xffffffff;
    puVar4 = puVar4 + 0x1c;
    lVar5 = lVar5 + -1;
  } while (lVar5 != 0);
  param_1 = param_1 + 0x341;
  lVar5 = 0xf;
  do {
    puVar4 = (undefined4 *)((uint)(param_1 + -0x11) & 0xfffffff0);
    *puVar4 = uVar1;
    puVar4[1] = uVar1;
    puVar4[2] = uVar1;
    puVar4[3] = uVar1;
    puVar4 = (undefined4 *)((uint)(param_1 + -0xd) & 0xfffffff0);
    *puVar4 = uVar1;
    puVar4[1] = uVar1;
    puVar4[2] = uVar1;
    puVar4[3] = uVar2;
    puVar4 = (undefined4 *)((uint)(param_1 + -9) & 0xfffffff0);
    *puVar4 = uVar1;
    puVar4[1] = uVar1;
    puVar4[2] = uVar1;
    puVar4[3] = uVar2;
    puVar4 = (undefined4 *)((uint)(param_1 + -5) & 0xfffffff0);
    *puVar4 = uVar1;
    puVar4[1] = uVar1;
    puVar4[2] = uVar1;
    puVar4[3] = uVar2;
    param_1[1] = 0;
    *param_1 = 0;
    param_1[-1] = 0;
    param_1[2] = 0x3f800000;
    param_1[5] = 0;
    param_1[4] = 0;
    param_1[3] = 0;
    param_1[6] = 0x3f800000;
    puVar4 = (undefined4 *)((uint)(param_1 + 7) & 0xfffffff0);
    *puVar4 = uVar1;
    puVar4[1] = uVar1;
    puVar4[2] = uVar1;
    puVar4[3] = uVar1;
    puVar4 = (undefined4 *)((uint)(param_1 + 0xb) & 0xfffffff0);
    *puVar4 = uVar1;
    puVar4[1] = uVar1;
    puVar4[2] = uVar1;
    puVar4[3] = uVar2;
    puVar4 = (undefined4 *)((uint)(param_1 + 0xf) & 0xfffffff0);
    *puVar4 = uVar1;
    puVar4[1] = uVar1;
    puVar4[2] = uVar1;
    puVar4[3] = uVar2;
    puVar4 = (undefined4 *)((uint)(param_1 + 0x13) & 0xfffffff0);
    *puVar4 = uVar1;
    puVar4[1] = uVar1;
    puVar4[2] = uVar1;
    puVar4[3] = uVar2;
    param_1[0x19] = 0;
    param_1[0x18] = 0;
    param_1[0x17] = 0;
    param_1[0x1a] = 0x3f800000;
    param_1[0x1d] = 0;
    param_1[0x1c] = 0;
    param_1[0x1b] = 0;
    param_1[0x1e] = 0x3f800000;
    param_1[0x20] = 0xffffffff;
    param_1[0x1f] = 0;
    param_1 = param_1 + 0x34;
    lVar5 = lVar5 + -1;
  } while (lVar5 != 0);
  return;
}

