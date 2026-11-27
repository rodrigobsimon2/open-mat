// rea decompile_all
// name: FUN_82bad640
// address: 0x82bad640
// body: available
// range: 0x82bad640-0x82bad777 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82bad640(int param_1,uint param_2,undefined8 param_3)

{
  ulonglong uVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  
  iVar3 = *(int *)(param_1 + 0x7c4);
  dVar6 = 0.0;
  if (iVar3 == 0) goto LAB_82bad6f4;
  if (param_2 == 0xfffffffd) {
    uVar1 = func_0x82ba4bd8(iVar3);
LAB_82bad6b0:
    if ((uVar1 & 0xffffffff) == 0) goto LAB_82bad6f4;
    if (param_2 != 0xfffffffd) {
      if ((param_2 != 0xfffffffe) && (param_2 != 0xffffffff)) goto LAB_82bad6f4;
      goto LAB_82bad6d8;
    }
    uVar4 = 0x20;
  }
  else {
    if (param_2 == 0xfffffffe) {
LAB_82bad6a8:
      uVar1 = func_0x82ba4fe8(iVar3);
      goto LAB_82bad6b0;
    }
    if (param_2 != 0xffffffff) goto LAB_82bad6f4;
    uVar1 = func_0x82ba4e48(iVar3);
    if ((uVar1 & 0xffffffff) == 0) goto LAB_82bad6a8;
LAB_82bad6d8:
    uVar4 = 0x22;
  }
  iVar2 = func_0x82c1e0b8(dVar6,uVar1,uVar4,param_3,0);
  if (iVar2 != 0) {
    param_2 = (uint)*(ushort *)(iVar2 + 2);
  }
LAB_82bad6f4:
  dVar5 = (double)func_0x82b989e0(iVar3,1);
  dVar7 = 1.0;
  if (dVar5 == 1.0) {
    dVar5 = (double)func_0x82b98b18(iVar3,10);
  }
  if (dVar5 == dVar6) {
    dVar5 = dVar7;
  }
  iVar3 = (int)((double)(longlong)(int)param_2 / dVar5);
  if (iVar3 == 0) {
    iVar3 = 1;
  }
  return iVar3;
}

