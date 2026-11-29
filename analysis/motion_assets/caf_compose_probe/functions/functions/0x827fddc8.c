// rea decompile_all
// name: FUN_827fddc8
// address: 0x827fddc8
// body: available
// range: 0x827fddc8-0x827fde17 inclusive
// range: 0x827fde44-0x827fdfff inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4bc9be980707dbf9bb6e596ba9f06803705a1bfaa22e34cd07294929d6c76a92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_compose_probe/seeds.tsv (sha256 f1ef0f699bb8e740dc7306f490589f81a5bb0110cdb2966e174258f0778e86fd: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_827fddc8(int *param_1,int param_2)

{
  byte bVar1;
  uint uVar2;
  ulonglong uVar3;
  int iVar4;
  int iVar5;
  
  uVar3 = 100;
  iVar4 = *(int *)(*(int *)(*(int *)(*param_1 + 4) + 0x34) + 0xe8);
  if (param_2 < 0x29) {
    if (param_2 == 0x28) {
      uVar3 = (ulonglong)(*(byte *)(iVar4 + 2) >> 5) * 0x14;
    }
    else {
      switch(param_2) {
      case 1:
        uVar3 = (((ulonglong)*(byte *)(iVar4 + 1) & 7) + ((ulonglong)*(byte *)(iVar4 + 1) & 7) * 4)
                * 4;
        break;
      case 3:
        uVar3 = func_0x827eb550((double)*(byte *)(iVar4 + 0x178));
        break;
      case 4:
      case 10:
      case 0xb:
        bVar1 = *(byte *)(iVar4 + 1);
        if ((bVar1 & 0xc0) == 0xc0) {
          uVar3 = 100;
        }
        else {
          uVar3 = ((ulonglong)(bVar1 >> 1) & 0x60) + (ulonglong)(bVar1 >> 6);
        }
        break;
      case 6:
        uVar3 = ((ulonglong)(*(byte *)(iVar4 + 1) >> 3) & 7) * 0x14;
        break;
      case 7:
        uVar2 = *(uint *)(*(int *)(*(int *)(*param_1 + 4) + 0x38) + 0x180);
        iVar4 = ((int)(uVar2 << 0x12 | uVar2 >> 0xe) >> 0x18) - (int)*(char *)(DAT_83574a24 + 0x363)
        ;
        iVar5 = (int)*(char *)(DAT_83574a24 + 0x367) - (int)*(char *)(DAT_83574a24 + 0x363);
        if (iVar4 <= iVar5) {
          uVar3 = (longlong)
                  (-((1.0 - (float)(longlong)iVar4 / (float)(longlong)iVar5) * 0.4 - 1.0) * 100.0) &
                  0xff;
        }
      }
    }
  }
  else if (param_2 == 0x2d) {
    uVar3 = (longlong)((float)*(byte *)(iVar4 + 0x163) * 1.4285715) & 0xff;
  }
  else if (param_2 == 0x30) {
    uVar3 = (longlong)((float)*(byte *)(iVar4 + 0x164) * 1.4285715) & 0xff;
  }
  if (100 < (uVar3 & 0xff)) {
    uVar3 = 100;
  }
  return uVar3;
}

