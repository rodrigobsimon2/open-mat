// rea decompile_all
// name: FUN_829f7440
// address: 0x829f7440
// body: available
// range: 0x829f7440-0x829f74b3 inclusive
// range: 0x829f76c0-0x829f76d7 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db54660a8314e2310d2b053f9677c92b4decc148b98c8cc9ebec204ae8f8f6b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure2_probe/seeds.tsv (sha256 403ae4075b606576f6a50cfed8066ec7901a894b0d4d4e7359f39cbb0342ea54: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_829f7440(int *param_1)

{
  int iVar2;
  ulonglong uVar1;
  
  iVar2 = func_0x82ee8db0(uRam83574a00,0xffffffffffffffff);
  if (iVar2 == 0) {
    return;
  }
  iVar2 = FUN_829f6c78(param_1);
  if (iVar2 != 0) {
    return;
  }
  uVar1 = func_0x82ee8de0(uRam83574a00,0xffffffffffffffff);
  iVar2 = (int)uVar1;
  switch(param_1[0x40]) {
  case 1:
    func_0x82ee8d30(uRam83574a00,0x912,uRam8333a048 & 0xff,0);
    param_1[0x40] = param_1[0x40] + 1;
    break;
  case 2:
    if (iVar2 == 0) {
      FUN_829f6bb0(param_1);
      param_1[0x40] = 0x13;
      return;
    }
  case 0x15:
  case 0x17:
LAB_829f76ac:
    (**(code **)(*param_1 + 0x11c))(param_1);
    break;
  case 3:
    iVar2 = func_0x82ecee90();
    if (iVar2 != 0) {
      func_0x82ee8d30(uRam83574a00,0x8fc,uRam8333a048 & 0xff,0);
      param_1[0x40] = param_1[0x40] + 1;
      return;
    }
    goto LAB_829f759c;
  case 4:
    if (iVar2 == 0) {
      param_1[0x46] = 4;
      return;
    }
    if (iVar2 == 1) {
      param_1[0x40] = 7;
      return;
    }
    goto LAB_829f76ac;
  case 5:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 6:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 7:
    func_0x82ee8d30(uRam83574a00,0x8fd,uRam8333a048 & 0xff,0);
    param_1[0x40] = param_1[0x40] + 1;
    break;
  case 8:
    param_1[0x40] = 0;
    if (iVar2 == 0) {
      param_1[0x40] = (-(uint)(param_1[0x43] != 0) & 0xfffffffc) + 0xd;
    }
    else {
      if (iVar2 == 1) {
        iVar2 = func_0x82ecee90();
        if (iVar2 != 0) {
          iVar2 = 0xf;
LAB_829f768c:
          param_1[0x40] = iVar2;
        }
      }
      else {
        iVar2 = func_0x82ecee90();
        if (iVar2 != 0) {
          iVar2 = 3;
          goto LAB_829f768c;
        }
      }
      if (param_1[0x43] != 0) {
        param_1[0x40] = 0;
      }
    }
    if (param_1[0x40] != 0) {
      return;
    }
    goto LAB_829f76ac;
  case 9:
    func_0x82ee8d30(uRam83574a00,0x913,uRam8333a048 & 0xff,0);
    param_1[0x40] = param_1[0x40] + 1;
    break;
  case 10:
    if (iVar2 == -1) {
      param_1[0x40] = (-(uint)(param_1[0x43] != 0) & 0xfffffffa) + 0xd;
    }
    else {
      *(byte *)(iRam83577434 + 0x162b8) =
           (byte)((uVar1 & 0xffffffff) << 5) | *(byte *)(iRam83577434 + 0x162b8) & 0x1f;
      if (iRam8335e8ac != 0) {
        *(int *)(iRam8335e8ac + 0x418) = iVar2 + 0x27;
      }
      param_1[0x40] = 0xb;
    }
    break;
  case 0xb:
    func_0x82ee8d30(uRam83574a00,0x919,uRam8333a048 & 0xff,0);
    param_1[0x40] = param_1[0x40] + 1;
    break;
  case 0xc:
    if (iVar2 != -1) {
      if (iRam8335e8ac != 0) {
        *(int *)(iRam8335e8ac + 0x41c) = iVar2;
      }
      param_1[0x46] = 6;
      param_1[0x44] = 1;
      return;
    }
    goto code_r0x829f77a0;
  case 0xd:
    func_0x82ee8d30(uRam83574a00,0x8fe,uRam8333a048 & 0xff,0);
    param_1[0x40] = param_1[0x40] + 1;
    break;
  case 0xe:
    if (iVar2 != 0) {
      if (iVar2 == 1) {
        func_0x82ecee90();
                    /* WARNING: Bad instruction - Truncating control flow here */
        halt_baddata();
      }
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
code_r0x829f77a0:
    param_1[0x40] = 9;
    break;
  case 0xf:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x10:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x11:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x12:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x13:
    iVar2 = func_0x8234b298(iRam8335e8ac);
    if (iVar2 == 1) {
      param_1[0x40] = 0x14;
      return;
    }
    param_1[0x40] = 3;
    iVar2 = func_0x82ecee90();
    if (iVar2 != 0) {
      param_1[0x40] = 3;
    }
    if (param_1[0x43] == 0) {
      return;
    }
LAB_829f759c:
    param_1[0x40] = 7;
    break;
  case 0x14:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x16:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}

