// rea decompile_all
// name: entry
// address: 0x82c1d0d0
// body: available
// range: 0x82c1d0d0-0x82c1d3d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b9fb3608a10c48993a8d241a3def90780b5104470945d1f005eb3dc2597c15f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/controller_bridge_probe/seeds.tsv (sha256 824074224d8643dd6a05a2c54188e6a497f47b5d8a7f9e2e0b04791076acdf84: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  int iVar1;
  int *piVar2;
  float fVar3;
  int iVar5;
  int iVar6;
  undefined8 uVar4;
  int iVar7;
  double dVar8;
  
  iVar5 = FUN_82efc8ec();
  iVar1 = *(int *)(iVar5 + 0x426c);
  *(undefined4 *)(iVar5 + 0x4278) = 0;
  dVar8 = 0.0;
  if (0.0 < *(float *)(iVar5 + 0x4270)) {
    fVar3 = -(fRam833c80f0 * fRam8333a044 - *(float *)(iVar5 + 0x4270));
    *(float *)(iVar5 + 0x4270) = fVar3;
    if (fVar3 <= 0.0) {
      iVar7 = *(int *)(iVar5 + 0x2ef0);
      *(undefined4 *)(iVar5 + 0x4270) = 0;
      if ((-1 < iVar7) && (iVar7 < 10)) {
        if (*(int *)((iVar7 + 0x5f) * 4 + DAT_83574a08) != 0) {
          func_0x82b971a0();
        }
      }
      *(undefined4 *)(iVar5 + 0x2ef0) = 0xffffffff;
    }
  }
  iVar7 = *(int *)(iVar5 + 0x5148);
  iVar6 = func_0x82c5d018(iVar5);
  if ((iVar6 == 0) || (iVar7 == 0)) {
    func_0x82d82e20(iVar5 + 0x4280);
  }
  else {
    func_0x82d83ad0(iVar5 + 0x4280,*(undefined4 *)(iVar5 + 0x426c));
  }
  *(float *)(iVar5 + 0x5230) = fRam833c80f0 * fRam8333a044 + *(float *)(iVar5 + 0x5230);
  *(float *)(iVar5 + 0x525c) = fRam833c80f0 * fRam8333a044 + *(float *)(iVar5 + 0x525c);
  *(float *)(iVar5 + 0x5288) = fRam833c80f0 * fRam8333a044 + *(float *)(iVar5 + 0x5288);
  if (iRam8333a494 == 0) {
    iVar7 = *(int *)(iVar5 + 0x5234);
  }
  else {
    iVar7 = *(int *)(iVar5 + 0x5240);
  }
  if (((((iVar7 == -2) || (iVar7 == -1)) || (iRam8333a494 == 1)) &&
      ((iVar7 = *(int *)(iVar5 + 0x429c), iVar7 != -1 &&
       (piVar2 = *(int **)(*(int *)(iVar5 + 0x5528) + 0x1c), piVar2 != (int *)0x0)))) &&
     (iVar6 = (**(code **)(*piVar2 + 0x10))(piVar2,iVar7), iVar6 != 0)) {
    func_0x82c1cdf0(iVar5 + 0x5220,iVar7,0);
    func_0x82c1cdf0(iVar5 + 0x524c);
    func_0x82c1cdf0(iVar5 + 0x5278);
  }
  if (dVar8 < (double)*(float *)(iVar5 + 0x4270)) {
    iVar7 = **(int **)(iVar5 + 0x426c);
    uVar4 = func_0x82ba9be8(iVar5);
    (**(code **)(iVar7 + 0x38))(*(undefined4 *)(iVar5 + 0x426c),1,uVar4);
    func_0x82d83ad0(iVar5 + 0x4280,*(undefined4 *)(iVar5 + 0x426c));
  }
  iVar7 = *(int *)(iVar5 + 0x426c);
  if ((*(uint *)(iVar7 + 0x1bc) & 0x180000) != 0) {
    *(undefined4 *)(iVar5 + 0x52c4) = 1;
    *(undefined4 *)(iVar5 + 0x52c8) = 1;
  }
  *(float *)(iVar5 + 0x52e4) = fRam833c80f0 * fRam8333a044 + *(float *)(iVar5 + 0x52e4);
  *(float *)(iVar5 + 0x52e8) = fRam833c80f0 * fRam8333a044 + *(float *)(iVar5 + 0x52e8);
  if (*(int *)(iVar7 + 0xb0) == 0) {
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)(iVar7 + 0xb8) + 1;
  }
  *(int *)(iVar5 + 0x427c) = iVar6;
  if ((*(uint *)(iVar1 + 0x1bc) & 0x8000000) != 0) {
    *(int *)(iVar5 + 0x4278) = *(int *)(iVar5 + 0x4278) + 1;
  }
  if ((*(uint *)(iVar1 + 0x1bc) & 0x4000000) != 0) {
    *(int *)(iVar5 + 0x4278) = *(int *)(iVar5 + 0x4278) + 1;
  }
  if ((*(uint *)(iVar1 + 0x1bc) & 0x2000000) != 0) {
    *(int *)(iVar5 + 0x4278) = *(int *)(iVar5 + 0x4278) + 1;
  }
  if ((*(byte *)(iVar1 + 0x1bc) & 1) != 0) {
    *(int *)(iVar5 + 0x4278) = *(int *)(iVar5 + 0x4278) + 1;
  }
  if ((*(int *)(iVar5 + 0x55a8) == 1) &&
     (*(uint *)(iVar5 + 0x55a4) != (*(uint *)(iVar7 + 0x1b4) & *(uint *)(iVar5 + 0x55a4)))) {
    *(undefined4 *)(iVar5 + 0x55a8) = 0;
  }
  return;
}

