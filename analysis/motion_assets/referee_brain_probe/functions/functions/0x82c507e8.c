// rea decompile_all
// name: FUN_82c507e8
// address: 0x82c507e8
// body: available
// range: 0x82c507e8-0x82c50a5f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1fad15869365f2b8afade26ed2202f9688443486c2303621e3c8da5a86a90038
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_brain_probe/seeds.tsv (sha256 480c2545935a63211de9ff8e92744455f773dbf84825e16df1373d80c178c738: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82c507e8(void)

{
  int iVar1;
  int *piVar2;
  code *pcVar3;
  undefined1 auStack_e0 [4];
  int *piStack_dc;
  undefined1 auStack_d0 [4];
  int *piStack_cc;
  undefined1 auStack_b0 [4];
  int *piStack_ac;
  undefined1 auStack_90 [4];
  int *piStack_8c;
  
  iVar1 = FUN_82efc900();
  if (*(uint *)(iRam833c80b4 + 0x18) < 4) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = *(int **)(*(int *)(iRam833c80b4 + 0x1c) + 0xc);
  }
  *(int *)(iVar1 + 0x44) = piVar2[0x23];
  *(int *)(iVar1 + 0x48) = piVar2[0x1b];
  *(int *)(iVar1 + 0x4c) = piVar2[9];
  *(int *)(iVar1 + 0x50) = piVar2[7];
  *(int *)(iVar1 + 0x54) = piVar2[8];
  *(int *)(iVar1 + 0x58) = piVar2[0x25];
  *(int *)(iVar1 + 0x5c) = piVar2[0x26];
  *(int *)(iVar1 + 0x60) = piVar2[0x1c];
  *(int *)(iVar1 + 100) = piVar2[0x1d];
  if (*(int *)(iVar1 + 0x38) == 1) {
    (**(code **)(*piVar2 + 0x5c))(piVar2,0,0);
    (**(code **)(*piVar2 + 0xc))(piVar2,0,0);
    (**(code **)(*piVar2 + 4))(piVar2,1,0);
    (**(code **)(*piVar2 + 8))(piVar2,8,0);
    (**(code **)(*piVar2 + 100))(piVar2,0,0);
    (**(code **)(*piVar2 + 0x40))(piVar2,*(undefined4 *)(iVar1 + 0x3c),0);
    pcVar3 = *(code **)(*piVar2 + 0x44);
  }
  else {
    (**(code **)(*piVar2 + 0x5c))(piVar2,1,0);
    (**(code **)(*piVar2 + 0x3c))(piVar2,6,0);
    (**(code **)(*piVar2 + 0xc))(piVar2,0,0);
    (**(code **)(*piVar2 + 4))(piVar2,0,0);
    (**(code **)(*piVar2 + 100))(piVar2,1,0);
    (**(code **)(*piVar2 + 0x68))(piVar2,1,0);
    (**(code **)(*piVar2 + 0x40))(piVar2,*(undefined4 *)(iVar1 + 0x3c),0);
    pcVar3 = *(code **)(*piVar2 + 0x44);
  }
  (*pcVar3)(piVar2,*(undefined4 *)(iVar1 + 0x40),0);
  piStack_cc = piVar2;
  func_0x82761bf0(auStack_d0,0);
  piStack_dc = piVar2;
  func_0x82761d70(auStack_e0);
  piStack_8c = piVar2;
  func_0x827615e0(auStack_90,0,*(undefined4 *)(iVar1 + 0x24));
  piStack_ac = piVar2;
  func_0x82761790(auStack_b0,*(undefined4 *)(iVar1 + 0x28));
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

