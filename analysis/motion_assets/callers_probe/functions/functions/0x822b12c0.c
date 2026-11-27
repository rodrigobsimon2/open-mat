// rea decompile_all
// name: FUN_822b12c0
// address: 0x822b12c0
// body: available
// range: 0x822b12c0-0x822b19ef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_822b12c0(int param_1)

{
  float fVar1;
  int iVar3;
  undefined8 uVar2;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 auStack_30 [32];
  
  if (*(int *)(param_1 + 0x30) != 0) {
    return 1;
  }
  if ((*(int *)(param_1 + 0x2c) != -1) && (iVar3 = func_0x827a1f30(), iVar3 != 0)) {
    uVar2 = func_0x827a1f50(*(undefined4 *)(param_1 + 0x2c),0);
    *(int *)(param_1 + 0x30) = (int)uVar2;
    *(undefined4 *)(param_1 + 0x2c) = 0xffffffff;
    func_0x827a8198(auStack_30,uVar2,0);
    uVar2 = func_0x827a7cd8(auStack_30,0xffffffff8200f1a4);
    if ((int)uVar2 != -1) {
      uVar2 = func_0x827a7e90(auStack_30,uVar2);
      iVar4 = FUN_827a4b28(uVar2,0,0,0);
      iVar3 = *(int *)(iVar4 + 0xc);
      iVar7 = 0;
      if (3 < iVar3) {
        iVar6 = 0;
        do {
          iVar7 = iVar7 + 4;
          iVar5 = *(int *)(iVar4 + 0x14) + iVar6;
          fVar1 = *(float *)(iVar5 + 0x10);
          *(float *)(iVar5 + 0x10) = -*(float *)(iVar5 + 4);
          *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 4) = -fVar1;
          iVar5 = *(int *)(iVar4 + 0x14) + iVar6;
          fVar1 = *(float *)(iVar5 + 0x14);
          *(float *)(iVar5 + 0x14) = -*(float *)(iVar5 + 8);
          *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 8) = -fVar1;
          iVar5 = *(int *)(iVar4 + 0x14) + iVar6;
          fVar1 = *(float *)(iVar5 + 0x40);
          *(float *)(iVar5 + 0x40) = -*(float *)(iVar5 + 0x34);
          *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 0x34) = -fVar1;
          iVar5 = *(int *)(iVar4 + 0x14) + iVar6;
          fVar1 = *(float *)(iVar5 + 0x44);
          *(float *)(iVar5 + 0x44) = -*(float *)(iVar5 + 0x38);
          *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 0x38) = -fVar1;
          iVar5 = *(int *)(iVar4 + 0x14) + iVar6;
          fVar1 = *(float *)(iVar5 + 0x70);
          *(float *)(iVar5 + 0x70) = -*(float *)(iVar5 + 100);
          *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 100) = -fVar1;
          iVar5 = *(int *)(iVar4 + 0x14) + iVar6;
          fVar1 = *(float *)(iVar5 + 0x74);
          *(float *)(iVar5 + 0x74) = -*(float *)(iVar5 + 0x68);
          *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 0x68) = -fVar1;
          iVar5 = *(int *)(iVar4 + 0x14) + iVar6;
          fVar1 = *(float *)(iVar5 + 0xa0);
          *(float *)(iVar5 + 0xa0) = -*(float *)(iVar5 + 0x94);
          *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 0x94) = -fVar1;
          iVar5 = *(int *)(iVar4 + 0x14) + iVar6;
          fVar1 = *(float *)(iVar5 + 0xa4);
          *(float *)(iVar5 + 0xa4) = -*(float *)(iVar5 + 0x98);
          *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 0x98) = -fVar1;
          iVar6 = iVar6 + 0xc0;
        } while (iVar7 < iVar3 + -3);
      }
      if (iVar7 < iVar3) {
        iVar3 = iVar3 - iVar7;
        iVar7 = iVar7 * 0x30;
        do {
          iVar6 = *(int *)(iVar4 + 0x14) + iVar7;
          fVar1 = *(float *)(iVar6 + 0x10);
          *(float *)(iVar6 + 0x10) = -*(float *)(iVar6 + 4);
          *(float *)(*(int *)(iVar4 + 0x14) + iVar7 + 4) = -fVar1;
          iVar6 = *(int *)(iVar4 + 0x14) + iVar7;
          fVar1 = *(float *)(iVar6 + 0x14);
          *(float *)(iVar6 + 0x14) = -*(float *)(iVar6 + 8);
          *(float *)(*(int *)(iVar4 + 0x14) + iVar7 + 8) = -fVar1;
          iVar7 = iVar7 + 0x30;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
      iVar3 = *(int *)(iVar4 + 4);
      iVar7 = 0;
      if (3 < iVar3) {
        iVar6 = 0;
        do {
          iVar7 = iVar7 + 4;
          iVar5 = *(int *)(iVar4 + 0x18) + iVar6;
          *(float *)(iVar5 + 4) = -*(float *)(iVar5 + 4);
          iVar5 = *(int *)(iVar4 + 0x18) + iVar6;
          *(float *)(iVar5 + 8) = -*(float *)(iVar5 + 8);
          iVar5 = *(int *)(iVar4 + 0x18) + iVar6;
          *(float *)(iVar5 + 0x10) = -*(float *)(iVar5 + 0x10);
          iVar5 = *(int *)(iVar4 + 0x18) + iVar6;
          *(float *)(iVar5 + 0x14) = -*(float *)(iVar5 + 0x14);
          iVar5 = *(int *)(iVar4 + 0x18) + iVar6;
          *(float *)(iVar5 + 0x1c) = -*(float *)(iVar5 + 0x1c);
          iVar5 = *(int *)(iVar4 + 0x18) + iVar6;
          *(float *)(iVar5 + 0x20) = -*(float *)(iVar5 + 0x20);
          iVar5 = *(int *)(iVar4 + 0x18) + iVar6;
          *(float *)(iVar5 + 0x28) = -*(float *)(iVar5 + 0x28);
          iVar5 = *(int *)(iVar4 + 0x18) + iVar6;
          *(float *)(iVar5 + 0x2c) = -*(float *)(iVar5 + 0x2c);
          iVar6 = iVar6 + 0x30;
        } while (iVar7 < iVar3 + -3);
      }
      if (iVar7 < iVar3) {
        iVar3 = iVar3 - iVar7;
        iVar7 = iVar7 * 0xc;
        do {
          iVar6 = *(int *)(iVar4 + 0x18) + iVar7;
          *(float *)(iVar6 + 4) = -*(float *)(iVar6 + 4);
          iVar6 = *(int *)(iVar4 + 0x18) + iVar7;
          *(float *)(iVar6 + 8) = -*(float *)(iVar6 + 8);
          iVar7 = iVar7 + 0xc;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
    uVar2 = func_0x827a7cd8(auStack_30,0xffffffff8200f19c);
    if ((int)uVar2 != -1) {
      uVar2 = func_0x827a7e90(auStack_30,uVar2);
      iVar4 = FUN_827a4b28(uVar2,0,0,0);
      iVar3 = *(int *)(iVar4 + 0xc);
      iVar7 = 0;
      if (3 < iVar3) {
        iVar6 = 0;
        do {
          iVar7 = iVar7 + 4;
          iVar5 = iVar6 + *(int *)(iVar4 + 0x14);
          fVar1 = *(float *)(iVar5 + 0x10);
          *(float *)(iVar5 + 0x10) = -*(float *)(iVar5 + 4);
          *(float *)(iVar6 + *(int *)(iVar4 + 0x14) + 4) = -fVar1;
          iVar5 = iVar6 + *(int *)(iVar4 + 0x14);
          fVar1 = *(float *)(iVar5 + 0x14);
          *(float *)(iVar5 + 0x14) = -*(float *)(iVar5 + 8);
          *(float *)(iVar6 + *(int *)(iVar4 + 0x14) + 8) = -fVar1;
          iVar5 = iVar6 + *(int *)(iVar4 + 0x14);
          fVar1 = *(float *)(iVar5 + 0x40);
          *(float *)(iVar5 + 0x40) = -*(float *)(iVar5 + 0x34);
          *(float *)(iVar6 + *(int *)(iVar4 + 0x14) + 0x34) = -fVar1;
          iVar5 = iVar6 + *(int *)(iVar4 + 0x14);
          fVar1 = *(float *)(iVar5 + 0x44);
          *(float *)(iVar5 + 0x44) = -*(float *)(iVar5 + 0x38);
          *(float *)(iVar6 + *(int *)(iVar4 + 0x14) + 0x38) = -fVar1;
          iVar5 = iVar6 + *(int *)(iVar4 + 0x14);
          fVar1 = *(float *)(iVar5 + 0x70);
          *(float *)(iVar5 + 0x70) = -*(float *)(iVar5 + 100);
          *(float *)(iVar6 + *(int *)(iVar4 + 0x14) + 100) = -fVar1;
          iVar5 = iVar6 + *(int *)(iVar4 + 0x14);
          fVar1 = *(float *)(iVar5 + 0x74);
          *(float *)(iVar5 + 0x74) = -*(float *)(iVar5 + 0x68);
          *(float *)(iVar6 + *(int *)(iVar4 + 0x14) + 0x68) = -fVar1;
          iVar5 = iVar6 + *(int *)(iVar4 + 0x14);
          fVar1 = *(float *)(iVar5 + 0xa0);
          *(float *)(iVar5 + 0xa0) = -*(float *)(iVar5 + 0x94);
          *(float *)(iVar6 + *(int *)(iVar4 + 0x14) + 0x94) = -fVar1;
          iVar5 = iVar6 + *(int *)(iVar4 + 0x14);
          fVar1 = *(float *)(iVar5 + 0xa4);
          *(float *)(iVar5 + 0xa4) = -*(float *)(iVar5 + 0x98);
          *(float *)(iVar6 + *(int *)(iVar4 + 0x14) + 0x98) = -fVar1;
          iVar6 = iVar6 + 0xc0;
        } while (iVar7 < iVar3 + -3);
      }
      if (iVar7 < iVar3) {
        iVar3 = iVar3 - iVar7;
        iVar7 = iVar7 * 0x30;
        do {
          iVar6 = iVar7 + *(int *)(iVar4 + 0x14);
          fVar1 = *(float *)(iVar6 + 0x10);
          *(float *)(iVar6 + 0x10) = -*(float *)(iVar6 + 4);
          *(float *)(iVar7 + *(int *)(iVar4 + 0x14) + 4) = -fVar1;
          iVar6 = iVar7 + *(int *)(iVar4 + 0x14);
          fVar1 = *(float *)(iVar6 + 0x14);
          *(float *)(iVar6 + 0x14) = -*(float *)(iVar6 + 8);
          *(float *)(iVar7 + *(int *)(iVar4 + 0x14) + 8) = -fVar1;
          iVar7 = iVar7 + 0x30;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
      iVar3 = *(int *)(iVar4 + 4);
      iVar7 = 0;
      if (3 < iVar3) {
        iVar6 = 0;
        do {
          iVar7 = iVar7 + 4;
          iVar5 = iVar6 + *(int *)(iVar4 + 0x18);
          *(float *)(iVar5 + 4) = -*(float *)(iVar5 + 4);
          iVar5 = iVar6 + *(int *)(iVar4 + 0x18);
          *(float *)(iVar5 + 8) = -*(float *)(iVar5 + 8);
          iVar5 = iVar6 + *(int *)(iVar4 + 0x18);
          *(float *)(iVar5 + 0x10) = -*(float *)(iVar5 + 0x10);
          iVar5 = iVar6 + *(int *)(iVar4 + 0x18);
          *(float *)(iVar5 + 0x14) = -*(float *)(iVar5 + 0x14);
          iVar5 = iVar6 + *(int *)(iVar4 + 0x18);
          *(float *)(iVar5 + 0x1c) = -*(float *)(iVar5 + 0x1c);
          iVar5 = iVar6 + *(int *)(iVar4 + 0x18);
          *(float *)(iVar5 + 0x20) = -*(float *)(iVar5 + 0x20);
          iVar5 = iVar6 + *(int *)(iVar4 + 0x18);
          *(float *)(iVar5 + 0x28) = -*(float *)(iVar5 + 0x28);
          iVar5 = iVar6 + *(int *)(iVar4 + 0x18);
          *(float *)(iVar5 + 0x2c) = -*(float *)(iVar5 + 0x2c);
          iVar6 = iVar6 + 0x30;
        } while (iVar7 < iVar3 + -3);
      }
      if (iVar7 < iVar3) {
        iVar3 = iVar3 - iVar7;
        iVar7 = iVar7 * 0xc;
        do {
          iVar6 = iVar7 + *(int *)(iVar4 + 0x18);
          *(float *)(iVar6 + 4) = -*(float *)(iVar6 + 4);
          iVar6 = iVar7 + *(int *)(iVar4 + 0x18);
          *(float *)(iVar6 + 8) = -*(float *)(iVar6 + 8);
          iVar7 = iVar7 + 0xc;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
    func_0x827a8250(auStack_30);
    return 1;
  }
  return 0;
}

