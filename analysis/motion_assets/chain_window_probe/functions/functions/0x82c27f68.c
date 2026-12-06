// rea decompile_all
// name: FUN_82c27f68
// address: 0x82c27f68
// body: available
// range: 0x82c27f68-0x82c28057 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c27f68(double param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  double dVar3;
  undefined1 auStack_60 [72];
  
  iVar1 = *(int *)(*(int *)(param_2 + 0x20) + 0x130);
  if (*(int *)(param_2 + 0x4c) != 0) {
    param_1 = -param_1;
  }
  dVar3 = (double)func_0x82c258d0(param_2);
  dVar3 = -dVar3;
  if (*(int *)(iVar1 + 0x2ed8) == 0) {
    uVar2 = *(uint *)(iVar1 + 0x668c);
    if (7 < uVar2) goto LAB_82c28008;
    if (uVar2 != 0) {
      if ((uVar2 == 1) || (uVar2 == 2)) goto LAB_82c28008;
      if ((uVar2 != 3) && (((uVar2 == 4 || (uVar2 == 5)) || (uVar2 == 6)))) {
        dVar3 = (double)func_0x827a47f8((double)((float)((double)(float)((double)*(float *)(iVar1 + 
                                                  0x66c0) + dVar3) + param_1) -
                                                *(float *)(iVar1 + 0x3dbc)));
        goto LAB_82c28008;
      }
    }
  }
  dVar3 = (double)(float)(dVar3 + param_1);
LAB_82c28008:
  dVar3 = (double)func_0x827a47f8(dVar3);
  func_0x827a3bb8(*(undefined4 *)(param_2 + 0x100),auStack_60);
  func_0x8279e778(-dVar3,auStack_60,auStack_60);
  func_0x827a3f78(*(undefined4 *)(param_2 + 0x100),auStack_60);
  *(float *)(param_2 + 0xb60) = (float)dVar3;
  return;
}

