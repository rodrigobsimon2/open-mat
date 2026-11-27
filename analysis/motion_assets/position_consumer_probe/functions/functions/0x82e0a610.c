// rea decompile_all
// name: FUN_82e0a610
// address: 0x82e0a610
// body: available
// range: 0x82e0a610-0x82e0a78f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 9415767a20e9e73bb6e4e09125494ea92571c60cad617515901528904eec86bb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/position_consumer_probe/seeds.tsv (sha256 5faa5871d3c778d89d0bd42238f3e09d6e13a061cebe4a10963603d1dbcfefdb: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e0a610(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar5;
  undefined2 uVar6;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined4 uVar7;
  double dVar8;
  undefined1 auStack_b0 [176];
  
  FUN_82efc908();
  iVar2 = DAT_8344adc0;
  if ((((DAT_835331a0 != 0) && (*(int *)(DAT_835331a0 + 4) == 1)) && (DAT_8344adc0 != 0)) &&
     ((DAT_83574a08 != 0 && (*(int *)(DAT_83574a08 + 0x17c) != 0)))) {
    iVar5 = func_0x82bd8168(DAT_8344adc0,0);
    if (iVar5 != 0) {
      dVar8 = (double)func_0x82bd8158(iVar2,0x18);
      if ((int)dVar8 != 0) {
        if (*(uint *)(DAT_833c80b4 + 0x18) < 0x38) {
          uVar7 = 0;
        }
        else {
          uVar7 = *(undefined4 *)(*(int *)(DAT_833c80b4 + 0x1c) + 0xdc);
        }
        (**(code **)(*DAT_83574980 + 0x10))(DAT_83574980,uVar7,0);
        uVar1 = *(undefined4 *)(DAT_83574a08 + 0x17c);
        uVar6 = entry(*(undefined4 *)(DAT_83574a08 + 0x180));
        uVar3 = func_0x82bfec20(uVar6);
        uVar6 = entry(uVar1);
        uVar4 = func_0x82bfec20(uVar6);
        func_0x827a0878(auStack_b0,0x80,0xffffffff82156b58,uVar4,uVar3);
        iVar2 = *DAT_83574980;
        uVar3 = func_0x822200f8(auStack_b0);
        (**(code **)(iVar2 + 8))
                  (0x4049000000000000,0x4059000000000000,0x4040000000000000,DAT_83574980,uVar7,
                   *(code **)(iVar2 + 8),0xffffffff820c0000,0xffffffffffffffff,uVar3,
                   0xffffffff82000000,8);
        (**(code **)(*DAT_83574980 + 0x14))(DAT_83574980,uVar7);
      }
    }
  }
  return;
}

