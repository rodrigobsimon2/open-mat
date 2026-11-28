// rea decompile_all
// name: FUN_82b57b50
// address: 0x82b57b50
// body: available
// range: 0x82b57b50-0x82b57c53 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62d6050f46d011a795ae8d58c3e6683ad03ba80913213c4afb0910b08a26dfd8
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure4_probe/seeds.tsv (sha256 03e331685e061c1862db5c375b2a4a688326845b4a3879641a608f484be999f2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b57b50(undefined8 param_1,undefined8 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  double dVar5;
  
  iVar2 = FUN_82efc904();
  if (((*(int *)(iVar2 + 0xc4) == -1) || (*(int *)(iVar2 + 0xc4) != (int)param_2)) &&
     (iVar3 = func_0x82b55ab8(iVar2,param_2), iVar3 != 0)) {
    *(int *)(iVar2 + 0xd4) = (int)param_2;
    *(undefined4 *)(iVar2 + 0xdc) = param_3;
    *(undefined4 *)(iVar2 + 0xec) = param_4;
    if (*(int *)(iVar2 + 0xe0) == 0) {
      *(undefined4 *)(iVar2 + 200) = *(undefined4 *)(iVar2 + 0x34);
    }
    *(int *)(iVar2 + 0xe0) = iVar3;
    dVar5 = 0.0;
    func_0x82235e70(0,(int *)(iVar2 + 0xe0));
    iVar3 = 0;
    *(float *)(iVar2 + 0xd0) = (float)dVar5;
    *(undefined4 *)(iVar2 + 0xd8) = 0;
    if (0 < *(int *)(iVar2 + 0x100)) {
      if (iRam83574a00 != 0) {
        if ((*(int *)(iRam83574a00 + 8) == 2) && (param_5 != 0)) {
          uVar4 = func_0x82ecf7e8(10,0);
        }
        else {
          uVar4 = func_0x827a87d0();
        }
        uVar1 = *(uint *)(iVar2 + 0x100);
        trapWord(6,(ulonglong)uVar1,0);
        iVar3 = uVar4 - (uVar4 / uVar1) * uVar1;
      }
    }
    *(int *)(iVar2 + 0x104) = *(int *)(iVar2 + 0xfc) + iVar3;
  }
  return;
}

