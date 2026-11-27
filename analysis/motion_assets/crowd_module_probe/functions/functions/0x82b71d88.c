// rea decompile_all
// name: FUN_82b71d88
// address: 0x82b71d88
// body: available
// range: 0x82b71d88-0x82b72097 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b71d88(undefined8 param_1,longlong param_2,longlong param_3,int param_4,
                 undefined8 param_5,ulonglong param_6)

{
  char cVar1;
  float fVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar6;
  undefined8 uVar5;
  int iVar7;
  int *piVar8;
  int *piVar9;
  float fVar10;
  longlong lVar11;
  int iVar12;
  longlong lVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  int local_b0;
  int iStack_ac;
  int local_a8;
  undefined4 uStack_a4;
  float local_a0;
  float local_9c;
  float local_98;
  float local_94;
  float local_90;
  float fStack_8c;
  float local_88;
  undefined4 uStack_84;
  undefined4 local_80;
  undefined4 uStack_7c;
  
  iVar6 = FUN_82efc8f0();
  uVar5 = func_0x8279c6c8();
  func_0x8279d358(0x11);
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    iVar7 = func_0x8279dd90(0x1a,1);
  }
  else {
    iVar7 = func_0x8279cf88(0x1a0);
  }
  if (iVar7 == 0) {
    piVar8 = (int *)0x0;
  }
  else {
    piVar8 = (int *)func_0x82d573d8();
  }
  fStack_8c = *(float *)(iVar6 + 0x220);
  fVar2 = *(float *)(iVar6 + 0x210);
  fVar10 = (float)param_2;
  *(float *)(iVar6 + 0x21c) = fVar10;
  uStack_84 = 0x40;
  local_80 = 0x80;
  if ((param_6 & 0xffffffff) == 0) {
    uStack_7c = 0;
  }
  else {
    uStack_7c = *(undefined4 *)((int)param_6 + 0x22c);
  }
  local_90 = fVar2;
  local_88 = fVar10;
  (**(code **)(*piVar8 + 4))
            (piVar8,CONCAT44(fVar2,fStack_8c),CONCAT44(fVar10,0x40),CONCAT44(0x80,uStack_7c));
  lVar13 = 0;
  if (0 < (int)fVar2) {
    iVar7 = 0;
    do {
      func_0x82d56ae0(piVar8,lVar13,*(undefined4 *)(iVar7 + *(int *)(iVar6 + 0x218)));
      lVar13 = lVar13 + 1;
      iVar7 = iVar7 + 4;
    } while ((int)lVar13 < (int)fVar2);
  }
  if ((*(int *)(iVar6 + 0x228) != 0) && (lVar13 = 0, 0 < *(int *)(iVar6 + 0x210))) {
    dVar15 = 3.1415927410125732;
    dVar16 = 1.0;
    dVar17 = 0.0;
    do {
      func_0x82d56990(piVar8,lVar13);
      lVar11 = 0;
      iVar7 = 0;
      if (0 < *(int *)(iVar6 + 0x220)) {
        iVar12 = 0;
        do {
          piVar9 = (int *)(*(int *)(iVar6 + 0x228) + iVar12);
          if (*piVar9 == (int)lVar13) {
            local_b0 = piVar9[1];
            iStack_ac = piVar9[2];
            local_a8 = piVar9[3];
            local_98 = (float)dVar17;
            local_9c = (float)dVar17;
            local_a0 = (float)dVar17;
            local_94 = (float)dVar16;
            local_90 = (float)dVar17;
            dVar14 = (double)func_0x8279e118(&local_b0,&local_a0);
            fStack_8c = (float)(dVar14 + dVar15);
            local_88 = (float)dVar17;
            func_0x82d56fd0(piVar8,lVar13,lVar11,CONCAT44(local_b0,iStack_ac),
                            CONCAT44(local_a8,uStack_a4),CONCAT44(local_90,fStack_8c),
                            CONCAT44(local_88,uStack_84));
            lVar11 = lVar11 + 1;
          }
          iVar7 = iVar7 + 1;
          iVar12 = iVar12 + 0x10;
        } while (iVar7 < *(int *)(iVar6 + 0x220));
      }
      func_0x82d56a48(piVar8,lVar13);
      lVar13 = lVar13 + 1;
    } while ((int)lVar13 < *(int *)(iVar6 + 0x210));
  }
  if (*(int *)(iVar6 + 0x228) != 0) {
    func_0x8279dfd0(*(int *)(iVar6 + 0x228),2);
  }
  *(undefined4 *)(iVar6 + 0x228) = 0;
  if (0 < (int)fVar10) {
    param_3 = param_3 + 4;
    do {
      pcVar3 = (char *)*(undefined4 *)param_3;
      if (*(int *)(*pcVar3 * 4 + param_4) != 0) {
        cVar1 = pcVar3[2];
        uVar4 = *(undefined4 *)(pcVar3 + 0x20);
        if ((uint)piVar8[0x44] < (uint)piVar8[3]) {
          *(undefined4 *)(piVar8[0x44] * 0xc + piVar8[0x45]) =
               *(undefined4 *)(*pcVar3 * 4 + param_4);
          *(int *)(piVar8[0x44] * 0xc + piVar8[0x45] + 4) = (int)cVar1;
          *(undefined4 *)(piVar8[0x44] * 0xc + piVar8[0x45] + 8) = uVar4;
          piVar8[0x44] = piVar8[0x44] + 1;
        }
      }
      param_3 = param_3 + 0x30;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  *(int **)(iVar6 + 0x22c) = piVar8;
  func_0x8279d358(uVar5);
  return;
}

