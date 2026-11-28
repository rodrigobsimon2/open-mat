// rea decompile_all
// name: FUN_82d187a0
// address: 0x82d187a0
// body: available
// range: 0x82d187a0-0x82d188ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d187a0(undefined8 param_1,undefined8 param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined8 uVar5;
  
  piVar1 = (int *)FUN_82efc8f8();
  if (piVar1[0x8e] != 3) {
    uVar5 = 0;
    (**(code **)(*piVar1 + 0x44))
              (0,piVar1,0xffffffffffffffff,0xffffffff821444dc,*(code **)(*piVar1 + 0x44),1,0);
    (**(code **)(*piVar1 + 0x44))(uVar5,piVar1,0xffffffffffffffff,0xffffffff8201079c);
    iVar3 = 0;
    if (*(short *)(piVar1 + 0x4a) != 0) {
      iVar2 = 0;
      do {
        iVar3 = iVar3 + 1;
        iVar4 = piVar1[0x49] + iVar2;
        *(int *)(piVar1[0x49] + iVar2) = iVar3;
        if (*(int *)(iVar4 + 0x44) == 0) {
          *(undefined4 *)(iVar4 + 0x50) = 0;
        }
        else {
          func_0x827a0a78(*(int *)(iVar4 + 0x44),*(undefined2 *)(iVar4 + 0x48),0xffffffff82010980);
          *(undefined4 *)(iVar4 + 0x50) = 1;
        }
        iVar2 = iVar2 + 0x54;
      } while (iVar3 < (int)(uint)*(ushort *)(piVar1 + 0x4a));
    }
    func_0x82b4d098(piVar1,param_2);
    piVar1[0x8e] = 3;
  }
  return;
}

