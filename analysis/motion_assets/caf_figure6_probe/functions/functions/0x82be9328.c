// rea decompile_all
// name: FUN_82be9328
// address: 0x82be9328
// body: available
// range: 0x82be9328-0x82be973f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 201db6aba16643c94bcfba3be3db7e63d1b26e78c7ff87a06b73b1676c31e01c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure6_probe/seeds.tsv (sha256 2b68eec111438a1e559b43eaea7b1b6f168fb0f96a2d825a22a18574ba5c1339: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82be9328(undefined8 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  float *pfVar4;
  longlong lVar5;
  double dVar6;
  double dVar7;
  
  puVar1 = (undefined4 *)FUN_82efc8f0();
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  *(undefined1 *)(puVar1 + 5) = 0;
  puVar3 = puVar1 + 0x7b;
  *(undefined1 *)((int)puVar1 + 0x15) = 0;
  dVar6 = 1.0;
  puVar1[6] = 0;
  puVar1[7] = 0;
  puVar1[8] = 0x80000000;
  puVar1[9] = 0;
  puVar1[10] = 0;
  lVar5 = 0x1e;
  puVar1[0xb] = 0;
  puVar1[0xc] = 0;
  puVar1[0xd] = 0;
  puVar1[0xe] = 0;
  puVar1[0xf] = 0;
  puVar1[0x10] = 0;
  puVar1[0x11] = 0;
  puVar1[0x16] = 0x3f800000;
  puVar1[0x12] = 0;
  puVar1[0x13] = 0;
  puVar1[0x14] = 0;
  puVar1[0x15] = 0;
  puVar1[0x17] = 1;
  *puVar1 = &DAT_82136e54;
  puVar2 = puVar3;
  do {
    func_0x82be2310(puVar2);
    lVar5 = lVar5 + -1;
    puVar2 = puVar2 + 0xb6;
  } while (-1 < lVar5);
  puVar2 = puVar1 + 0x1685;
  lVar5 = 1;
  do {
    func_0x82be2ba0(puVar2);
    lVar5 = lVar5 + -1;
    puVar2 = puVar2 + 0xc25;
  } while (-1 < lVar5);
  func_0x82d65dc8(puVar1 + 0x2ecf,*(undefined4 *)(*(int *)(param_2 + 0x68c) + 0x274),
                  *(undefined4 *)(*(int *)(param_2 + 0x68c) + 0x278));
  puVar1[0x2edb] = 0;
  puVar1[0x2edc] = 0;
  puVar1[0x2edd] = 0x80000000;
  func_0x82bf3580(puVar1 + 0x2ee4);
  puVar1[0x2eff] = 0;
  func_0x82bf3740(puVar1 + 0x2eff);
  func_0x82be1430(puVar1 + 0x2fc8);
  func_0x82b57278(puVar1 + 0x3124);
  func_0x82b57278(puVar1 + 0x326c);
  func_0x82b57278(puVar1 + 0x33b4);
  func_0x82be23b8(puVar1 + 0x3738);
  puVar1[0x3ab6] = 0;
  puVar1[0x3ab7] = 0;
  puVar1[0x3ab8] = 0x80000000;
  puVar1[11999] = 0;
  puVar1[0x38] = param_2;
  puVar1[0x39] = param_4;
  puVar1[0x36] = 0;
  puVar1[0x37] = 0;
  puVar1[0x3a] = param_3;
  puVar1[0x3b] = 0;
  puVar1[0x3c] = 0;
  puVar1[0x3d] = 0;
  puVar1[0x3e] = 0;
  puVar1[0x41] = 0;
  puVar1[0x42] = 0;
  puVar1[0x43] = 0;
  puVar1[0x3502] = 0;
  puVar1[12000] = 0;
  puVar1[0x2eff] = puVar1;
  func_0x82bf3740(puVar1 + 0x2eff);
  puVar1[0x3f] = 0;
  puVar1[0x40] = 0;
  puVar1[0x44] = 0;
  lVar5 = 0x1b;
  puVar2 = puVar1 + 0x5f;
  puVar1[0x2ede] = 0;
  dVar7 = 0.0;
  do {
    puVar2[-0x1a] = 0xffffffff;
    puVar2 = puVar2 + 1;
    *puVar2 = 0;
    lVar5 = lVar5 + -1;
  } while (lVar5 != 0);
  puVar1[0x2ed6] = 0;
  puVar1[0x2ed7] = 0;
  puVar1[0x2ed8] = 0;
  puVar1[0x2ed9] = 0;
  puVar1[0x2eda] = 0;
  func_0x82be1c00(puVar1);
  pfVar4 = (float *)(puVar1 + 0x1909);
  lVar5 = 2;
  do {
    func_0x82e16058(pfVar4 + -0x284,puVar3,0xffffffffffffffff);
    func_0x82e16058(pfVar4 + -0x142,puVar3,0xffffffffffffffff);
    *pfVar4 = (float)dVar7;
    lVar5 = lVar5 + -1;
    pfVar4 = pfVar4 + 0xc25;
  } while (lVar5 != 0);
  puVar1[0x18] = 0xffffffff;
  puVar1[0x19] = (float)dVar7;
  puVar1[0x1d] = 0xffffffff;
  puVar1[0x1a] = (float)dVar7;
  puVar1[0x1b] = (float)dVar7;
  puVar1[0x1c] = (float)dVar7;
  puVar1[0x1e] = (float)dVar7;
  puVar1[0x1f] = (float)dVar7;
  puVar1[0x20] = (float)dVar7;
  puVar1[0x21] = (float)dVar7;
  puVar1[0x22] = 0xffffffff;
  puVar1[0x23] = (float)dVar7;
  puVar2 = puVar1 + 0x35ec;
  puVar1[0x24] = (float)dVar7;
  puVar1[0x25] = (float)dVar7;
  puVar1[0x26] = (float)dVar7;
  puVar1[0x27] = 0xffffffff;
  puVar1[0x28] = (float)dVar7;
  lVar5 = 0x1b;
  puVar1[0x29] = (float)dVar7;
  puVar1[0x2a] = (float)dVar7;
  puVar1[0x2b] = (float)dVar7;
  puVar1[0x2c] = 0xffffffff;
  puVar1[0x2d] = (float)dVar7;
  puVar1[0x2e] = (float)dVar7;
  puVar1[0x2f] = (float)dVar7;
  puVar1[0x30] = (float)dVar7;
  puVar1[0x31] = 0xffffffff;
  puVar1[0x32] = (float)dVar7;
  puVar1[0x33] = (float)dVar7;
  puVar1[0x34] = (float)dVar7;
  puVar1[0x35] = (float)dVar7;
  puVar1[0x2fd8] = 0;
  puVar1[0x35e8] = 0;
  puVar1[0x35e9] = 0;
  puVar1[0x35ea] = 0;
  puVar1[0x35ec] = (float)dVar6;
  do {
    puVar2[4] = (float)dVar7;
    puVar2[5] = (float)dVar7;
    puVar2[6] = (float)dVar7;
    puVar2[7] = (float)dVar7;
    puVar2[8] = (float)dVar6;
    puVar2[9] = (float)dVar6;
    puVar2[10] = (float)dVar6;
    puVar2[0xb] = (float)dVar6;
    puVar2 = puVar2 + 0xc;
    *puVar2 = 0;
    lVar5 = lVar5 + -1;
  } while (lVar5 != 0);
  puVar1[0x3734] = 0;
  puVar1[0x3735] = 1;
  puVar2 = puVar1 + 0x34fb;
  lVar5 = 6;
  do {
    puVar2 = puVar2 + 1;
    *puVar2 = 0;
    lVar5 = lVar5 + -1;
  } while (lVar5 != 0);
  FUN_82efca20(puVar1 + 0x3738,0,0xdf8);
  puVar1[0x3503] = 0x3f800000;
  puVar1[0x3504] = 0x3f800000;
  *(undefined1 *)(puVar1 + 0x3505) = 0;
  FUN_82efca20(puVar1 + 0x3508,0,0x1b0);
  FUN_82efca20(puVar1 + 0x3574,0,0x1b0);
  *(undefined8 *)(puVar1 + 0x35e0) = 0;
  *(undefined8 *)(puVar1 + 0x35e2) = 0;
  *(undefined8 *)(puVar1 + 0x35e4) = 0;
  puVar1[0x35e6] = 0;
  puVar1[0x35e7] = 0;
  return puVar1;
}

