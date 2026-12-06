// rea decompile_all
// name: FUN_82c1f260
// address: 0x82c1f260
// body: available
// range: 0x82c1f260-0x82c1f37f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c1f260(double param_1,int *param_2,undefined8 param_3)

{
  float fVar1;
  double dVar2;
  
  if ((*(int *)(param_2[8] + 0x130) == 0) || (*(int *)(*(int *)(param_2[8] + 0x130) + 0x3d18) == 0))
  {
    fVar1 = (float)(ABS((double)(float)param_2[0x76]) + ABS(param_1)) + (float)param_2[0x74];
    param_2[0x74] = (int)fVar1;
    if (4.2949673e+09 < fVar1) {
      param_2[0x74] = 0x4f800000;
    }
    dVar2 = (double)func_0x8223a920(param_2);
    param_2[0x70] = (int)(float)dVar2;
    fVar1 = (float)param_2[0x75] + (float)param_2[0x74];
    if ((float)param_2[0x75] + (float)param_2[0x74] < 0.0) {
      fVar1 = 0.0;
    }
    if (fVar1 < (float)param_2[0x73]) {
      if (param_2[0x43] != 0) {
        (**(code **)(*(int *)param_2[0x42] + 0x28))
                  ((double)(float)((double)(float)param_2[0x44] + param_1));
        (**(code **)(*param_2 + 0x40))(param_2);
      }
      if ((param_2[0x7a] == 0) || (param_2[0x43] != 0)) {
        (**(code **)(*param_2 + 0x44))((double)(float)param_2[0x70],param_2,param_3,0);
      }
    }
  }
  return;
}

