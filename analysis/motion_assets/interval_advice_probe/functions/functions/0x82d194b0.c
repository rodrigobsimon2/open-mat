// rea decompile_all
// name: FUN_82d194b0
// address: 0x82d194b0
// body: available
// range: 0x82d194b0-0x82d196a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d194b0(int *param_1,int param_2)

{
  bool bVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  
  if (param_2 != 0) {
    uVar2 = (ulonglong)*(uint *)(param_2 + 4) - 1;
    if ((uVar2 & 0xffffffff) < 4) {
      bVar1 = (int)uVar2 != 0;
      if ((ulonglong)*(uint *)(param_2 + 4) == 2 && bVar1) {
        uVar3 = 0;
        (**(code **)(*param_1 + 0x44))
                  (0,param_1,0xffffffffffffffff,0xffffffff82146d50,*(code **)(*param_1 + 0x44),1,0);
        (**(code **)(*param_1 + 0x44))(uVar3,param_1,0xffffffffffffffff,0xffffffff82146d44);
        (**(code **)(*param_1 + 0x44))
                  (uVar3,param_1,0xffffffffffffffff,0xffffffff82146d38,*param_1,1,0);
        param_1[0x8e] = 2;
      }
      else if (uVar2 == 2 && bVar1) {
        FUN_82d193f0(param_1);
      }
      else if (bVar1) {
        param_1[0x8f] = 0;
        (**(code **)(*param_1 + 0x44))
                  (0,param_1,0xffffffffffffffff,0xffffffff82146ab8,*(code **)(*param_1 + 0x44),0,0);
        param_1[0x8e] = 4;
      }
      else {
        uVar3 = 0;
        (**(code **)(*param_1 + 0x44))
                  (0,param_1,0xffffffffffffffff,0xffffffff82146d2c,*(code **)(*param_1 + 0x44),1,0);
        (**(code **)(*param_1 + 0x44))(uVar3,param_1,0xffffffffffffffff,0xffffffff82146d5c);
        (**(code **)(*param_1 + 0x44))
                  (uVar3,param_1,0xffffffffffffffff,0xffffffff82146d20,*param_1,1,0);
        (**(code **)(*param_1 + 0x44))
                  (uVar3,param_1,0xffffffffffffffff,0xffffffff82146ab8,*(code **)(*param_1 + 0x44),0
                   ,0);
        param_1[0x8e] = 1;
      }
    }
  }
  return;
}

