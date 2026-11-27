// rea decompile_all
// name: entry
// address: 0x82e32408
// body: available
// range: 0x82e32408-0x82e3256f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa8a32a9fc50091bd66ac2f4487f92f104820d3b5b1fd9ed4aba0f3b1f18e3b0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_octagon_probe/seeds.tsv (sha256 6de7f5b0ea2f9c11c5e4042694f7949d48f2e92d561597adb0313b3501aec78e: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int entry(undefined8 param_1,int param_2,undefined8 param_3,int param_4)

{
  uint uVar1;
  int iVar3;
  int iVar4;
  char cVar7;
  int *piVar5;
  int *piVar6;
  undefined8 uVar2;
  longlong lVar8;
  undefined1 auStack_e0 [2];
  undefined1 uStack_de;
  undefined8 uStack_d8;
  undefined1 auStack_d0 [80];
  undefined1 auStack_80 [128];
  
  iVar3 = FUN_82efc904();
  iVar4 = func_0x82ea1808(*(undefined4 *)(param_2 + 4));
  lVar8 = (longlong)(*(float *)(iVar4 + 0x210) * 10.0 + 10.0);
  uStack_d8._4_4_ = (uint)lVar8;
  if (0x13 < uStack_d8._4_4_) {
    uStack_d8._4_4_ = 0x13;
  }
  uStack_de = 0;
  uVar1 = uStack_d8._4_4_;
  uStack_d8 = lVar8;
  func_0x827a0878(auStack_e0,3,0xffffffff820012c8,uVar1);
  func_0x82d86578(iVar3,*(undefined4 *)(*(int *)(param_2 + 4) + 0x552c),*(int *)(param_2 + 4),
                  auStack_e0);
  cVar7 = func_0x82904660(iVar3);
  if (cVar7 != '\0') {
    iVar4 = *(int *)(param_2 + 4);
    FUN_82efcac0(auStack_d0,(ulonglong)*(uint *)(iVar4 + 0x6f14) + 0x330,0x50);
    piVar5 = (int *)func_0x82b9c7e8(iVar4,auStack_d0);
    piVar6 = (int *)func_0x82b9c7e8(*(undefined4 *)(param_2 + 4),iVar3);
    if (piVar6 != (int *)0x0) {
      if (((piVar5 == (int *)0x0) || (*piVar5 == *piVar6)) ||
         ((iVar4 = func_0x82e31530(*(undefined4 *)(param_2 + 4)), iVar4 == 0 &&
          (*(int *)(param_2 + 0xc0) == 0)))) {
        if (param_4 == 0) {
          uVar2 = func_0x82b9c968(*(undefined4 *)(param_2 + 4),iVar3);
          uVar2 = func_0x82c8dba0(auStack_80,*(undefined4 *)(param_2 + 4),iVar3,uVar2);
          FUN_82efcac0(iVar3,uVar2,0x50);
        }
      }
      else {
        *(undefined4 *)(iVar3 + 4) = 0;
        *(undefined4 *)(iVar3 + 0xc) = 0xffffffff;
      }
    }
  }
  return iVar3;
}

