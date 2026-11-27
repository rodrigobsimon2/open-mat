// rea decompile_all
// name: FUN_82efbe48
// address: 0x82efbe48
// body: available
// range: 0x82efbe48-0x82efbfdb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b9fb3608a10c48993a8d241a3def90780b5104470945d1f005eb3dc2597c15f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/controller_bridge_probe/seeds.tsv (sha256 824074224d8643dd6a05a2c54188e6a497f47b5d8a7f9e2e0b04791076acdf84: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

int * FUN_82efbe48(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                  undefined8 param_5,undefined8 param_6)

{
  int *piVar2;
  ulonglong uVar1;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_180 [2];
  int local_178;
  undefined1 auStack_170 [32];
  undefined1 local_150;
  undefined1 auStack_14f [335];
  
  piVar2 = (int *)FUN_82efc8f8();
  local_180[0] = 0;
  local_178 = 0;
  if (*(int *)param_2 == 0) {
    *piVar2 = 0;
    piVar2[1] = 0;
    piVar2[2] = 0;
    return piVar2;
  }
  func_0x827a8198(auStack_170,*(int *)param_2,0);
  local_150 = 0;
  FUN_82efca20(auStack_14f,0,0xff);
  if (-1 < (int)param_6) {
    func_0x827a0878(&local_150,0x100,0xffffffff821625c4,param_6);
    uVar1 = func_0x82c67238(auStack_170,&local_150);
    if ((uVar1 & 0xffffffff) != 0) {
      piVar3 = (int *)func_0x82efb798(local_180,param_2,param_3,param_4,param_5,uVar1);
      iVar5 = piVar3[1];
      iVar4 = piVar3[2];
      iVar6 = 0;
      if (*piVar3 != 0) {
        *piVar2 = *piVar3;
        piVar2[1] = iVar5;
        piVar2[2] = iVar4;
        func_0x827a8250(auStack_170);
        return piVar2;
      }
      goto LAB_82efbf6c;
    }
  }
  iVar5 = 0;
  iVar4 = local_178;
  iVar6 = local_180[0];
LAB_82efbf6c:
  func_0x827a0878(&local_150,0x100,0xffffffff821625b8);
  uVar1 = func_0x82c67238(auStack_170,&local_150);
  if ((uVar1 & 0xffffffff) != 0) {
    piVar3 = (int *)func_0x82efb798(local_180,param_2,param_3,param_4,param_5,uVar1);
    iVar6 = *piVar3;
    iVar5 = piVar3[1];
    iVar4 = piVar3[2];
  }
  *piVar2 = iVar6;
  piVar2[1] = iVar5;
  piVar2[2] = iVar4;
  func_0x827a8250(auStack_170);
  return piVar2;
}

