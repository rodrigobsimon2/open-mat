// rea decompile_all
// name: FUN_82ce75f8
// address: 0x82ce75f8
// body: available
// range: 0x82ce75f8-0x82ce764f inclusive
// range: 0x82ce7690-0x82ce7783 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ce75f8(undefined8 param_1,int param_2,undefined8 param_3)

{
  int iVar1;
  uint uVar2;
  
  FUN_82efc908();
  if (param_2 != 0) {
    uVar2 = 0;
    do {
      if ((1 << (uVar2 & 0x3f) & *(uint *)(param_2 + 4)) == 0) goto switchD_82ce764c_default;
      iVar1 = (int)param_3;
      switch(uVar2) {
      case 0:
        iVar1 = func_0x82cf9e98(param_3);
        break;
      case 1:
        iVar1 = func_0x82cfa410(param_3);
        break;
      case 2:
        iVar1 = func_0x82cf9f60(param_3);
        break;
      case 3:
        iVar1 = func_0x82cf9fb0(param_3);
        break;
      case 4:
        if (iVar1 == 0x29) {
          return 1;
        }
        goto switchD_82ce764c_default;
      case 5:
        if (iVar1 == 0x33) {
          return 1;
        }
        goto switchD_82ce764c_default;
      case 6:
        if (iVar1 == 7) {
          return 1;
        }
        if (iVar1 == 0x2a) {
          return 1;
        }
        goto switchD_82ce764c_default;
      case 7:
        if (iVar1 == 8) {
          return 1;
        }
        if (iVar1 == 0x34) {
          return 1;
        }
        goto switchD_82ce764c_default;
      case 8:
        iVar1 = func_0x82cfa000(param_3);
        break;
      case 9:
        iVar1 = func_0x82cfa050(param_3);
        break;
      case 10:
        iVar1 = func_0x82cfa230(param_3);
        break;
      case 0xb:
        iVar1 = func_0x82cfa280(param_3);
        break;
      case 0xc:
        iVar1 = func_0x82cfa2d0(param_3);
        break;
      case 0xd:
        iVar1 = func_0x82cfa320(param_3);
        break;
      case 0xe:
        iVar1 = func_0x82cfa370(param_3);
        break;
      case 0xf:
        iVar1 = func_0x82cfa3c0(param_3);
        break;
      default:
        goto switchD_82ce764c_default;
      }
      if (iVar1 != 0) {
        return 1;
      }
switchD_82ce764c_default:
      uVar2 = uVar2 + 1;
    } while (uVar2 < 0x10);
  }
  return 0;
}

