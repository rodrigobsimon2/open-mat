// rea decompile_all
// name: FUN_82bad778
// address: 0x82bad778
// body: available
// range: 0x82bad778-0x82bad93f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82bad778(undefined8 param_1,ulonglong param_2,undefined8 param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  uint uVar8;
  int iVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  
  iVar3 = FUN_82efc904();
  iVar2 = *(int *)(iVar3 + 0x7c4);
  iVar9 = (int)param_2;
  if (iVar2 != 0) {
    if (iVar9 == -3) {
      iVar4 = func_0x82ba4bd8(iVar2);
    }
    else if (iVar9 == -2) {
      iVar4 = func_0x82ba4fe8(iVar2);
    }
    else {
      if (iVar9 != -1) goto LAB_82bad864;
      iVar4 = func_0x82ba4e48(iVar2);
    }
    if (iVar4 != 0) {
      if (iVar9 == -3) {
        uVar7 = 0x21;
      }
      else {
        if ((iVar9 != -2) && (iVar9 != -1)) goto LAB_82bad864;
        uVar7 = 0x23;
      }
      dVar11 = 0.0;
      iVar5 = func_0x82c1e0b8(0,iVar4,uVar7,param_3,0);
      if (iVar5 != 0) {
        uVar1 = *(ushort *)(iVar5 + 2);
        uVar8 = (uint)uVar1;
        iVar5 = *(int *)(iVar4 + 0xce8);
        if ((iVar5 < (int)(uint)uVar1) && (-1 < iVar5)) {
          uVar8 = (uint)uVar1 - iVar5;
        }
        iVar5 = uVar8 - *(int *)(iVar3 + 0x3308);
        if (iVar5 < 1) {
          iVar5 = 1;
        }
        if (iVar5 != iVar9) {
          *(undefined4 *)(iVar3 + 0x3214) = 0;
          dVar10 = (double)func_0x82b989e0(iVar2,1);
          dVar12 = 1.0;
          if (dVar10 == 1.0) {
            dVar10 = (double)func_0x82b98b18(iVar2,10);
          }
          if (dVar10 == dVar11) {
            dVar10 = dVar12;
          }
          dVar11 = (double)(float)(dVar12 / dVar10);
          *(int *)(iVar3 + 0x31e4) = (int)((double)*(float *)(iVar4 + 0xb88) * dVar11);
          *(int *)(iVar3 + 0x31e8) = (int)((double)*(float *)(iVar4 + 0xb88) * dVar11);
          if (iVar9 == -3) {
            uVar6 = FUN_82bad640(iVar3,0xfffffffffffffffd);
            *(undefined4 *)(iVar3 + 0x31ec) = uVar6;
          }
          if ((int)((double)(longlong)iVar5 * dVar11) != 0) {
            return (ulonglong)(uint)(int)((double)(longlong)iVar5 * dVar11);
          }
          return 1;
        }
      }
    }
  }
LAB_82bad864:
  *(int *)(iVar3 + 0x3214) = iVar9;
  return param_2;
}

