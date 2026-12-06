// rea decompile_all
// name: FUN_82649688
// address: 0x82649688
// body: available
// range: 0x82649688-0x8264974b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82649688(undefined8 param_1,longlong param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  int iVar5;
  
  iVar3 = FUN_82efc8fc();
  uVar1 = *(uint *)(*(int *)(iVar3 + 0x2c) + 0x1c);
  uVar4 = (ulonglong)uVar1;
  if (0 < (int)uVar1) {
    iVar5 = 0;
    do {
      iVar2 = *(int *)(iVar5 + *(int *)(iVar3 + 0x20));
      if (-1 < iVar2) {
        iVar2 = *(int *)(iVar2 * 4 + *(int *)(iVar3 + 8));
        if (iVar2 != 0) {
          func_0x825a2950(iVar2,param_2,param_2 + 0x10);
          func_0x825a0a90(iVar2);
          (**(code **)(*(int *)(iVar2 + 0xe0) + 0x40))(iVar2 + 0xe0,0xffffffff82068250);
          func_0x825a0a90(iVar2);
          (**(code **)(*(int *)(iVar2 + 0xe0) + 0x44))(iVar2 + 0xe0,0xffffffff82068250);
        }
      }
      uVar4 = uVar4 - 1;
      iVar5 = iVar5 + 4;
      param_2 = param_2 + 0x30;
    } while (uVar4 != 0);
  }
  return;
}

