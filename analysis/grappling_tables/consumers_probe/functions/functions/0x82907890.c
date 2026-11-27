// rea decompile_all
// name: FUN_82907890
// address: 0x82907890
// body: available
// range: 0x82907890-0x8290799f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82907890(undefined8 param_1,undefined8 param_2,undefined8 param_3,longlong param_4)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined1 auStack_b0 [176];
  
  iVar1 = FUN_82efc908();
  FUN_82efcac0(iVar1,param_3,param_2);
  uVar3 = 0;
  *(undefined1 *)(iVar1 + 4) = 0;
  if ((DAT_83574928 == 8) || (iVar4 = DAT_83574a08, DAT_83574928 == 9)) {
    iVar4 = 0;
  }
  iVar5 = (int)param_4;
  if ((iVar5 < 0) || (9 < iVar5)) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = *(int **)((int)((param_4 + 0x5fU & 0xffffffff) << 2) + iVar4);
  }
  if (piVar2 == (int *)0x0) {
    func_0x827a0878(auStack_b0,0x80,0xffffffff820f9fdc,param_4,
                    *(int *)(&DAT_83541fe0 + iVar5 * 0x50e8) / 100);
  }
  else if (piVar2[0x3de] == 0) {
    uVar3 = (uint)(piVar2[0x3dc] == 1);
  }
  else {
    uVar3 = (**(code **)(*piVar2 + 0x180))();
  }
  if ((*(char *)param_3 == 'A') && (uVar3 != 0)) {
    *(undefined1 *)(iVar1 + 3) = 0x32;
  }
  return;
}

