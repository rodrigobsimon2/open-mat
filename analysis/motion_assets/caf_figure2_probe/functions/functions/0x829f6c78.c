// rea decompile_all
// name: FUN_829f6c78
// address: 0x829f6c78
// body: available
// range: 0x829f6c78-0x829f6deb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db54660a8314e2310d2b053f9677c92b4decc148b98c8cc9ebec204ae8f8f6b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure2_probe/seeds.tsv (sha256 403ae4075b606576f6a50cfed8066ec7901a894b0d4d4e7359f39cbb0342ea54: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_829f6c78(int *param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = param_1[0x46];
  if (7 < uVar1) {
    return 1;
  }
  if (uVar1 != 1) {
    if (uVar1 == 2) {
      if ((iRam8335e8ac != 0) && (*(int *)(iRam8335e8ac + 0x414) != 0)) {
        func_0x8234e6f8(*(int *)(iRam8335e8ac + 0x414),1,0);
      }
      param_1[0x46] = 3;
      return 1;
    }
    if (uVar1 == 3) {
      if (iRam8335e8ac == 0) {
        return 1;
      }
      if (*(int *)(iRam8335e8ac + 0x414) == 0) {
        return 1;
      }
      iVar2 = func_0x8234e2f0();
      if (iVar2 == 0) {
        return 1;
      }
      iVar2 = func_0x82ee9010(uRam83574a00);
      if (iVar2 == 0) {
        param_1[0x43] = 0;
      }
      else {
        param_1[0x43] = 1;
      }
      iVar2 = 5;
      if (param_1[0x43] == 0) {
        iVar2 = 7;
      }
      param_1[0x40] = iVar2;
      param_1[0x46] = 0;
      return 1;
    }
    if (uVar1 == 4) {
      param_1[0x47] = 1;
      param_1[0xba6] = 1;
      (**(code **)(*param_1 + 0x11c))(param_1);
      param_1[0x46] = 5;
      return 1;
    }
    if (uVar1 == 5) {
      return 1;
    }
    if (uVar1 == 6) {
      if (iRam8335e8ac == 0) {
        return 1;
      }
      func_0x8234b6b0();
      func_0x8234ceb0(iRam8335e8ac);
      return 1;
    }
    if (uVar1 != 0) {
      func_0x828f2ed0(uRam834458f8,param_1[1],0);
      param_1[0x46] = 8;
      return 1;
    }
  }
  return 0;
}

