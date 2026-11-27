// rea decompile_all
// name: entry
// address: 0x8223bb78
// body: available
// range: 0x8223bb78-0x8223c073 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8461920107c6f3ed9fd68a676155a83c135b246d99704ebf7b64b95358379af6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_cycle_events_probe/seeds.tsv (sha256 2b80a958e3ecfd524608f41c73e6fb978c28ff17b728464aecd5f65ee674b420: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void entry(undefined8 param_1,undefined8 param_2)

{
  float fVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  char *pcVar7;
  ulonglong uVar6;
  longlong lVar8;
  uint uVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  undefined8 uStack_50;
  longlong lStack_48;
  
  FUN_82efc90c();
  iVar4 = FUN_82efd1b8();
  lVar8 = uStack_50;
  if (*(int *)(iVar4 + 0xd0) != 0) {
    pcVar7 = (char *)param_2;
    if (*pcVar7 == '\x12') {
      if (*(short *)(pcVar7 + 2) == 0) {
        if ((*(uint *)(iVar4 + 0x1e0) & 1) != 0) goto LAB_8223c064;
        *(float *)(iVar4 + 0x1cc) = (float)(longlong)*(int *)(pcVar7 + 4);
        if (*(int *)(iVar4 + 0x118) == -1) {
          *(int *)(iVar4 + 0x118) = *(int *)(pcVar7 + 8) + -1;
        }
        uVar2 = *(uint *)(iVar4 + 0x118);
        uVar6 = (ulonglong)uVar2;
        if ((uVar2 == 4) || (uVar2 == 5)) {
          iVar5 = *(int *)(pcVar7 + 0xc);
          iVar3 = iVar5 / 100 + (iVar5 >> 0x1f);
          iVar4 = iVar4 + 0x130;
          lStack_48 = (longlong)(iVar5 + (iVar3 - (iVar3 >> 0x1f)) * -100);
          uStack_50._0_4_ = (float)(longlong)(iVar5 / 100) * 0.01;
        }
        else {
          iVar4 = iVar4 + 0x130;
          lStack_48 = (longlong)*(int *)(pcVar7 + 0xc);
          uStack_50._0_4_ = (float)lStack_48 * 0.01;
        }
      }
      else {
        *(float *)(iVar4 + 0x1c8) = (float)(longlong)*(int *)(pcVar7 + 4);
        uVar6 = (ulonglong)*(uint *)(pcVar7 + 8) - 1;
        iVar5 = (int)uVar6;
        *(int *)(iVar4 + 0x120) = iVar5;
        if ((iVar5 == 4) || (iVar5 == 5)) {
          iVar5 = *(int *)(pcVar7 + 0xc);
          lVar8 = (longlong)(iVar5 / 100);
          iVar3 = iVar5 / 100 + (iVar5 >> 0x1f);
          lStack_48 = (longlong)(iVar5 + (iVar3 - (iVar3 >> 0x1f)) * -100);
        }
        else {
          lStack_48 = (longlong)*(int *)(pcVar7 + 0xc);
          lVar8 = lStack_48;
        }
        uStack_50._0_4_ = (float)lVar8 * 0.01;
        iVar4 = iVar4 + 400;
      }
      uStack_50 = (ulonglong)(uint)uStack_50._0_4_ << 0x20;
      func_0x8223ae58(iVar4,uVar6,&uStack_50);
      lVar8 = uStack_50;
    }
    else {
      if (*pcVar7 != -0x80) {
        func_0x822426e0();
        FUN_82efd204();
        return;
      }
      fVar1 = *(float *)(iVar4 + 0x22c);
      dVar14 = 0.0;
      if (*(int *)(iVar4 + 0x220) == 0) {
        if (0.0 < fVar1) {
          *(float *)(iVar4 + 0x210) = fVar1;
        }
        *(undefined4 *)(iVar4 + 0x228) = 0;
        *(undefined4 *)(iVar4 + 0x22c) = 0;
        *(undefined4 *)(iVar4 + 0x230) = 0;
        *(undefined4 *)(iVar4 + 0x234) = 0;
        iVar5 = func_0x82235bc8(iVar4 + 0x24,0x80,param_2);
        lVar8 = uStack_50;
        if (iVar5 != 0) {
          uStack_50._4_4_ = -*(int *)(iVar5 + 4);
          uStack_50._0_4_ = (float)(longlong)uStack_50._4_4_ * 0.017453292;
          func_0x8223a4c8(&uStack_50);
          *(undefined4 *)(iVar4 + 0x228) = *(undefined4 *)(iVar4 + 0x210);
          *(float *)(iVar4 + 0x234) = (float)dVar14;
          *(float *)(iVar4 + 0x22c) = uStack_50._0_4_;
          *(undefined4 *)(iVar4 + 0x230) = 0x3f800000;
          uVar9 = (uint)*(ushort *)(pcVar7 + 2) - (uint)*(ushort *)(iVar5 + 2);
          uVar2 = (int)uVar9 >> 0x1f;
          lVar8 = (longlong)(int)((float)(longlong)(int)((uVar9 ^ uVar2) - uVar2) / fRam833c80f0);
          if (dVar14 < (double)lVar8) {
            *(float *)(iVar4 + 0x230) = (float)dVar14;
            *(float *)(iVar4 + 0x234) = (float)(1.0 / (double)lVar8);
          }
          if (1.0 <= *(float *)(iVar4 + 0x230)) {
            *(float *)(iVar4 + 0x210) = uStack_50._0_4_;
            uStack_50 = lVar8;
            FUN_82efd204();
            return;
          }
        }
      }
      else {
        if (0.0 < fVar1) {
          *(float *)(iVar4 + 0x210) = fVar1;
        }
        *(undefined4 *)(iVar4 + 0x230) = 0;
        *(undefined4 *)(iVar4 + 0x228) = 0;
        *(undefined4 *)(iVar4 + 0x22c) = 0;
        *(undefined4 *)(iVar4 + 0x234) = 0;
        uStack_50._4_4_ = -*(int *)(pcVar7 + 4);
        uStack_50._0_4_ = (float)(longlong)uStack_50._4_4_ * 0.017453292;
        func_0x8223a4c8(&uStack_50);
        *(undefined4 *)(iVar4 + 0x228) = *(undefined4 *)(iVar4 + 0x210);
        *(float *)(iVar4 + 0x234) = (float)dVar14;
        dVar13 = 1.0;
        *(undefined4 *)(iVar4 + 0x230) = 0x3f800000;
        dVar12 = (double)uStack_50._0_4_;
        *(float *)(iVar4 + 0x22c) = uStack_50._0_4_;
        iVar5 = func_0x82235bc8(iVar4 + 0x24,0x80,param_2);
        if (iVar5 == 0) {
          uStack_50 = (longlong)(int)(uint)*(ushort *)(pcVar7 + 2);
          dVar11 = (double)uStack_50;
          dVar10 = (double)func_0x822427c0(iVar4);
          fVar1 = ABS((float)(dVar11 - dVar10)) / fRam833c80f0;
        }
        else {
          uVar9 = (uint)*(ushort *)(iVar5 + 2) - (uint)*(ushort *)(pcVar7 + 2);
          uVar2 = (int)uVar9 >> 0x1f;
          fVar1 = (float)(longlong)(int)((uVar9 ^ uVar2) - uVar2) / fRam833c80f0;
        }
        uStack_50 = (longlong)(int)fVar1;
        if (dVar14 < (double)uStack_50) {
          *(float *)(iVar4 + 0x234) = (float)(dVar13 / (double)uStack_50);
          *(float *)(iVar4 + 0x230) = (float)dVar14;
        }
        lVar8 = uStack_50;
        if (dVar13 <= (double)*(float *)(iVar4 + 0x230)) {
          *(float *)(iVar4 + 0x210) = (float)dVar12;
          FUN_82efd204();
          return;
        }
      }
    }
  }
LAB_8223c064:
  uStack_50 = lVar8;
  FUN_82efd204();
  return;
}

