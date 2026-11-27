// rea decompile_all
// name: FUN_82b79be0
// address: 0x82b79be0
// body: available
// range: 0x82b79be0-0x82b79d4f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b79be0(undefined8 param_1,int param_2,int param_3)

{
  int *piVar2;
  undefined8 uVar1;
  undefined8 *puVar3;
  int iVar4;
  int *piVar5;
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [64];
  
  piVar2 = (int *)FUN_82efc908();
  if ((DAT_835748f4 < 0x14) || (0x1d < DAT_835748f4)) {
    piVar2[0x59] = 1;
    piVar2[0x58] = 0;
  }
  else {
    piVar2[0x58] = 2;
    piVar2[0x59] = 3;
  }
  *piVar2 = param_2;
  piVar5 = piVar2 + 4;
  piVar2[1] = *(int *)(param_2 + 0x20);
  uVar1 = func_0x82cc62f0(*(undefined4 *)(param_2 + 0x18),0x2d);
  FUN_82d615c8(piVar5,uVar1);
  puVar3 = (undefined8 *)func_0x82d61470(auStack_50,piVar5);
  *(undefined8 *)(piVar2 + 0x58c) = *puVar3;
  *(undefined8 *)(piVar2 + 0x58e) = puVar3[1];
  puVar3 = (undefined8 *)func_0x82d61458(auStack_40,piVar5);
  *(undefined8 *)(piVar2 + 0x590) = *puVar3;
  *(undefined8 *)(piVar2 + 0x592) = puVar3[1];
  piVar2[0x594] = *(int *)(*(int *)(param_2 + 0x18) + 0x4a8);
  iVar4 = func_0x82cc62f0(*(undefined4 *)(param_2 + 0x18),0x38);
  if (iVar4 != 0) {
    iVar4 = func_0x82220188(0x14);
    if (iVar4 == 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = func_0x82399970();
    }
    piVar2[0x49] = iVar4;
    uVar1 = func_0x82cc62f0(*(undefined4 *)(param_2 + 0x18),0x38);
    func_0x82d60d58(piVar2[0x49],uVar1);
  }
  piVar2[0xd929] = *(int *)(piVar2[1] + 0x70);
  if (param_3 == 0) {
    FUN_82b798a8(piVar2,0);
  }
  else {
    piVar2[0x5b] = (int)piVar2;
    func_0x82369628(DAT_8335eec4,0xffffffff82b79bd0,piVar2 + 0x5b);
  }
  return;
}

