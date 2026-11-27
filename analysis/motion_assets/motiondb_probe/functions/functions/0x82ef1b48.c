// rea decompile_all
// name: FUN_82ef1b48
// address: 0x82ef1b48
// body: available
// range: 0x82ef1b48-0x82ef1c3b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c01ff6c2f3c1dd81dbd71c743edda4fb2f8b9ac5179bb0c4bc955e4e440a8ed
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motiondb_probe/seeds.tsv (sha256 161fb56e5fec87923707d187b50c28ab72b710e08fd8e14d240364e6bbed9a96: 31 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 30 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ef1b48(undefined8 param_1,ulonglong param_2,ulonglong param_3,undefined8 param_4,
                 int param_5)

{
  int iVar1;
  int *piVar3;
  undefined8 uVar2;
  undefined4 uVar4;
  int iVar5;
  undefined8 uVar6;
  undefined1 auStack_50 [80];
  
  iVar5 = (int)param_4;
  uVar4 = (undefined4)((ulonglong)param_4 >> 0x20);
  piVar3 = (int *)FUN_82efc904();
  uVar6 = CONCAT44(uVar4,iVar5);
  if (7 < (param_2 & 0xffffffff)) {
    return;
  }
  if (7 < (int)param_3) {
    return;
  }
  if ((iVar5 < 0) && (param_5 == 0)) {
    return;
  }
  func_0x827a8080(*piVar3);
  if ((*piVar3 != 0) && (-1 < iVar5)) {
    FUN_82efe788(auStack_50,0xffffffff82160934,uVar6);
    uVar2 = (**(code **)(*(int *)*piVar3 + 0xc))((int *)*piVar3,auStack_50);
    if ((int)uVar2 != -1) {
      iVar1 = (int)((param_3 & 0xffffffff) << 4);
      *(int *)((int)piVar3 + iVar1 + 4) = iVar5;
      uVar4 = (**(code **)(*(int *)*piVar3 + 0x14))((int *)*piVar3,uVar2);
      *(undefined4 *)((int)piVar3 + iVar1 + 8) = uVar4;
      goto LAB_82ef1c20;
    }
  }
  if (param_5 != 0) {
    iVar5 = (int)((param_3 & 0xffffffff) << 4);
    uVar6 = 999;
    *(undefined4 *)((int)piVar3 + iVar5 + 4) = 999;
    *(int *)((int)piVar3 + iVar5 + 8) = param_5;
  }
LAB_82ef1c20:
  *(int *)((int)(((param_2 & 0x1fffffff) * 8 + param_3 + 0x21 & 0xffffffff) << 2) + (int)piVar3) =
       (int)uVar6;
  return;
}

