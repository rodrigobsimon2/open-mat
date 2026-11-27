// rea decompile_all
// name: FUN_8223fbc0
// address: 0x8223fbc0
// body: available
// range: 0x8223fbc0-0x8224007f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 688ae4d969a6da10c973c9f4986eece3f27d07767d4e768063b6e56eee492896
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x8224005c to 0x82efc95c FUN_82efc95c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x8224006c to 0x82efc95c FUN_82efc95c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x8224007c to 0x82efc95c FUN_82efc95c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/yanm_rot_probe/seeds.tsv (sha256 ffc4164dca050d7f75e6620acb3b5d45b4a33a47639a4ad0ae0ddeb3aa86e574: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8223fbc0(undefined8 param_1,undefined8 param_2,short *param_3,uint *param_4)

{
  char cVar1;
  byte bVar2;
  char cVar3;
  float fVar4;
  short sVar5;
  ushort uVar6;
  char *pcVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  ulonglong uVar13;
  int iVar14;
  int iVar15;
  longlong lVar16;
  longlong lVar17;
  char *pcVar18;
  ulonglong uVar19;
  longlong lVar20;
  double dVar21;
  short sStack_5a;
  short sStack_52;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  iVar14 = FUN_82efc90c();
  sVar5 = *(short *)(param_4 + 1);
  fVar8 = (float)(longlong)param_3[1];
  uVar19 = (ulonglong)*param_3;
  dVar21 = 0.0;
  fVar4 = *(float *)(iVar14 + 0x30);
  lVar17 = (uVar19 & 0x7fffffff) * 2 + (ulonglong)*param_4;
  if (fVar4 < fVar8) {
    if (*param_3 != 0) {
      do {
        uVar13 = uVar19 - 1;
        if ((longlong)uVar13 < 0) goto LAB_82240008;
        pcVar7 = (char *)lVar17;
        bVar2 = pcVar7[1];
        fVar8 = fVar8 - (float)bVar2;
        pcVar18 = (char *)(lVar17 + -2);
        if (fVar8 <= fVar4) {
          cVar1 = *pcVar18;
          cVar3 = *pcVar7;
          *param_3 = (short)uVar13;
          sStack_5a = (short)(int)fVar8;
          param_3[1] = sStack_5a;
          fVar12 = (fVar4 - fVar8) / (float)bVar2;
          fVar8 = (float)(longlong)cVar3 * 0.0006817693;
          fVar4 = (float)(longlong)cVar1 * 0.0006817693;
          if (*(int *)(iVar14 + 0x14) != 1) goto LAB_8223ffc0;
          fVar9 = fVar4;
          if (-1 < (longlong)(uVar19 - 2)) {
            fVar9 = (float)(longlong)pcVar18[-2] * 0.0006817693;
          }
          fVar10 = fVar8;
          if ((int)uVar13 + 2 < (int)sVar5) {
            fVar10 = (float)(longlong)pcVar7[2] * 0.0006817693;
          }
          fVar11 = 1.0 - fVar12;
          fVar9 = ((fVar8 - fVar4) - (fVar4 - fVar9)) * 6.0;
          fVar10 = (((fVar10 - fVar8) - (fVar8 - fVar4)) * 6.0 - fVar9 * 0.25) * 0.26666668;
          dVar21 = (double)(fVar8 * fVar12 +
                           ((fVar11 * fVar11 * fVar11 - fVar11) * (fVar9 - fVar10) * 0.25 +
                           (fVar12 * fVar12 * fVar12 - fVar12) * fVar10) * 0.16666667 +
                           fVar11 * fVar4);
          goto LAB_82240008;
        }
        lVar17 = lVar17 + -2;
        uVar19 = uVar13;
      } while ((int)uVar13 != 0);
      cVar1 = *pcVar18;
      *param_3 = 0;
      sStack_52 = (short)(int)fVar8;
      param_3[1] = sStack_52;
      goto LAB_8223fff4;
    }
    lVar17 = (longlong)*(char *)lVar17;
    fVar4 = 0.024543693;
  }
  else {
    lVar20 = uVar19 + 1;
    if ((int)lVar20 != (int)sVar5) {
      iVar15 = (int)sVar5;
      if ((int)lVar20 < iVar15) {
        lVar16 = uVar19 + 2;
        do {
          pcVar7 = (char *)(lVar17 + 2);
          bVar2 = pcVar7[1];
          fVar12 = (float)bVar2 + fVar8;
          if (fVar4 <= fVar12) {
            cVar1 = *(char *)lVar17;
            cVar3 = *pcVar7;
            sStack_5a = (short)(int)fVar8;
            *param_3 = (short)lVar20 + -1;
            param_3[1] = sStack_5a;
            fVar12 = (fVar4 - fVar8) / (float)bVar2;
            fVar4 = (float)(longlong)cVar1 * 0.0006817693;
            fVar8 = (float)(longlong)cVar3 * 0.0006817693;
            if (*(int *)(iVar14 + 0x14) == 1) {
              fVar9 = fVar4;
              if (-1 < lVar20 + -2) {
                fVar9 = (float)(longlong)((char *)lVar17)[-2] * 0.0006817693;
              }
              fVar10 = fVar8;
              if ((int)lVar20 + 1 < iVar15) {
                fVar10 = (float)(longlong)pcVar7[2] * 0.0006817693;
              }
              fVar11 = 1.0 - fVar12;
              fVar9 = ((fVar8 - fVar4) - (fVar4 - fVar9)) * 6.0;
              fVar10 = (((fVar10 - fVar8) - (fVar8 - fVar4)) * 6.0 - fVar9 * 0.25) * 0.26666668;
              dVar21 = (double)(fVar8 * fVar12 +
                               ((fVar9 - fVar10) * 0.25 * (fVar11 * fVar11 * fVar11 - fVar11) +
                               (fVar12 * fVar12 * fVar12 - fVar12) * fVar10) * 0.16666667 +
                               fVar11 * fVar4);
            }
            else {
LAB_8223ffc0:
              dVar21 = (double)((fVar8 - fVar4) * fVar12 + fVar4);
            }
            break;
          }
          if ((int)lVar16 == iVar15) {
            lVar17 = (longlong)*pcVar7;
            *param_3 = (short)lVar20;
            sStack_5a = (short)(int)fVar12;
            fVar4 = 0.0006817693;
            param_3[1] = sStack_5a;
            goto LAB_8223fffc;
          }
          lVar20 = lVar20 + 1;
          lVar16 = lVar16 + 1;
          lVar17 = lVar17 + 2;
          fVar8 = fVar12;
        } while ((int)lVar20 < iVar15);
      }
      goto LAB_82240008;
    }
    cVar1 = *(char *)lVar17;
LAB_8223fff4:
    lVar17 = (longlong)cVar1;
    fVar4 = 0.0006817693;
  }
LAB_8223fffc:
  dVar21 = (double)((float)lVar17 * fVar4);
LAB_82240008:
  uVar6 = *(ushort *)((int)param_4 + 6);
  local_50 = 0x3f800000;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  local_3c = 0x3f800000;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0x3f800000;
  local_24 = 0;
  if (uVar6 == 0) {
    func_0x827a3e88(dVar21,param_2,&local_50);
  }
  else {
    if (uVar6 == 1) {
      func_0x827a3e88(dVar21,param_2,&local_40);
      FUN_82efc95c();
      return;
    }
    if (uVar6 < 3) {
      func_0x827a3e88(dVar21,param_2,&local_30);
      FUN_82efc95c();
      return;
    }
  }
  FUN_82efc95c();
  return;
}

