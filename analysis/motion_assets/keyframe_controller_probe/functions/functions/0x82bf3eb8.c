// rea decompile_all
// name: FUN_82bf3eb8
// address: 0x82bf3eb8
// body: available
// range: 0x82bf3eb8-0x82bf4017 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bf3eb8(undefined8 param_1,undefined4 *param_2)

{
  int iVar2;
  undefined8 uVar1;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined1 auStack_40 [64];
  
  iVar2 = FUN_82efc90c();
  uStack_50 = *param_2;
  uStack_4c = param_2[1];
  uStack_48 = param_2[2];
  uStack_44 = 0x3f800000;
  if (*(int **)(iVar2 + 0x98) != (int *)0x0) {
    uVar1 = (**(code **)(**(int **)(iVar2 + 0x98) + 0x4c))();
    func_0x82d46490(auStack_40,uVar1,0xffffffff8333446c,0xffffffff83334460,0,0xffffffffffffffff,1);
    func_0x82d450b8(auStack_40,1,&uStack_50,4);
    func_0x82d459d0(auStack_40);
  }
  if (*(int **)(iVar2 + 200) != (int *)0x0) {
    uVar1 = (**(code **)(**(int **)(iVar2 + 200) + 0x4c))();
    func_0x82d46490(auStack_40,uVar1,0xffffffff8333446c,0xffffffff83334460,0,0xffffffffffffffff,1);
    func_0x82d450b8(auStack_40,1,&uStack_50,4);
    func_0x82d459d0(auStack_40);
  }
  if (*(int **)(iVar2 + 0xe4) != (int *)0x0) {
    uVar1 = (**(code **)(**(int **)(iVar2 + 0xe4) + 0x4c))();
    func_0x82d46490(auStack_40,uVar1,0xffffffff8333446c,0xffffffff83334460,0,0xffffffffffffffff,1);
    func_0x82d450b8(auStack_40,1,&uStack_50,4);
    func_0x82d459d0(auStack_40);
  }
  return;
}

