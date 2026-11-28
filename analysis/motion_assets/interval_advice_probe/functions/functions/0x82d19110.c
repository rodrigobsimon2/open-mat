// rea decompile_all
// name: FUN_82d19110
// address: 0x82d19110
// body: available
// range: 0x82d19110-0x82d192a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d19110(undefined8 param_1,int param_2)

{
  int iVar1;
  int *piVar3;
  undefined2 *puVar4;
  int iVar5;
  ulonglong uVar2;
  undefined8 uVar6;
  undefined8 uVar7;
  int local_70 [4];
  undefined1 auStack_60 [96];
  
  piVar3 = (int *)FUN_82efc900();
  iVar1 = DAT_8344a8ac;
  if (param_2 != 0) {
    func_0x827a0a78(auStack_60,0x10,0xffffffff82010980);
    func_0x82b29d10(iVar1,0x83,auStack_60);
    func_0x82b29d10(iVar1,0x84,auStack_60);
  }
  if (DAT_835331a0 == 0) {
    return;
  }
  if (*(int *)(DAT_835331a0 + 8) == 0) {
    uVar7 = 0;
    local_70[0] = 0;
    if (iVar1 == 0) {
      return;
    }
    uVar6 = 0x60e28316;
    if (*(int *)(DAT_835331a0 + 100) == -1) {
      uVar7 = 2;
      local_70[0] = -0x5430b05f;
      uVar6 = 0x6e772a59;
    }
    else {
      puVar4 = (undefined2 *)func_0x82e09018();
      if (puVar4 == (undefined2 *)0x0) {
        return;
      }
      iVar5 = func_0x82ed42e8(*puVar4,local_70,0,0);
      if (iVar5 == 0) {
        return;
      }
    }
    if ((piVar3[0x91] == local_70[0]) && (param_2 == 0)) {
      return;
    }
    piVar3[0x91] = local_70[0];
    func_0x82b29b88(iVar1,uVar7);
    func_0x82b29c10(iVar1,uVar6);
    iVar5 = piVar3[0x91];
  }
  else {
    piVar3[0x91] = 0;
    func_0x82b29b88(iVar1,2);
    func_0x82b29c10(iVar1,0x6e772a59);
    iVar5 = 0x7cc714cd;
  }
  uVar2 = func_0x82b29cb0(iVar1,iVar5,0);
  if ((uVar2 & 0xffffffff) == 0) {
    uVar2 = 0xffffffff82010980;
  }
  func_0x82d0fc70(piVar3[0x49],1,uVar2);
  (**(code **)(*piVar3 + 0xdc))(piVar3,4,1);
  return;
}

