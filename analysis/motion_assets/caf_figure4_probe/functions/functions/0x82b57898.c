// rea decompile_all
// name: FUN_82b57898
// address: 0x82b57898
// body: available
// range: 0x82b57898-0x82b5797f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62d6050f46d011a795ae8d58c3e6683ad03ba80913213c4afb0910b08a26dfd8
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure4_probe/seeds.tsv (sha256 03e331685e061c1862db5c375b2a4a688326845b4a3879641a608f484be999f2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82b57898(undefined8 param_1,ulonglong param_2,undefined4 param_3,undefined8 param_4,
                      undefined8 param_5)

{
  int iVar1;
  int iVar3;
  ulonglong uVar2;
  double extraout_f1;
  double dVar4;
  double dVar5;
  
  iVar3 = FUN_82efc900();
  dVar4 = extraout_f1;
  uVar2 = func_0x82b55998();
  if ((uVar2 & 0xffffffff) != 0) {
    *(undefined4 *)((int)((param_2 & 0xffffffff) << 5) + iVar3 + 0x110) = 1;
    iVar1 = (int)((param_2 + 10 & 0x3fffffff) << 2);
    *(undefined4 *)(*(int *)(iVar1 + iVar3) + 0x274) = 0;
    dVar5 = 0.0;
    (**(code **)(**(int **)(iVar1 + iVar3) + 0x18))
              (0,*(int **)(iVar1 + iVar3),uVar2,0xffffffff82140000,0,param_5);
    *(undefined4 *)(*(int *)(iVar1 + iVar3) + 0x274) = 1;
    *(float *)(*(int *)(iVar1 + iVar3) + 0x1cc) = (float)dVar4;
    iVar1 = (int)param_2 * 0x1c + iVar3;
    uVar2 = 1;
    *(float *)((int)((param_2 + 0x13 & 0xffffffff) << 3) + iVar3) = (float)dVar4;
    *(float *)((int)((param_2 & 0xffffffff) << 3) + iVar3 + 0x94) = (float)dVar5;
    *(undefined4 *)(iVar1 + 0x3c) = param_3;
    *(undefined4 *)(iVar1 + 0x34) = 0xffffffff;
    *(int *)(iVar1 + 0x4c) = (int)param_5;
  }
  return uVar2;
}

