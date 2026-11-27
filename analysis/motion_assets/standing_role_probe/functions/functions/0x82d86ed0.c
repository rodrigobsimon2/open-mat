// rea decompile_all
// name: FUN_82d86ed0
// address: 0x82d86ed0
// body: available
// range: 0x82d86ed0-0x82d87213 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af72e3baa40aa3153619e598a2eff0e2fcb7ef3b7936a29ce2fdb5c0b5161a59
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_role_probe/seeds.tsv (sha256 af85dcb7cb629f2d22cd25d565646c41e237cb97fae54e7a6c47eaf3230629ac: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82d87074) */
/* WARNING: Removing unreachable block (ram,0x82d87080) */
/* WARNING: Removing unreachable block (ram,0x82d87090) */
/* WARNING: Removing unreachable block (ram,0x82d87094) */
/* WARNING: Removing unreachable block (ram,0x82d870a0) */
/* WARNING: Removing unreachable block (ram,0x82d870e0) */
/* WARNING: Removing unreachable block (ram,0x82d870e8) */
/* WARNING: Removing unreachable block (ram,0x82d870f8) */
/* WARNING: Removing unreachable block (ram,0x82d87110) */
/* WARNING: Removing unreachable block (ram,0x82d87114) */
/* WARNING: Removing unreachable block (ram,0x82d87180) */

undefined4 *
FUN_82d86ed0(undefined8 param_1,undefined8 param_2,undefined8 param_3,ulonglong param_4,
            undefined8 param_5,undefined8 param_6,undefined8 param_7,ulonglong param_8)

{
  int *piVar1;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined8 uVar2;
  undefined4 uVar6;
  undefined1 local_120 [32];
  undefined1 local_100 [80];
  undefined1 auStack_b0 [176];
  
  puVar3 = (undefined4 *)FUN_82efc8ec();
  iVar4 = func_0x82d70ff0(param_3);
  if (iVar4 == 0) {
    iVar4 = ((int *)*(int *)param_2)[0x154a];
    iVar5 = (**(code **)(*(int *)*(int *)param_2 + 0x180))();
    if (iVar5 != 0) {
      piVar1 = *(int **)(iVar4 + 0x1c);
      if (piVar1 != (int *)0x0) {
        param_3 = (**(code **)(*piVar1 + 4))(piVar1,param_3,param_3);
      }
      if ((int)param_5 == 9) {
        param_5 = 10;
      }
      else if ((int)param_5 == 10) {
        param_5 = 9;
      }
    }
    if ((param_8 & 0xffffffff) == 0) {
      uVar2 = func_0x82d84f90(auStack_b0,param_2,param_3,param_4,param_5,param_6,param_7,local_120);
      FUN_82efcac0(local_100,uVar2,0x50);
    }
    else {
      uVar2 = func_0x82d84f90(auStack_b0,param_2,param_3,param_4,param_5,param_6,param_7,param_8);
      FUN_82efcac0(local_100,uVar2,0x50);
    }
    if ((iVar5 != 0) && ((param_4 & 0xffffffff) != 0)) {
      piVar1 = *(int **)(iVar4 + 0x1c);
      uVar6 = *(undefined4 *)((int)param_4 + 4);
      if (piVar1 != (int *)0x0) {
        uVar6 = (**(code **)(*piVar1 + 4))();
      }
      *(undefined4 *)((int)param_4 + 4) = uVar6;
    }
    FUN_82efcac0(puVar3,local_100,0x50);
  }
  else {
    puVar3[2] = 0;
    *puVar3 = 0xffffffff;
    puVar3[4] = 0;
    puVar3[1] = 2;
    puVar3[7] = 0;
    puVar3[3] = 0xffffffff;
    puVar3[5] = 0;
    puVar3[6] = 0;
    puVar3[8] = 8;
    puVar3[9] = 1;
    puVar3[10] = 0;
    puVar3[0xb] = 0xffffffff;
    puVar3[0xc] = 0;
    puVar3[0xd] = 0;
    puVar3[0xe] = 0;
    puVar3[0xf] = 0xffffffff;
    puVar3[0x10] = 0xffffffff;
    puVar3[0x11] = 0xffffffff;
    puVar3[0x12] = 0;
    puVar3[0x13] = 0;
  }
  return puVar3;
}

