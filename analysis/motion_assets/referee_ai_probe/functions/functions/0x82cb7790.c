// rea decompile_all
// name: FUN_82cb7790
// address: 0x82cb7790
// body: available
// range: 0x82cb7790-0x82cb7a4f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cb7790(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  float fVar4;
  int iVar6;
  undefined8 uVar5;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  
  FUN_82efc900();
  iVar6 = FUN_82efd1b8();
  if (*(int *)(iVar6 + 0x670) < 0) {
    dVar11 = -100.0;
    fVar4 = DAT_833c80f0 + *(float *)(iVar6 + 0x752c);
    dVar9 = 0.0;
    *(float *)(iVar6 + 0x752c) = fVar4;
    if ((((*(float *)(iVar6 + 0x7520) == -100.0) || (*(float *)(iVar6 + 0x7528) == -100.0)) ||
        (*(float *)(iVar6 + 0x77b4) <= fVar4)) || (*(int *)(iVar6 + 30000) != 0)) {
      *(undefined4 *)(iVar6 + 0x752c) = 0;
      *(float *)(iVar6 + 0x7528) = *(float *)(iVar6 + 0x7520);
    }
    *(undefined4 *)(iVar6 + 0x7520) = *(undefined4 *)(iVar6 + 0x7528);
    *(undefined4 *)(iVar6 + 30000) = 0;
    uVar1 = *(undefined4 *)(iVar6 + 0x2efc);
    iVar2 = **(int **)(iVar6 + 0x426c);
    uVar5 = func_0x82b444a0(DAT_83574a08);
    (**(code **)(iVar2 + 0x2c))(*(undefined4 *)(iVar6 + 0x426c),uVar5,uVar1,0,0);
    if ((*(int *)(iVar6 + 0x670) < 0) && ((double)*(float *)(iVar6 + 0x7520) == dVar11)) {
      *(undefined4 *)(*(int *)(iVar6 + 0x426c) + 0xb0) = 0;
      *(float *)(*(int *)(iVar6 + 0x426c) + 0xac) = (float)dVar9;
      *(undefined4 *)(*(int *)(iVar6 + 0x426c) + 200) = 0;
      *(undefined4 *)(iVar6 + 0x769c) = 0;
      FUN_82efd204();
      return;
    }
    dVar11 = (double)func_0x827a47f8((double)(*(float *)(*(int *)(iVar6 + 0x426c) + 0x418) +
                                             *(float *)(iVar6 + 0x7520)));
    dVar8 = 1.0;
    if (*(int *)(iVar6 + 0x769c) != 0) {
      dVar7 = (double)(float)(dVar11 - (double)*(float *)(iVar6 + 0x7658));
      dVar10 = (double)(DAT_8333a044 * DAT_833c80f0 * 0.1);
      if ((3.1415927410125732 < dVar7) || (dVar7 < -3.1415927410125732)) {
        dVar7 = (double)func_0x827a47f8((double)((float)((double)(float)(dVar11 + 6.2831854820251465
                                                                        ) -
                                                        (double)*(float *)(iVar6 + 0x7658)) +
                                                6.2831855));
      }
      dVar11 = dVar7;
      if (dVar7 < dVar9) {
        dVar11 = -dVar7;
      }
      if (dVar10 <= dVar11) {
        dVar9 = dVar8;
        if (dVar7 < 0.0) {
          dVar9 = -1.0;
        }
        dVar7 = (double)(float)(dVar9 * dVar10);
      }
      dVar11 = (double)(float)(dVar7 + (double)*(float *)(iVar6 + 0x7658));
    }
    *(float *)(iVar6 + 0x7658) = (float)dVar11;
    *(undefined4 *)(iVar6 + 0x769c) = 1;
    dVar9 = (double)FUN_82efdb78(dVar11);
    *(float *)(*(int *)(iVar6 + 0x426c) + 0xa0) = (float)dVar9;
    dVar9 = (double)FUN_82efdc58(dVar11);
    *(float *)(*(int *)(iVar6 + 0x426c) + 0xa4) = (float)dVar9;
    *(float *)(*(int *)(iVar6 + 0x426c) + 0xa8) = (float)dVar11;
    *(undefined4 *)(*(int *)(iVar6 + 0x426c) + 0xb0) = 1;
    *(float *)(*(int *)(iVar6 + 0x426c) + 0xac) = (float)dVar8;
    if (*(int *)(iVar6 + 0x7570) == 1) {
      uVar1 = 0x3f000000;
    }
    else {
      uVar1 = 0x3e4ccccd;
    }
    *(undefined4 *)(*(int *)(iVar6 + 0x426c) + 0xc4) = uVar1;
    *(undefined4 *)(*(int *)(iVar6 + 0x426c) + 200) = 0;
    iVar2 = *(int *)(iVar6 + 0x670);
    iVar3 = **(int **)(iVar6 + 0x426c);
    uVar5 = func_0x82b444a0(DAT_83574a08);
    (**(code **)(iVar3 + 0x24))(*(undefined4 *)(iVar6 + 0x426c),uVar5,0,0,-1 < iVar2);
    if (*(int *)(iVar6 + 0x74dc) == 0xb) {
      func_0x82cb67d0(iVar6,(ulonglong)*(uint *)(*(int *)(iVar6 + 0x426c) + 0x2b8) + 0xc);
    }
  }
  FUN_82efd204();
  return;
}

