// rea decompile_all
// name: FUN_82cf9268
// address: 0x82cf9268
// body: available
// range: 0x82cf9268-0x82cf9507 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7525d0bfcebf58f46aaa85865c852f9b14a4ad94f245d355c3ab6a18b73a672b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_octagon_math_probe/seeds.tsv (sha256 3247db60c20dee5c1f49b8edb8d7b6a98416c8cbb33a8bb76367bea5fde590b1: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf9268(void)

{
  undefined4 uVar1;
  float fVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  undefined4 *puVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  float fStack_60;
  undefined4 uStack_5c;
  undefined4 auStack_58 [3];
  undefined4 uStack_4c;
  undefined4 uStack_48;
  
  iVar3 = FUN_82efc908();
  piVar4 = (int *)func_0x82cf8408(*(undefined4 *)(iVar3 + 0x128));
  dVar9 = 0.0;
  if ((0.0 < *(float *)(iVar3 + 0x228)) &&
     (fVar2 = -(DAT_833c80f0 * DAT_8333a044 - *(float *)(iVar3 + 0x228)),
     *(float *)(iVar3 + 0x228) = fVar2, fVar2 < 0.0)) {
    *(undefined4 *)(iVar3 + 0x228) = 0;
  }
  if ((*(int *)(iVar3 + 0x224) != 0) &&
     (iVar5 = *(int *)(*(int *)(iVar3 + 0x128) + 0x6ee4), *(int *)(iVar5 + 0x338) == 0)) {
    uStack_4c = *(undefined4 *)(iVar5 + 0x28);
    uStack_48 = *(undefined4 *)(iVar5 + 0x2c);
    if ((*(int *)(iVar5 + 0x24) == 0) ||
       (iVar5 = func_0x8223a410(*(int *)(iVar5 + 0x24),0,0x7a), iVar5 == 0)) {
      iVar5 = func_0x822c2840(*(undefined4 *)(iVar3 + 0x128));
      if ((iVar5 == 0) ||
         ((((*(short *)(iVar5 + 10) != 0x25f && (*(short *)(iVar5 + 10) != 0x26b)) &&
           (*(short *)(iVar5 + 8) != 0x206)) && (*(short *)(iVar5 + 2) != 0xe)))) goto LAB_82cf936c;
      func_0x82cf7190(iVar3);
    }
    *(undefined4 *)(iVar3 + 0x224) = 0;
  }
LAB_82cf936c:
  if (*(int *)(iVar3 + 0x234) == 0) {
    if (iRam8333b798 == 0) {
      if ((uint)LZCOUNT(*(int *)(iVar3 + 300) + -1) >> 5 == 0) goto LAB_82cf93d0;
    }
    else if ((*(int *)(iVar3 + 300) != 1) || (dVar9 < (double)*(float *)(iVar3 + 0x228)))
    goto LAB_82cf93d0;
    FUN_82cf5420(iVar3 + 0xa8,*(undefined4 *)(iVar3 + 0x128));
    *(undefined4 *)(iVar3 + 0x234) = 1;
  }
LAB_82cf93d0:
  dVar7 = (double)FUN_82cf5d50(iVar3 + 0xa8);
  if ((dVar7 <= dVar9) || (*(int *)(iVar3 + 300) != 1)) {
    if (*(int *)(iVar3 + 0x238) != 0) {
      func_0x827d8df0((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848);
      *(undefined4 *)(iVar3 + 0x238) = 0;
    }
  }
  else {
    func_0x82cf75e0(iVar3);
  }
  if ((((piVar4 != (int *)0x0) && (piVar4[0xce] == 0)) && (piVar4[0x2e4] != 0)) &&
     (piVar4[0x2d9] == 1)) {
    fStack_60 = (float)dVar9;
    iVar5 = func_0x82d6b158(*(undefined4 *)(iVar3 + 0x128),piVar4 + 0xcc,&fStack_60);
    if ((iVar5 != 0) && ((double)fStack_60 != dVar9)) {
      dVar7 = (double)(**(code **)(*piVar4 + 0x2c))(piVar4,0xec,1);
      dVar8 = (double)(**(code **)(*piVar4 + 0x2c))(piVar4,0xec,2);
      if ((dVar7 != -1.0) && (dVar8 != -1.0)) {
        puVar6 = &uStack_5c;
        if (dVar9 <= (double)(float)(dVar8 - dVar7)) {
          puVar6 = auStack_58;
        }
        iVar3 = *(int *)(iVar3 + 0x128);
        uVar1 = *puVar6;
        *(float *)(iVar3 + 0x7310) = fStack_60;
        *(undefined4 *)(iVar3 + 0x7314) = uVar1;
        *(undefined4 *)(iVar3 + 0x7318) = uVar1;
      }
    }
  }
  return;
}

