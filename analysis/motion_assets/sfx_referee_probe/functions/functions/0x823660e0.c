// rea decompile_all
// name: FUN_823660e0
// address: 0x823660e0
// body: available
// range: 0x823660e0-0x8236634b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_823660e0(void)

{
  int *piVar2;
  undefined8 uVar1;
  undefined4 *puVar3;
  int iVar4;
  int *piVar5;
  
  piVar2 = (int *)FUN_82efc90c();
  if (DAT_8344a8a8 != 0) {
    uVar1 = func_0x82b29548(DAT_8344a8a8,piVar2[0x2c]);
    piVar2[0x22] = DAT_83574a60;
    puVar3 = (undefined4 *)func_0x82220188(0x110);
    if (puVar3 == (undefined4 *)0x0) {
      puVar3 = (undefined4 *)0x0;
    }
    else {
      func_0x8275a590();
      *puVar3 = &DAT_820106a0;
    }
    piVar2[0x23] = (int)puVar3;
    iVar4 = func_0x82220188(0x160);
    if (iVar4 == 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = func_0x82c67490();
    }
    piVar2[0x24] = iVar4;
    iVar4 = func_0x82220188(0x1f0);
    if (iVar4 == 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = func_0x82c6da30();
    }
    piVar2[0x25] = iVar4;
    (**(code **)(*piVar2 + 100))(piVar2);
    (**(code **)(*piVar2 + 0x20))(piVar2,uVar1,0,DAT_83574a44,0xffffffffffffffff);
    piVar2[0x28] = 4;
    piVar5 = piVar2 + 0x34;
    uVar1 = func_0x82c4e9d0(piVar2,0);
    uVar1 = func_0x82b2d0f8(uVar1,0);
    func_0x82c7c6e0(piVar5,uVar1);
    func_0x82c7c720(piVar5,0,1,5);
    func_0x82c7c720(piVar5,1,1,6);
    func_0x82c7c740(piVar5,0,0xffffffff820121bc);
    func_0x82c7c740(piVar5,1,0xffffffff820121b0);
    func_0x82c7c740(piVar5,2,0xffffffff82012114);
    func_0x82c7c740(piVar5,3,0xffffffff820121a0);
    func_0x82c7c740(piVar5,4,0xffffffff82012194);
    func_0x82c7c740(piVar5,5,0xffffffff82012188);
    func_0x82c7c740(piVar5,6,0xffffffff8201217c);
    func_0x82c7c740(piVar5,7,0xffffffff82012170);
    func_0x82c7c740(piVar5,8,0xffffffff82012164);
    func_0x82c7c740(piVar5,9,0xffffffff82012158);
    func_0x82c7c750(piVar5,0,0xffffffff82012148);
    func_0x82c7c750(piVar5,1,0xffffffff82012140);
    func_0x82c7c818(piVar5,0,0x7c504b7d);
    func_0x82c7c818(piVar5,1,0x7c504b7d);
    func_0x82c7d328(piVar5);
  }
  func_0x82366038(piVar2);
  return;
}

