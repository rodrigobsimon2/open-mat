// rea decompile_all
// name: FUN_82d86578
// address: 0x82d86578
// body: available
// range: 0x82d86578-0x82d8669f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5bddfc65c9c829554d0f454a7476fdf6990794f1cf807269ce391dd526303e42
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_core_probe/seeds.tsv (sha256 7ab18741b8e8c57afdd364d5e2dd4530d63483067789b8238eb6dc15af09ef3d: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_82d86578(int *param_1,undefined8 param_2,int *param_3,undefined8 param_4)

{
  bool bVar1;
  int iVar2;
  undefined1 auStack_70 [88];
  
  func_0x82d864d8(param_1,param_3,param_4);
  if ((param_1[1] != 2) || (bVar1 = false, *param_1 != -1)) {
    bVar1 = true;
  }
  if (bVar1) {
    if (param_1[1] == 2) {
      iVar2 = func_0x822c1278(param_3,param_1);
      if ((iVar2 == 0) || (*(short *)(iVar2 + 2) != 0xe)) {
        func_0x82b7fe00(auStack_70,param_1,0xffffffffffffffff);
      }
      else {
        iVar2 = (**(code **)(*param_3 + 0x180))(param_3);
        if (iVar2 != 0) {
          param_1[6] = 1;
        }
      }
    }
    else {
      param_1[2] = 0;
      param_1[10] = 0;
      param_1[0xd] = 0;
      param_1[3] = -1;
      *param_1 = -1;
      param_1[1] = 2;
      param_1[4] = 0;
      param_1[0xb] = -1;
      param_1[7] = 0;
      param_1[0xc] = 0;
      param_1[0xe] = 0;
      param_1[0xf] = -1;
      param_1[0x10] = -1;
      param_1[0x11] = -1;
    }
  }
  return param_1;
}

