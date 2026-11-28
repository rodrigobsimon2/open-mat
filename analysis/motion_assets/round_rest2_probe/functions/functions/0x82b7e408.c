// rea decompile_all
// name: FUN_82b7e408
// address: 0x82b7e408
// body: available
// range: 0x82b7e408-0x82b7e45b inclusive
// range: 0x82b7e748-0x82b7e757 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b7e408(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  
  iVar1 = FUN_82efc908();
  iVar3 = iRam8335d5b0;
  uVar4 = 0;
  if (iRam8335d5b0 == 0) {
    uVar4 = 1;
  }
  else {
    switch(*(undefined4 *)(iVar1 + 0x338)) {
    case 0:
      *(undefined4 *)(iVar1 + 0x338) = 9;
    case 9:
      func_0x82c547c8(uRam834501cc);
      iVar3 = func_0x82c576a8(uRam834501cc);
      if (iVar3 != 0) {
        uVar4 = 0;
        *(undefined4 *)(iVar1 + 0x338) = 1;
      }
      break;
    case 1:
      iVar2 = func_0x82b4d818(piRam83574a14,0x52);
      if (iVar2 == 0) {
        func_0x82b4d460(piRam83574a14);
        func_0x82b4c5c0(piRam83574a10);
        *(undefined4 *)(iVar1 + 0x330) = 0x58;
        *(undefined4 *)(iVar1 + 0x338) = 2;
        uVar4 = 0;
        *(undefined4 *)(iVar3 + 0x28b0) = 0xffffffff;
      }
      break;
    case 2:
      func_0x82b29f28(uRam8344a8ac,0xd,0x1b);
      uVar4 = 0;
      *(undefined4 *)(iVar1 + 0x338) = 3;
      break;
    case 3:
      iVar3 = func_0x82b29b00(uRam8344a8ac,0xd);
      if (iVar3 != 0) {
        uVar4 = 0;
        *(undefined4 *)(iVar1 + 0x338) = 4;
      }
      break;
    case 4:
      (**(code **)(*piRam83574a10 + 0x10))(piRam83574a10,0x15,1);
      (**(code **)(*piRam83574a10 + 0x34))(piRam83574a10,0xffffffffffffffff);
      uVar4 = 0;
      *(undefined4 *)(iVar1 + 0x338) = 5;
      break;
    case 5:
      iVar3 = (**(code **)(*piRam83574a10 + 0x38))();
      if (iVar3 != 0) {
        iVar3 = (**(code **)(*piRam83574a14 + 0x80))(piRam83574a14,*(undefined4 *)(iVar1 + 0x330));
        if (iVar3 == 0) {
          (**(code **)(*piRam83574a14 + 0x7c))(piRam83574a14,*(undefined4 *)(iVar1 + 0x330),0);
        }
        (**(code **)(*piRam83574a14 + 0x88))(piRam83574a14,*(undefined4 *)(iVar1 + 0x330),0);
        uVar4 = 0;
        *(undefined4 *)(iVar1 + 0x338) = 6;
      }
      break;
    case 6:
      iVar3 = (**(code **)(*piRam83574a14 + 0x90))(piRam83574a14,*(undefined4 *)(iVar1 + 0x330));
      if (iVar3 != 0) {
        (**(code **)(*piRam83574a14 + 0x84))(piRam83574a14,*(undefined4 *)(iVar1 + 0x330));
        uVar4 = 0;
        *(undefined4 *)(iVar1 + 0x338) = 8;
        *(undefined4 *)(iVar1 + 0x33c) = 0;
      }
      break;
    case 8:
      func_0x82b29aa8(uRam8344a8ac,0xd);
      uVar4 = 1;
      break;
    case 10:
      iVar3 = func_0x82b29b20(uRam8344a8ac);
      if (iVar3 == 0) {
        return 0;
      }
      iVar3 = (**(code **)(*piRam83574a10 + 0x38))();
      if (iVar3 == 0) {
        return 0;
      }
      (**(code **)(*piRam83574a14 + 0x84))(piRam83574a14,*(undefined4 *)(iVar1 + 0x330));
      func_0x82b4d460(piRam83574a14);
      func_0x82b4c5c0(piRam83574a10);
      func_0x82b29aa8(uRam8344a8ac,0xd);
      func_0x82b29aa8(uRam8344a8ac,6);
      *(undefined4 *)(iVar1 + 0x338) = 0xb;
      *(undefined4 *)(iVar1 + 0x33c) = 0;
    default:
      uVar4 = 1;
    }
  }
  return uVar4;
}

