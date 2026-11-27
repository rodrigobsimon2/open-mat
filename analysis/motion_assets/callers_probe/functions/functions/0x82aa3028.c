// rea decompile_all
// name: FUN_82aa3028
// address: 0x82aa3028
// body: available
// range: 0x82aa3028-0x82aa3267 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82aa3028(int *param_1)

{
  int iVar3;
  int *piVar4;
  ulonglong uVar1;
  undefined8 uVar2;
  undefined4 uVar5;
  
  iVar3 = param_1[0x36];
  if (6 < iVar3 - 1U) {
    return 0;
  }
  if (iVar3 == 2) {
    piVar4 = (int *)func_0x82ee92d0(DAT_83574a00);
    if (piVar4 == (int *)0x0) {
      return 0;
    }
    uVar1 = (**(code **)(*piVar4 + 0x10))(piVar4,param_1 + 0x37);
    if ((uVar1 & 0xffffffff) == 0) {
      return 0;
    }
    if (param_1[0x35] == 0) {
      iVar3 = FUN_827a4b28(uVar1,0,0,0);
      param_1[0x34] = iVar3;
      piVar4 = (int *)(**(code **)(*param_1 + 0x128))(param_1);
      param_1[0x35] = (int)piVar4;
      (**(code **)(*piVar4 + 100))(piVar4,param_1);
      iVar3 = param_1[0x35];
      *(undefined4 *)(iVar3 + 0x174) = 0;
      *(undefined4 *)(iVar3 + 0x170) = 1;
      func_0x82369628(DAT_8335eec4,0xffffffff8295c538);
      param_1[0x36] = 3;
      return 0;
    }
  }
  else {
    if (iVar3 == 3) {
      if (param_1[0x35] == 0) {
        return 0;
      }
      if (*(int *)(param_1[0x35] + 0x174) == 0) {
        return 0;
      }
      func_0x8295c578();
      param_1[0x36] = 4;
      return 0;
    }
    if (iVar3 == 4) {
      if (param_1[0x35] == 0) {
        return 0;
      }
      uVar2 = func_0x82ee92e0(DAT_83574a00);
      func_0x82925090(param_1[0x35],param_1[0x34],uVar2);
      if (param_1[0x2b] == 0) {
        uVar5 = 0;
      }
      else {
        uVar5 = *(undefined4 *)(param_1[0x2b] + 0x24);
      }
      func_0x82921628(param_1[0x35],0,uVar5);
      func_0x829277c8(param_1[0x35]);
      iVar3 = param_1[0x35];
      *(undefined4 *)(iVar3 + 0x17c) = 0;
      *(undefined4 *)(iVar3 + 0x178) = 1;
      func_0x82369628(DAT_8335eec4,0xffffffff8295c5e8);
      param_1[0x36] = 5;
      return 0;
    }
    if (iVar3 != 5) {
      if (iVar3 == 6) {
        if ((int *)param_1[0x35] == (int *)0x0) {
          return 0;
        }
        iVar3 = (**(code **)(*(int *)param_1[0x35] + 4))();
        if (iVar3 == 0) {
          return 0;
        }
        param_1[0x36] = 7;
        return 0;
      }
      if (iVar3 != 1) {
        return 1;
      }
      iVar3 = func_0x828f9260(param_1);
      if (iVar3 == 0) {
        return 0;
      }
      param_1[0x36] = 2;
      return 0;
    }
    if (param_1[0x35] == 0) {
      return 0;
    }
    if (*(int *)(param_1[0x35] + 0x17c) == 0) {
      return 0;
    }
    func_0x8295c628();
    func_0x829276f8(param_1[0x35]);
  }
  param_1[0x36] = 6;
  return 0;
}

