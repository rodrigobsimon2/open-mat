// rea decompile_all
// name: FUN_82b57a10
// address: 0x82b57a10
// body: available
// range: 0x82b57a10-0x82b57b4b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62d6050f46d011a795ae8d58c3e6683ad03ba80913213c4afb0910b08a26dfd8
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure4_probe/seeds.tsv (sha256 03e331685e061c1862db5c375b2a4a688326845b4a3879641a608f484be999f2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82b57a10(undefined8 param_1,ulonglong param_2,int param_3,undefined8 param_4,int param_5,
            int param_6,int param_7,int param_8)

{
  int iVar1;
  longlong lVar2;
  int *piVar4;
  undefined8 uVar3;
  int iVar5;
  double extraout_f1;
  double dVar6;
  
  lVar2 = FUN_82efc904();
  iVar5 = (int)param_2;
  piVar4 = (int *)lVar2;
  if (((iVar5 == 1) || (iVar5 == 2)) && (*(int *)(*piVar4 + 0xc5c) != 0)) {
    param_3 = 1;
  }
  if ((iVar5 < 3) &&
     (((iVar1 = iRam8333a234, iVar5 < 1 && (iVar1 = iRam8333a230, iVar5 != 0)) || (iVar1 != 0)))) {
    piVar4[(iVar5 + 2) * 7] = (int)(float)extraout_f1;
    piVar4[iVar5 * 7 + 0xd] = param_3;
    piVar4[iVar5 * 7 + 0x10] = param_6;
    piVar4[iVar5 * 7 + 0x12] = param_7;
    piVar4[iVar5 * 7 + 0x13] = param_8;
    iVar1 = *(int *)((int)((param_2 + 10 & 0xffffffff) << 2) + (int)piVar4);
    FUN_82efca20(*(undefined4 *)(iVar1 + 0x54),0,*(undefined4 *)(iVar1 + 0x78));
    dVar6 = 0.0;
    if (iVar5 == 0) {
      piVar4[0x11] = param_5;
      piVar4[0x34] = 0;
      piVar4[3] = param_5;
      piVar4[0x38] = 0;
      func_0x82235e70(0,lVar2 + 0xe0);
    }
    lVar2 = (param_2 & 0x7ffffff) * 0x20 + lVar2;
    iVar1 = (int)lVar2;
    if (*(int *)(iVar1 + 0x110) == 1) {
      piVar4[iVar5 * 7 + 0x11] = param_5;
      *(float *)(iVar1 + 0x108) = (float)dVar6;
      *(int *)(iVar1 + 0x110) = param_5;
      *(undefined4 *)(iVar1 + 0x11c) = 0;
      func_0x82235e70(dVar6,lVar2 + 0x11c);
    }
    uVar3 = 1;
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}

