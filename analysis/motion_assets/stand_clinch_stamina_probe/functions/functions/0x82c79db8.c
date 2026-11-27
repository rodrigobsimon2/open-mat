// rea decompile_all
// name: FUN_82c79db8
// address: 0x82c79db8
// body: available
// range: 0x82c79db8-0x82c7a07b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e777e37d4d34669d369abb5f222af39f92465c7d54dec84727be97bc6f8813c1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stand_clinch_stamina_probe/seeds.tsv (sha256 d670df2587af8120b1eeddd619446942c6b1c349362354250199478f68fbc63f: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c79db8(undefined8 param_1,double param_2,undefined8 param_3,undefined8 param_4,
                 int param_5,undefined8 param_6,undefined8 param_7)

{
  int *piVar2;
  int iVar3;
  undefined8 uVar1;
  double dVar4;
  double dVar5;
  double extraout_f1;
  double dVar6;
  double dVar7;
  double dVar8;
  
  FUN_82efc904();
  piVar2 = (int *)FUN_82efd1b4();
  dVar7 = 0.0;
  if ((((0.0 <= extraout_f1) ||
       ((1 << (piVar2[0x199] & 0x3fU) & *(uint *)(DAT_83574a08 + 0x39e4)) == 0)) &&
      (dVar8 = extraout_f1, iVar3 = (**(code **)(*piVar2 + 0x138))(piVar2,param_7,0), iVar3 == 0))
     && (((int)param_7 == 0 || (dVar7 <= dVar8)))) {
    dVar4 = (double)(float)piVar2[0x3c8];
    piVar2[0x3c8] = (int)(float)(dVar4 + dVar8);
    if ((DAT_8333aaa4 == 0) && ((double)(float)(dVar4 + dVar8) < dVar7)) {
      func_0x82c79b98(piVar2);
    }
    if ((((piVar2[0xb24] == 0) && (DAT_8333b02c == 0)) &&
        ((piVar2[0xb23] == 0 &&
         ((piVar2[0x3f2] == 0 && (iVar3 = func_0x82ee0ec0((int)(float)piVar2[0x3c8]), iVar3 != 0))))
        )) && ((iVar3 = func_0x822c2840(piVar2), iVar3 == 0 || (*(short *)(iVar3 + 2) != 0xe)))) {
      piVar2[0xb23] = 1;
      func_0x82c777b8(piVar2);
      func_0x827d8f60((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848,piVar2[0x199]);
      iVar3 = piVar2[0x199];
      uVar1 = func_0x82b33760();
      func_0x82b3b5b0(uVar1,iVar3);
    }
    if (((piVar2[0xb23] != 0) && (piVar2[0x3f2] == 0)) && (dVar8 < dVar7)) {
      func_0x82d76588(dVar7,piVar2);
    }
    dVar5 = (double)(float)piVar2[0x3c8];
    dVar6 = dVar7;
    if ((dVar7 <= dVar5) && (dVar6 = dVar5, (double)(float)piVar2[0x3c7] < dVar5)) {
      dVar6 = (double)(float)piVar2[0x3c7];
    }
    piVar2[0x3c8] = (int)(float)dVar6;
    iVar3 = DAT_83574a08;
    if ((DAT_83574a08 != 0) && (dVar8 < dVar7)) {
      *(float *)(DAT_83574a08 + 0x3a38) = (float)dVar7;
      *(undefined4 *)(iVar3 + 0x3a3c) = 0;
    }
    if (dVar7 < param_2) {
      dVar8 = (double)(float)(dVar4 - (double)(float)piVar2[0x3c8]);
      if (dVar7 < dVar8) {
        dVar6 = 1.0;
        dVar4 = dVar6;
        if (param_5 == 0) {
          if ((double)(float)piVar2[0x3c7] != dVar7) {
            dVar4 = (double)(float)((double)(float)piVar2[0x3c8] / (double)(float)piVar2[0x3c7]);
          }
          dVar5 = (double)func_0x82ede6b8();
        }
        else {
          iVar3 = (**(code **)(*piVar2 + 0xbc))(piVar2);
          if (((iVar3 < 0) || (9 < iVar3)) ||
             (iVar3 = *(int *)((iVar3 + 0x5f) * 4 + DAT_83574a08), iVar3 == 0)) goto LAB_82c7a06c;
          if ((double)*(float *)(iVar3 + 0xf1c) != dVar7) {
            dVar4 = (double)(float)((double)*(float *)(iVar3 + 0xf20) /
                                   (double)*(float *)(iVar3 + 0xf1c));
          }
          dVar5 = (double)func_0x82ede708();
        }
        dVar8 = (double)(float)((double)(float)((double)(float)(dVar5 * dVar4 + dVar6) * dVar8) *
                               param_2);
        if (dVar7 < dVar8) {
          dVar4 = (double)(float)piVar2[0x3c7];
          func_0x82c79b98(-dVar8,piVar2);
          if (dVar7 < (double)(float)(dVar4 - (double)(float)piVar2[0x3c7])) {
            piVar2[0x3fa] =
                 (int)(float)((double)(float)piVar2[0x3fa] +
                             (double)(float)(dVar4 - (double)(float)piVar2[0x3c7]));
          }
        }
      }
    }
  }
LAB_82c7a06c:
  FUN_82efd200();
  return;
}

