// rea decompile_all
// name: FUN_82bcb480
// address: 0x82bcb480
// body: available
// range: 0x82bcb480-0x82bcb893 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bcb480(int *param_1)

{
  float fVar1;
  ulonglong uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  uVar2 = func_0x82cc62f0(*(undefined4 *)(*param_1 + 0x18),0x22);
  if ((uVar2 & 0xffffffff) != 0) {
    iVar3 = FUN_827a4b28(uVar2,0,0,0);
    iVar4 = *(int *)(iVar3 + 0xc);
    iVar8 = 0;
    if (3 < iVar4) {
      iVar7 = 0;
      do {
        iVar8 = iVar8 + 4;
        iVar6 = *(int *)(iVar3 + 0x14) + iVar7;
        fVar1 = *(float *)(iVar6 + 0x10);
        *(float *)(iVar6 + 0x10) = -*(float *)(iVar6 + 4);
        *(float *)(*(int *)(iVar3 + 0x14) + iVar7 + 4) = -fVar1;
        iVar6 = *(int *)(iVar3 + 0x14) + iVar7;
        fVar1 = *(float *)(iVar6 + 0x14);
        *(float *)(iVar6 + 0x14) = -*(float *)(iVar6 + 8);
        *(float *)(*(int *)(iVar3 + 0x14) + iVar7 + 8) = -fVar1;
        iVar6 = *(int *)(iVar3 + 0x14) + iVar7;
        fVar1 = *(float *)(iVar6 + 0x40);
        *(float *)(iVar6 + 0x40) = -*(float *)(iVar6 + 0x34);
        *(float *)(*(int *)(iVar3 + 0x14) + iVar7 + 0x34) = -fVar1;
        iVar6 = *(int *)(iVar3 + 0x14) + iVar7;
        fVar1 = *(float *)(iVar6 + 0x44);
        *(float *)(iVar6 + 0x44) = -*(float *)(iVar6 + 0x38);
        *(float *)(*(int *)(iVar3 + 0x14) + iVar7 + 0x38) = -fVar1;
        iVar6 = *(int *)(iVar3 + 0x14) + iVar7;
        fVar1 = *(float *)(iVar6 + 0x70);
        *(float *)(iVar6 + 0x70) = -*(float *)(iVar6 + 100);
        *(float *)(*(int *)(iVar3 + 0x14) + iVar7 + 100) = -fVar1;
        iVar6 = *(int *)(iVar3 + 0x14) + iVar7;
        fVar1 = *(float *)(iVar6 + 0x74);
        *(float *)(iVar6 + 0x74) = -*(float *)(iVar6 + 0x68);
        *(float *)(*(int *)(iVar3 + 0x14) + iVar7 + 0x68) = -fVar1;
        iVar6 = *(int *)(iVar3 + 0x14) + iVar7;
        fVar1 = *(float *)(iVar6 + 0xa0);
        *(float *)(iVar6 + 0xa0) = -*(float *)(iVar6 + 0x94);
        *(float *)(*(int *)(iVar3 + 0x14) + iVar7 + 0x94) = -fVar1;
        iVar6 = *(int *)(iVar3 + 0x14) + iVar7;
        fVar1 = *(float *)(iVar6 + 0xa4);
        *(float *)(iVar6 + 0xa4) = -*(float *)(iVar6 + 0x98);
        *(float *)(*(int *)(iVar3 + 0x14) + iVar7 + 0x98) = -fVar1;
        iVar7 = iVar7 + 0xc0;
      } while (iVar8 < iVar4 + -3);
    }
    if (iVar8 < iVar4) {
      iVar4 = iVar4 - iVar8;
      iVar8 = iVar8 * 0x30;
      do {
        iVar7 = *(int *)(iVar3 + 0x14) + iVar8;
        fVar1 = *(float *)(iVar7 + 0x10);
        *(float *)(iVar7 + 0x10) = -*(float *)(iVar7 + 4);
        *(float *)(*(int *)(iVar3 + 0x14) + iVar8 + 4) = -fVar1;
        iVar7 = *(int *)(iVar3 + 0x14) + iVar8;
        fVar1 = *(float *)(iVar7 + 0x14);
        *(float *)(iVar7 + 0x14) = -*(float *)(iVar7 + 8);
        *(float *)(*(int *)(iVar3 + 0x14) + iVar8 + 8) = -fVar1;
        iVar8 = iVar8 + 0x30;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    iVar4 = *(int *)(iVar3 + 4);
    iVar8 = 0;
    if (3 < iVar4) {
      iVar7 = 0;
      do {
        iVar8 = iVar8 + 4;
        iVar6 = *(int *)(iVar3 + 0x18) + iVar7;
        *(float *)(iVar6 + 4) = -*(float *)(iVar6 + 4);
        iVar6 = *(int *)(iVar3 + 0x18) + iVar7;
        *(float *)(iVar6 + 8) = -*(float *)(iVar6 + 8);
        iVar6 = *(int *)(iVar3 + 0x18) + iVar7;
        *(float *)(iVar6 + 0x10) = -*(float *)(iVar6 + 0x10);
        iVar6 = *(int *)(iVar3 + 0x18) + iVar7;
        *(float *)(iVar6 + 0x14) = -*(float *)(iVar6 + 0x14);
        iVar6 = *(int *)(iVar3 + 0x18) + iVar7;
        *(float *)(iVar6 + 0x1c) = -*(float *)(iVar6 + 0x1c);
        iVar6 = *(int *)(iVar3 + 0x18) + iVar7;
        *(float *)(iVar6 + 0x20) = -*(float *)(iVar6 + 0x20);
        iVar6 = *(int *)(iVar3 + 0x18) + iVar7;
        *(float *)(iVar6 + 0x28) = -*(float *)(iVar6 + 0x28);
        iVar6 = *(int *)(iVar3 + 0x18) + iVar7;
        *(float *)(iVar6 + 0x2c) = -*(float *)(iVar6 + 0x2c);
        iVar7 = iVar7 + 0x30;
      } while (iVar8 < iVar4 + -3);
    }
    if (iVar8 < iVar4) {
      iVar4 = iVar4 - iVar8;
      iVar8 = iVar8 * 0xc;
      do {
        iVar7 = *(int *)(iVar3 + 0x18) + iVar8;
        *(float *)(iVar7 + 4) = -*(float *)(iVar7 + 4);
        iVar7 = *(int *)(iVar3 + 0x18) + iVar8;
        *(float *)(iVar7 + 8) = -*(float *)(iVar7 + 8);
        iVar8 = iVar8 + 0xc;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    func_0x82c49338(param_1 + 0x674,iVar3);
    func_0x82c49338(param_1 + 0x6b4,iVar3);
    param_1[0x670] = iVar3;
    func_0x82bca2c8(param_1);
    iVar4 = 0;
    if (0 < param_1[0x608]) {
      piVar5 = param_1 + 0x111;
      do {
        iVar3 = piVar5[-1];
        if ((-1 < iVar3) && (iVar3 < 0x14)) {
          if (*piVar5 == 0) {
            param_1[iVar3 * 5 + 0x60f] = param_1[iVar3 * 5 + 0x60f] + 1;
          }
          else {
            param_1[iVar3 * 5 + 0x610] = param_1[iVar3 * 5 + 0x610] + 1;
          }
        }
        iVar4 = iVar4 + 1;
        piVar5 = piVar5 + 0x20;
      } while (iVar4 < param_1[0x608]);
    }
  }
  return;
}

