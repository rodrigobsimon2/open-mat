// rea decompile_all
// name: FUN_82b60480
// address: 0x82b60480
// body: available
// range: 0x82b60480-0x82b6089b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 318a9d9b83980b5f3718510ca55888d25f624cb818c80d32910f2e031e789892
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure3_probe/seeds.tsv (sha256 be93030cd18bfdd32853cd9e324ec0bdc49d3f34bff58ae7cfdd5b7a7fa6b14d: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b60480(undefined8 param_1,longlong param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  bool bVar7;
  undefined4 *puVar6;
  ulonglong uVar8;
  longlong lVar9;
  longlong lVar10;
  undefined4 uStack_334;
  undefined1 local_330;
  undefined1 local_32f;
  undefined1 local_32e;
  undefined1 local_32d;
  undefined1 local_320 [800];
  
  iVar4 = FUN_82efc90c();
  func_0x82b57278(param_2);
  iVar5 = *(int *)(iVar4 + 0x66c) / 100;
  uVar8 = (ulonglong)iVar5;
  if ((((((iVar5 < 0x4b0) || (0x4d7 < iVar5)) && ((iVar5 < 0x56e || (0x56f < iVar5)))) &&
       ((iVar5 < 700 || (0x3a1 < iVar5)))) && ((iVar5 < 0x2d7 || (0x38d < iVar5)))) &&
     (((iVar5 < 0x3de || (0x3df < iVar5)) && ((iVar5 < 0x5d8 || (0x5d9 < iVar5)))))) {
    bVar7 = false;
  }
  else {
    bVar7 = true;
  }
  if ((iVar5 < 0x514) || (0x563 < iVar5)) {
    uVar8 = (ulonglong)*(uint *)(*(int *)(iVar4 + 0x68c) + 0x1c);
  }
  if (!bVar7) {
    func_0x82b5c170(uVar8,0,param_2 + 0x2b0,param_2 + 0x2c0);
    func_0x82b5c170(uVar8,1,iVar4 + 0xbd0,iVar4 + 0xbe0);
  }
  iVar5 = *(int *)(iVar4 + 0x688);
  if (iVar5 == -1) {
    iVar5 = func_0x82bcdec8(*(undefined4 *)(iVar4 + 0x68c));
    iVar5 = *(int *)(iVar5 + 0xe8);
    local_330 = *(undefined1 *)(iVar5 + 0x172);
    local_32f = *(undefined1 *)(iVar5 + 0x173);
    local_32e = *(undefined1 *)(iVar5 + 0x174);
    local_32d = *(undefined1 *)(iVar5 + 0x175);
    uVar8 = func_0x827e3208();
    if ((uVar8 & 0xffffffff) == 0) {
      lVar9 = param_2 + -0x14;
      lVar10 = 0x1b;
      do {
        iVar3 = (int)lVar9;
        *(undefined4 *)(iVar3 + 0x34) = 0x3f800000;
        *(undefined4 *)(iVar3 + 0x38) = 0x3f800000;
        *(undefined4 *)(iVar3 + 0x3c) = 0x3f800000;
        *(undefined4 *)(iVar3 + 0x40) = 0x3f800000;
        *(undefined4 *)(iVar3 + 0x24) = 0;
        *(undefined4 *)(iVar3 + 0x28) = 0;
        *(undefined4 *)(iVar3 + 0x2c) = 0;
        lVar9 = lVar9 + 0x30;
        *(undefined4 *)lVar9 = 0x3f800000;
        lVar10 = lVar10 + -1;
      } while (lVar10 != 0);
    }
    else {
      FUN_827eb6a8(&local_330,uVar8,local_320);
      puVar6 = &uStack_334;
      lVar9 = param_2 + -0x14;
      lVar10 = 3;
      do {
        iVar3 = (int)lVar9;
        *(undefined4 *)(iVar3 + 0x34) = puVar6[8];
        uVar1 = puVar6[10];
        uVar2 = puVar6[0xb];
        *(undefined4 *)(iVar3 + 0x38) = puVar6[9];
        *(undefined4 *)(iVar3 + 0x3c) = uVar1;
        *(undefined4 *)(iVar3 + 0x40) = uVar2;
        uVar1 = puVar6[6];
        uVar2 = puVar6[7];
        *(undefined4 *)(iVar3 + 0x24) = puVar6[5];
        *(undefined4 *)(iVar3 + 0x28) = uVar1;
        *(undefined4 *)(iVar3 + 0x2c) = uVar2;
        *(undefined4 *)(iVar3 + 0x30) = 0x3f800000;
        *(undefined4 *)(iVar3 + 100) = puVar6[0xf];
        *(undefined4 *)(iVar3 + 0x68) = puVar6[0x10];
        *(undefined4 *)(iVar3 + 0x6c) = puVar6[0x11];
        *(undefined4 *)(iVar3 + 0x70) = puVar6[0x12];
        *(undefined4 *)(iVar3 + 0x54) = puVar6[0xc];
        *(undefined4 *)(iVar3 + 0x58) = puVar6[0xd];
        *(undefined4 *)(iVar3 + 0x5c) = puVar6[0xe];
        *(undefined4 *)(iVar3 + 0x60) = 0x3f800000;
        *(undefined4 *)(iVar3 + 0x94) = puVar6[0x16];
        *(undefined4 *)(iVar3 + 0x98) = puVar6[0x17];
        *(undefined4 *)(iVar3 + 0x9c) = puVar6[0x18];
        *(undefined4 *)(iVar3 + 0xa0) = puVar6[0x19];
        *(undefined4 *)(iVar3 + 0x84) = puVar6[0x13];
        *(undefined4 *)(iVar3 + 0x88) = puVar6[0x14];
        *(undefined4 *)(iVar3 + 0x8c) = puVar6[0x15];
        *(undefined4 *)(iVar3 + 0x90) = 0x3f800000;
        *(undefined4 *)(iVar3 + 0xc4) = puVar6[0x1d];
        *(undefined4 *)(iVar3 + 200) = puVar6[0x1e];
        *(undefined4 *)(iVar3 + 0xcc) = puVar6[0x1f];
        *(undefined4 *)(iVar3 + 0xd0) = puVar6[0x20];
        *(undefined4 *)(iVar3 + 0xb4) = puVar6[0x1a];
        *(undefined4 *)(iVar3 + 0xb8) = puVar6[0x1b];
        *(undefined4 *)(iVar3 + 0xbc) = puVar6[0x1c];
        *(undefined4 *)(iVar3 + 0xc0) = 0x3f800000;
        *(undefined4 *)(iVar3 + 0xf4) = puVar6[0x24];
        *(undefined4 *)(iVar3 + 0xf8) = puVar6[0x25];
        *(undefined4 *)(iVar3 + 0xfc) = puVar6[0x26];
        *(undefined4 *)(iVar3 + 0x100) = puVar6[0x27];
        *(undefined4 *)(iVar3 + 0xe4) = puVar6[0x21];
        *(undefined4 *)(iVar3 + 0xe8) = puVar6[0x22];
        *(undefined4 *)(iVar3 + 0xec) = puVar6[0x23];
        uVar1 = puVar6[0x2b];
        *(undefined4 *)(iVar3 + 0xf0) = 0x3f800000;
        uVar2 = puVar6[0x2c];
        *(undefined4 *)(iVar3 + 0x124) = uVar1;
        uVar1 = puVar6[0x2d];
        *(undefined4 *)(iVar3 + 0x128) = uVar2;
        *(undefined4 *)(iVar3 + 300) = uVar1;
        *(undefined4 *)(iVar3 + 0x130) = puVar6[0x2e];
        *(undefined4 *)(iVar3 + 0x114) = puVar6[0x28];
        *(undefined4 *)(iVar3 + 0x118) = puVar6[0x29];
        *(undefined4 *)(iVar3 + 0x11c) = puVar6[0x2a];
        *(undefined4 *)(iVar3 + 0x120) = 0x3f800000;
        *(undefined4 *)(iVar3 + 0x154) = puVar6[0x32];
        *(undefined4 *)(iVar3 + 0x158) = puVar6[0x33];
        *(undefined4 *)(iVar3 + 0x15c) = puVar6[0x34];
        *(undefined4 *)(iVar3 + 0x160) = puVar6[0x35];
        *(undefined4 *)(iVar3 + 0x144) = puVar6[0x2f];
        *(undefined4 *)(iVar3 + 0x148) = puVar6[0x30];
        *(undefined4 *)(iVar3 + 0x14c) = puVar6[0x31];
        *(undefined4 *)(iVar3 + 0x150) = 0x3f800000;
        *(undefined4 *)(iVar3 + 0x184) = puVar6[0x39];
        *(undefined4 *)(iVar3 + 0x188) = puVar6[0x3a];
        *(undefined4 *)(iVar3 + 0x18c) = puVar6[0x3b];
        *(undefined4 *)(iVar3 + 400) = puVar6[0x3c];
        *(undefined4 *)(iVar3 + 0x174) = puVar6[0x36];
        *(undefined4 *)(iVar3 + 0x178) = puVar6[0x37];
        *(undefined4 *)(iVar3 + 0x17c) = puVar6[0x38];
        *(undefined4 *)(iVar3 + 0x180) = 0x3f800000;
        *(undefined4 *)(iVar3 + 0x1b4) = puVar6[0x40];
        *(undefined4 *)(iVar3 + 0x1b8) = puVar6[0x41];
        uVar1 = puVar6[0x43];
        *(undefined4 *)(iVar3 + 0x1bc) = puVar6[0x42];
        uVar2 = puVar6[0x3d];
        *(undefined4 *)(iVar3 + 0x1c0) = uVar1;
        uVar1 = puVar6[0x3e];
        *(undefined4 *)(iVar3 + 0x1a4) = uVar2;
        puVar6 = puVar6 + 0x3f;
        uVar2 = *puVar6;
        *(undefined4 *)(iVar3 + 0x1a8) = uVar1;
        *(undefined4 *)(iVar3 + 0x1ac) = uVar2;
        lVar9 = lVar9 + 0x1b0;
        *(undefined4 *)lVar9 = 0x3f800000;
        lVar10 = lVar10 + -1;
      } while (lVar10 != 0);
    }
    lVar9 = func_0x827f2600(*(undefined2 *)(iVar5 + 0x2c));
    func_0x82b5c170(0x4b1 - (ulonglong)(lVar9 == 0),0,param_2 + 0x2b0,param_2 + 0x2c0);
    func_0x82b5c170(((ulonglong)(*(uint *)(iVar5 + 0x356c) >> 0xd) & 0x1ffff) / 1000 + 0x4b0,1,
                    iVar4 + 0xbd0,iVar4 + 0xbe0);
  }
  else if (iVar5 != 0) {
    func_0x82d4fcd0(iVar5,param_2);
  }
  return;
}

