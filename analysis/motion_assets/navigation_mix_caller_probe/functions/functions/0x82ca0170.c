// rea decompile_all
// name: FUN_82ca0170
// address: 0x82ca0170
// body: available
// range: 0x82ca0170-0x82ca03eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b665e2492bc3102890e22d4231c89e4f4126628f7f3fbb8439a143fc73e1a9a4
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_caller_probe/seeds.tsv (sha256 b07477f9797e3211e489b578c8ac17c81cf23af459cc4be88b107afdafe39485: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ca0170(void)

{
  bool bVar1;
  float fVar2;
  int *piVar4;
  char cVar6;
  int iVar5;
  undefined8 uVar3;
  ulonglong uVar7;
  undefined8 uVar8;
  double extraout_f1;
  double dVar9;
  double dVar10;
  int local_d0;
  int local_cc;
  undefined4 local_b8;
  int local_8c;
  undefined1 auStack_80 [128];
  
  piVar4 = (int *)FUN_82efc90c();
  uVar8 = 0xffffffffffffffff;
  uVar7 = (ulonglong)DAT_8333a284 - 2;
  if ((uVar7 & 0xffffffff) < 4) {
    bVar1 = (int)uVar7 != 0;
    if ((ulonglong)DAT_8333a284 == 3 && bVar1) {
      bVar1 = true;
      uVar8 = 0;
      if (1 < *(int *)(piVar4[0x1bb9] + 0x2c0)) {
        uVar8 = 0x17;
      }
    }
    else if ((uVar7 == 2 && bVar1) || (!bVar1)) {
      bVar1 = true;
    }
    else {
      bVar1 = true;
      uVar8 = 0x15;
    }
  }
  else {
    bVar1 = false;
  }
  dVar9 = extraout_f1;
  cVar6 = func_0x82b6f5d8(piVar4 + 0x1675);
  if (((cVar6 == '\0') || (iVar5 = func_0x82ba5608(piVar4), iVar5 == 0)) || (!bVar1)) {
LAB_82ca03d8:
    uVar8 = 0;
  }
  else {
    (**(code **)(*piVar4 + 0x20c))(&local_d0,piVar4);
    if ((((local_cc == 2) &&
         (((((0 < local_d0 && (local_d0 < 9)) ||
            ((local_d0 == 0x2b || ((local_d0 == 0x2c || (local_d0 == 0x2d)))))) ||
           (local_d0 == 0x30)) || (local_d0 == 0x2f)))) ||
        (((local_8c == 1 || (local_8c == 0x14)) || (local_8c == 0x1c)))) &&
       (((iVar5 = (**(code **)(*piVar4 + 0x1ac))(piVar4), iVar5 == 0 && (piVar4[0xe6e] == 0)) &&
        (*(int *)(piVar4[0x109b] + 0x2ac) != 0)))) {
      uVar3 = func_0x82e4d6d0(auStack_80,piVar4,*(undefined4 *)(piVar4[0x109b] + 0x2b8));
      FUN_82efcac0(&local_d0,uVar3,0x50);
      if ((local_8c == 0) && ((piVar4[0x378] & 0xffc00000U) == 0x400000)) goto LAB_82ca03d8;
    }
    local_b8 = (**(code **)(*piVar4 + 0x180))(piVar4);
    fVar2 = 0.0;
    dVar10 = 1.0;
    if (dVar9 != 0.0) {
      fVar2 = (float)(1.0 / dVar9);
    }
    iVar5 = piVar4[0x1bc5];
    *(undefined4 *)(iVar5 + 0x1c8) = 0;
    *(uint *)(iVar5 + 0x1e0) = *(uint *)(iVar5 + 0x1e0) | 2;
    *(float *)(piVar4[0x1bc5] + 0x16f0) = fVar2;
    func_0x82ba2648(0,0,piVar4,&local_d0);
    if ((int)uVar8 != -1) {
      func_0x82bff240(dVar10,dVar10,piVar4 + 0x1914,piVar4[0x1797]);
      func_0x82b98c68(piVar4,10,uVar8);
      piVar4[0x17a7] = 1;
      piVar4[0x17b7] = (int)(float)(dVar10 / dVar9);
    }
    uVar8 = 1;
  }
  return uVar8;
}

