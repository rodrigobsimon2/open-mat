// rea decompile_all
// name: FUN_82d76ba0
// address: 0x82d76ba0
// body: available
// range: 0x82d76ba0-0x82d76c83 inclusive
// range: 0x82d76e44-0x82d76e67 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d76ba0(int param_1)

{
  float fVar1;
  int iVar3;
  longlong lVar2;
  undefined4 uVar4;
  int *piVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  
  piVar5 = (int *)(param_1 + 0x3a50);
  func_0x82b9a2f0(piVar5);
  iVar3 = func_0x82ba4bd8(param_1);
  if (iVar3 != 0) {
    lVar2 = func_0x82ba4bd8(param_1);
    iVar3 = func_0x82b9c870(param_1,lVar2 + 0x330);
    if (iVar3 != 0) {
      lVar2 = func_0x82ba4bd8(param_1);
      iVar3 = func_0x82b9c870(param_1,lVar2 + 0x330);
      dVar6 = 0.009999999776482582;
      fVar1 = (float)((double)(*(uint *)(iVar3 + 0x94) >> 0xb & 0x7f) * 0.009999999776482582);
      dVar8 = (double)fVar1;
      if ((0.0 <= dVar8) && (dVar7 = 1.0, dVar8 <= 1.0)) {
        switch(*(byte *)(iVar3 + 0x24) & 0x1f) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
        case 7:
        case 0xb:
          uVar4 = func_0x82ba5760(param_1,1);
          *piVar5 = ((uint)LZCOUNT(uVar4) >> 5) + 0x15;
          *(float *)(param_1 + 0x3a70) = (float)dVar8;
          *(float *)(param_1 + 0x3a74) = (float)dVar8;
          *(float *)(param_1 + 0x3a78) = (float)dVar8;
          *(float *)(param_1 + 0x3a7c) = (float)dVar8;
          break;
        case 4:
        case 10:
          uVar4 = func_0x82ba5760(param_1,1);
          *piVar5 = ((uint)LZCOUNT(uVar4) >> 5) + 0x13;
          *(float *)(param_1 + 0x3a70) = (float)dVar7;
          *(float *)(param_1 + 0x3a74) = (float)dVar7;
          *(float *)(param_1 + 0x3a78) = (float)dVar7;
          *(float *)(param_1 + 0x3a7c) = (float)dVar8;
          *(undefined4 *)(param_1 + 0x3a80) = 1;
          break;
        case 9:
          *piVar5 = 0x15;
          *(undefined4 *)(param_1 + 0x3a54) = 0x16;
          *(float *)(param_1 + 0x3a70) = fVar1;
          *(float *)(param_1 + 0x3a74) = fVar1;
          *(float *)(param_1 + 0x3a78) = fVar1;
          *(float *)(param_1 + 0x3a7c) = fVar1;
          *(float *)(param_1 + 0x3aa0) = fVar1;
          *(float *)(param_1 + 0x3aa4) = fVar1;
          *(float *)(param_1 + 0x3aa8) = fVar1;
          *(float *)(param_1 + 0x3aac) = fVar1;
          break;
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x18:
        case 0x1a:
          uVar4 = func_0x82ba5760(param_1,3);
          *piVar5 = ((uint)LZCOUNT(uVar4) >> 5) + 8;
          *(float *)(param_1 + 0x3a70) = (float)dVar8;
          *(float *)(param_1 + 0x3a74) = (float)dVar8;
          *(float *)(param_1 + 0x3a78) = (float)dVar8;
          *(float *)(param_1 + 0x3a7c) = (float)dVar8;
          break;
        case 0x14:
        case 0x17:
        case 0x19:
          iVar3 = func_0x82ba5760(param_1,3);
          if (iVar3 == 0) {
            iVar3 = 7;
            uVar4 = 9;
          }
          else {
            iVar3 = 6;
            uVar4 = 8;
          }
          *(undefined4 *)(param_1 + 0x3a54) = uVar4;
          *piVar5 = iVar3;
          *(float *)(param_1 + 0x3a70) = (float)dVar7;
          *(float *)(param_1 + 0x3a74) = (float)dVar7;
          *(float *)(param_1 + 0x3a78) = (float)dVar7;
          *(float *)(param_1 + 0x3a7c) = (float)dVar8;
          *(float *)(param_1 + 0x3aa0) = (float)dVar6;
          *(float *)(param_1 + 0x3aa4) = (float)dVar6;
          *(float *)(param_1 + 0x3aa8) = (float)dVar6;
          *(float *)(param_1 + 0x3aac) = (float)dVar6;
          break;
        case 0x15:
        case 0x16:
          uVar4 = func_0x82ba5760(param_1,3);
          *piVar5 = ((uint)LZCOUNT(uVar4) >> 5) + 4;
          *(float *)(param_1 + 0x3a70) = (float)dVar7;
          *(float *)(param_1 + 0x3a74) = (float)dVar7;
          *(float *)(param_1 + 0x3a78) = (float)dVar7;
          *(float *)(param_1 + 0x3a7c) = (float)dVar8;
          *(undefined4 *)(param_1 + 0x3a80) = 1;
        }
      }
    }
  }
  return;
}

