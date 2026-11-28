// rea decompile_all
// name: FUN_82c79b98
// address: 0x82c79b98
// body: available
// range: 0x82c79b98-0x82c79db7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c79b98(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int *piVar2;
  int iVar3;
  undefined8 uVar1;
  double dVar4;
  double extraout_f1;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  
  piVar2 = (int *)FUN_82efc908();
  dVar6 = 0.0;
  if ((((0.0 <= extraout_f1) ||
       ((1 << (piVar2[0x199] & 0x3fU) & *(uint *)(DAT_83574a08 + 0x39e4)) == 0)) &&
      (dVar7 = extraout_f1, iVar3 = (**(code **)(*piVar2 + 0x138))(piVar2,param_3,0), iVar3 == 0))
     && ((((int)param_3 == 0 || (dVar6 <= dVar7)) && (DAT_8333a6f8 == 0)))) {
    piVar2[0x3c7] = (int)(float)((double)(float)piVar2[0x3c7] + dVar7);
    dVar8 = (double)(float)piVar2[0x3c6];
    dVar5 = (double)FUN_82ede500((double)(float)piVar2[0x3c4]);
    dVar4 = (double)(float)piVar2[0x3c7];
    if ((dVar5 <= dVar4) && (dVar5 = dVar4, dVar8 < dVar4)) {
      dVar5 = dVar8;
    }
    piVar2[0x3c7] = (int)(float)dVar5;
    if (piVar2[0xb24] == 0) {
      if (((DAT_8333aa90 == 0) && (DAT_8333b028 == 0)) &&
         (iVar3 = FUN_82ee0fe8(dVar5,(double)(float)piVar2[0x3c4]), iVar3 != 0)) {
        if (piVar2[0xb23] != 0) {
          FUN_82c736f0(piVar2);
        }
        piVar2[0xb24] = 1;
        FUN_82c77968(piVar2);
      }
      else if ((((DAT_8333b02c == 0) && (piVar2[0xb23] == 0)) &&
               ((piVar2[0x3f2] == 0 &&
                (((int)param_3 == 0 && (iVar3 = FUN_82ee0ec0((int)(float)piVar2[0x3c8]), iVar3 != 0)
                 ))))) &&
              ((iVar3 = func_0x822c2840(piVar2), iVar3 == 0 || (*(short *)(iVar3 + 2) != 0xe)))) {
        piVar2[0xb23] = 1;
        FUN_82c777b8(piVar2);
        func_0x827d8f60((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848,piVar2[0x199]);
        iVar3 = piVar2[0x199];
        uVar1 = func_0x82b33760();
        func_0x82b3b5b0(uVar1,iVar3);
      }
    }
    if (((piVar2[0xb23] != 0) && (piVar2[0x3f2] == 0)) && (dVar7 < dVar6)) {
      func_0x82d76588(dVar6,piVar2);
    }
    if ((float)piVar2[0x3c7] < (float)piVar2[0x3c8]) {
      piVar2[0x3c8] = piVar2[0x3c7];
    }
  }
  return;
}

