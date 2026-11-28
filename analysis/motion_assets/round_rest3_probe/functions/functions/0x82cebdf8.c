// rea decompile_all
// name: FUN_82cebdf8
// address: 0x82cebdf8
// body: available
// range: 0x82cebdf8-0x82cebe6f inclusive
// range: 0x82cebeb8-0x82cec083 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cebdf8(void)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iStack_2c;
  
  piVar2 = (int *)FUN_82efc90c();
  iVar3 = func_0x82ed07a8();
  if ((((iVar3 != 0) && (piVar2[2] != 0)) && (piVar2[1] != 0)) &&
     (iVar3 = func_0x82cf1ed0(), iVar3 == 0)) {
    switch(DAT_83574900) {
    case 4:
    case 5:
    case 0xd:
    case 0xf:
    case 0x15:
      break;
    default:
      iStack_2c = (int)(longlong)fRam833c80f8;
      iStack_2c = (iRam8333b72c + -0x1e) * iStack_2c;
      iVar3 = func_0x82eda660(0xffffffff83574900,*(undefined4 *)(*piVar2 + 0x2dc));
      if ((iVar3 <= iStack_2c) || (iStack_2c <= (int)*(float *)(*piVar2 + 0x3dd8))) {
        bVar1 = true;
        if (iRam8333b71c != 0) {
          iVar3 = func_0x82b7f0f0(*piVar2);
          if (iRam8333b730 < iVar3) {
            iVar5 = 0;
            iVar4 = 0;
            iVar3 = *(int *)(*piVar2 + 0x17c);
            if (iVar3 != 0) {
              iVar5 = *(int *)(iVar3 + 0xf80);
            }
            iVar3 = *(int *)(*piVar2 + 0x180);
            if (iVar3 != 0) {
              iVar4 = *(int *)(iVar3 + 0xf80);
            }
            if (((iVar5 < 1) || (iVar4 < 1)) && (iVar3 = func_0x82cf2420(piVar2[1],1), iVar3 == 0))
            {
              func_0x82cf1cf0(piVar2[1],1,0,1);
            }
            if (((0 < iVar5) || (0 < iVar4)) && (iVar3 = func_0x82cf2420(piVar2[1],2), iVar3 == 0))
            {
              func_0x82cf1cf0(piVar2[1],2,0,1);
            }
            bVar1 = false;
          }
          else {
            iVar3 = func_0x82cf2420(piVar2[1],1);
            if (iVar3 != 0) {
              func_0x82cf2068(piVar2[1],1);
            }
            iVar3 = func_0x82cf2420(piVar2[1],2);
            if (iVar3 != 0) {
              func_0x82cf2068(piVar2[1],2);
            }
          }
        }
        iVar3 = func_0x82cf2420(piVar2[1],10);
        if (iVar3 == 0) {
          func_0x82cf1cf0(piVar2[1],10,0,1);
        }
        if ((bVar1) && (iVar3 = func_0x82cf2420(piVar2[1],9), iVar3 == 0)) {
          func_0x82cf1cf0(piVar2[1],9,0,1);
        }
      }
    }
  }
  return;
}

