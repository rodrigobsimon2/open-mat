// rea decompile_all
// name: FUN_82b9d1e0
// address: 0x82b9d1e0
// body: available
// range: 0x82b9d1e0-0x82b9d377 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 232e1261e6283b4507afb924d72ce0628293b257ea37a7ad58578f3f1f3fef5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_pose_mix_probe/seeds.tsv (sha256 e0b84cfdbfcbc15831360c6986e0703fbdf7ada3a1a1cc00cb1c618ca9a7301c: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b9d1e0(undefined8 param_1,longlong param_2)

{
  int *piVar2;
  undefined8 uVar1;
  int iVar3;
  double extraout_f1;
  double dVar4;
  double dVar5;
  double dVar6;
  undefined4 local_40 [16];
  
  piVar2 = (int *)FUN_82efc90c();
  dVar4 = 0.0;
  dVar5 = extraout_f1;
  if ((int)param_2 == 0xb) {
    dVar5 = extraout_f1;
    if (extraout_f1 < 0.0010000000474974513) {
      dVar5 = dVar4;
    }
    if (0.0 <= (float)(dVar5 - (double)(float)piVar2[0x1728])) {
      if (0.0 < (float)(dVar5 - (double)(float)piVar2[0x1728])) {
        iVar3 = *(int *)(piVar2[0x1e3] + 0xf8);
        if ((*(int *)(iVar3 + 8) != 300) &&
           ((piVar2[0x1e3] == 0 || (iVar3 = func_0x82bf3ba8(iVar3,300), iVar3 != 0)))) {
          uVar1 = func_0x82b55908(300);
          if ((-1 < (int)uVar1) &&
             ((iVar3 = piVar2[0x1e3], iVar3 != 0 &&
              ((*(int *)(iVar3 + 0xc4) == -1 || (*(int *)(iVar3 + 0xc4) != (int)uVar1)))))) {
            func_0x82bf3c48(*(undefined4 *)(iVar3 + 0xf8),300);
            func_0x82b57b50(piVar2[0x1e3],uVar1,0x10,0,1);
          }
        }
      }
    }
    else if (*(int *)(*(int *)(piVar2[0x1e3] + 0xf8) + 8) == 300) {
      local_40[0] = 0xffffffff;
      uVar1 = (**(code **)(*piVar2 + 0x174))(piVar2,local_40,0);
      func_0x82b57b50(piVar2[0x1e3],uVar1,0x10,0,1);
      func_0x82bf3c48(*(undefined4 *)(piVar2[0x1e3] + 0xf8),local_40[0]);
    }
  }
  dVar6 = dVar4;
  if ((((dVar4 <= dVar5) && (dVar6 = dVar5, 1.0 < dVar5)) && (dVar6 = dVar4, dVar4 <= dVar5)) &&
     (dVar6 = dVar5, 1.0 < dVar5)) {
    dVar6 = 1.0;
  }
  *(float *)((int)((param_2 + 0x171dU & 0xffffffff) << 2) + (int)piVar2) = (float)dVar6;
  return;
}

