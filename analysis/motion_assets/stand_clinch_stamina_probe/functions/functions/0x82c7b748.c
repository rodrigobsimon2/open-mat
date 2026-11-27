// rea decompile_all
// name: FUN_82c7b748
// address: 0x82c7b748
// body: available
// range: 0x82c7b748-0x82c7b987 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e777e37d4d34669d369abb5f222af39f92465c7d54dec84727be97bc6f8813c1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stand_clinch_stamina_probe/seeds.tsv (sha256 d670df2587af8120b1eeddd619446942c6b1c349362354250199478f68fbc63f: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c7b748(void)

{
  int *piVar2;
  int iVar3;
  undefined8 uVar1;
  int iVar4;
  longlong lVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  
  piVar2 = (int *)FUN_82efc8f8();
  lVar5 = 0;
  iVar4 = 0x110;
  dVar9 = 0.0;
  do {
    iVar3 = func_0x82c6fbc8(piVar2[0x3bb],lVar5);
    if (iVar3 != 0) {
      dVar7 = (double)func_0x82ee35a8(*(undefined4 *)(iVar4 + piVar2[0x3bb]),lVar5);
      dVar7 = -dVar7;
      if ((((dVar9 <= dVar7) ||
           ((1 << (piVar2[0x199] & 0x3fU) & *(uint *)(DAT_83574a08 + 0x39e4)) == 0)) &&
          (iVar3 = (**(code **)(*piVar2 + 0x138))(piVar2,0,0), iVar3 == 0)) && (DAT_8333a6f8 == 0))
      {
        piVar2[0x3c7] = (int)(float)(dVar7 + (double)(float)piVar2[0x3c7]);
        dVar10 = (double)(float)piVar2[0x3c6];
        dVar8 = (double)func_0x82ede500((double)(float)piVar2[0x3c4]);
        dVar6 = (double)(float)piVar2[0x3c7];
        if ((dVar8 <= dVar6) && (dVar8 = dVar6, dVar10 < dVar6)) {
          dVar8 = dVar10;
        }
        piVar2[0x3c7] = (int)(float)dVar8;
        if (piVar2[0xb24] == 0) {
          if (((DAT_8333aa90 == 0) && (DAT_8333b028 == 0)) &&
             (iVar3 = func_0x82ee0fe8(dVar8,(double)(float)piVar2[0x3c4]), iVar3 != 0)) {
            if (piVar2[0xb23] != 0) {
              func_0x82c736f0(piVar2);
            }
            piVar2[0xb24] = 1;
            func_0x82c77968(piVar2);
          }
          else if ((((DAT_8333b02c == 0) && (piVar2[0xb23] == 0)) && (piVar2[0x3f2] == 0)) &&
                  ((iVar3 = func_0x82ee0ec0((int)(float)piVar2[0x3c8]), iVar3 != 0 &&
                   ((iVar3 = func_0x822c2840(piVar2), iVar3 == 0 || (*(short *)(iVar3 + 2) != 0xe)))
                   ))) {
            piVar2[0xb23] = 1;
            func_0x82c777b8(piVar2);
            func_0x827d8f60((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848,piVar2[0x199]);
            iVar3 = piVar2[0x199];
            uVar1 = func_0x82b33760();
            func_0x82b3b5b0(uVar1,iVar3);
          }
        }
        if (((piVar2[0xb23] != 0) && (piVar2[0x3f2] == 0)) && (dVar7 < dVar9)) {
          func_0x82d76588(dVar9,piVar2);
        }
        if ((float)piVar2[0x3c7] < (float)piVar2[0x3c8]) {
          piVar2[0x3c8] = piVar2[0x3c7];
        }
      }
    }
    iVar4 = iVar4 + 4;
    lVar5 = lVar5 + 1;
  } while (iVar4 < 0x13c);
  return;
}

