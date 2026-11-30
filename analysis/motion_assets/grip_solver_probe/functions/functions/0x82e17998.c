// rea decompile_all
// name: FUN_82e17998
// address: 0x82e17998
// body: available
// range: 0x82e17998-0x82e17afb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e17998(int param_1,uint param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int *in_r13;
  undefined1 auStack_f0 [12];
  undefined1 uStack_e4;
  undefined4 uStack_60;
  undefined4 uStack_58;
  undefined4 uStack_4c;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined1 uStack_34;
  undefined1 uStack_31;
  
  if (*(int *)(param_1 + 4) != 0) goto LAB_82e17a20;
  if (param_2 == 0) {
    iVar2 = func_0x82220188(0x20);
    if (iVar2 == 0) {
LAB_82e17a18:
      uVar3 = 0;
    }
    else {
      uVar3 = func_0x82e199f8();
    }
  }
  else if (param_2 == 1) {
    iVar2 = func_0x82220188(0x20);
    if (iVar2 == 0) goto LAB_82e17a18;
    uVar3 = func_0x82e19c68();
  }
  else {
    if (2 < param_2) goto LAB_82e17a20;
    iVar2 = func_0x82220188(0x18);
    if (iVar2 == 0) goto LAB_82e17a18;
    uVar3 = func_0x82e19ee8();
  }
  *(undefined4 *)(param_1 + 4) = uVar3;
LAB_82e17a20:
  if (*(int *)(param_1 + 0xc) == 0) {
    func_0x825a3750(auStack_f0);
    uStack_e4 = 3;
    uStack_34 = 5;
    uStack_31 = 0;
    uStack_38 = 0x3c23d70a;
    uStack_58 = 0;
    uStack_4c = 0;
    uStack_60 = 0;
    uStack_3c = 0;
    uStack_40 = 0;
    uStack_44 = 0;
    piVar1 = *(int **)(*(int *)(*in_r13 + 8) + 0x2c);
    iVar2 = (**(code **)(*piVar1 + 4))(piVar1,0x220);
    *(undefined2 *)(iVar2 + 4) = 0x220;
    uVar3 = func_0x825a2fa0(iVar2,auStack_f0);
    *(undefined4 *)(param_1 + 0xc) = uVar3;
    iVar2 = *(int *)(iRam833564a8 + 0x100);
    if (iVar2 != 0) {
      func_0x825961d8(iVar2);
      func_0x82596608(iVar2,*(undefined4 *)(param_1 + 0xc),1);
      func_0x82596210(iVar2);
    }
  }
  return;
}

