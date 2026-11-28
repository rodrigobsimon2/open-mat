// rea decompile_all
// name: FUN_82b57738
// address: 0x82b57738
// body: available
// range: 0x82b57738-0x82b57897 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62d6050f46d011a795ae8d58c3e6683ad03ba80913213c4afb0910b08a26dfd8
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure4_probe/seeds.tsv (sha256 03e331685e061c1862db5c375b2a4a688326845b4a3879641a608f484be999f2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82b57738(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
            undefined8 param_5)

{
  code *pcVar1;
  int iVar4;
  undefined8 uVar2;
  ulonglong uVar3;
  int *piVar5;
  double extraout_f1;
  double dVar6;
  double dVar7;
  undefined1 auStack_50 [80];
  
  iVar4 = FUN_82efc908();
  if ((iRam8333a230 != 0) && (-1 < (int)param_2)) {
    piVar5 = piRam835749b4;
    if (*(int **)(iVar4 + 0x1a0) != (int *)0x0) {
      piVar5 = *(int **)(iVar4 + 0x1a0);
    }
    if (piVar5 != (int *)0x0) {
      dVar6 = extraout_f1;
      FUN_82efe788(auStack_50,0xffffffff821342e0,param_2);
      uVar2 = (**(code **)(*piVar5 + 0xc))(piVar5,auStack_50);
      if ((((int)uVar2 != -1) &&
          (uVar3 = (**(code **)(*piVar5 + 0x14))(piVar5,uVar2), (uVar3 & 0xffffffff) != 0)) &&
         (uVar3 = func_0x827a4b28(uVar3,0,0,0), (uVar3 & 0xffffffff) != 0)) {
        *(undefined4 *)(iVar4 + 0xc) = 1;
        *(undefined4 *)(iVar4 + 0x18c) = 1;
        *(undefined4 *)(*(int *)(iVar4 + 0x28) + 0x274) = 0;
        dVar7 = 0.0;
        pcVar1 = *(code **)(**(int **)(iVar4 + 0x28) + 0x18);
        (*pcVar1)(0,*(int **)(iVar4 + 0x28),uVar3,pcVar1,0,param_5);
        *(undefined4 *)(*(int *)(iVar4 + 0x28) + 0x274) = 1;
        *(float *)(*(int *)(iVar4 + 0x28) + 0x1cc) = (float)dVar6;
        *(float *)(iVar4 + 0x98) = (float)dVar6;
        *(float *)(iVar4 + 0x94) = (float)dVar7;
        *(int *)(iVar4 + 0x3c) = (int)param_2;
        *(undefined4 *)(iVar4 + 0x34) = 0xffffffff;
        *(int *)(iVar4 + 0x4c) = (int)param_5;
        return 1;
      }
    }
  }
  return 0;
}

