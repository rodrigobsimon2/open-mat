// rea decompile_all
// name: FUN_82d61ad0
// address: 0x82d61ad0
// body: available
// range: 0x82d61ad0-0x82d61bcf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82d61ad0(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  int *piVar2;
  undefined1 local_a0 [8];
  ulonglong local_98;
  undefined1 auStack_90 [4];
  int *local_8c;
  undefined1 auStack_70 [4];
  int *local_6c;
  
  iVar1 = FUN_82efc908();
  local_98 = *(ulonglong *)(DAT_833b98b8 + 8);
  piVar2 = (int *)param_2;
  local_6c = piVar2;
  func_0x827619a8(0x3ff0000000000000,auStack_70,0x300,0,*(undefined4 *)(iVar1 + 0xc),0,0,0,
                  (((local_98 & 0xff) << 8 | *(ulonglong *)DAT_833b98b8 >> 0x20 & 0xff) << 8 |
                  *(ulonglong *)DAT_833b98b8 & 0xff) << 8 | local_98 >> 0x20 & 0xff);
  local_8c = piVar2;
  func_0x82761cb0(auStack_90,0);
  func_0x82761e18(local_a0);
  (**(code **)(*piVar2 + 0xc))(param_2,*(undefined4 *)(iVar1 + 0x14),0);
  (**(code **)(*piVar2 + 4))(param_2,*(undefined4 *)(iVar1 + 0x18),0);
  (**(code **)(*piVar2 + 100))(param_2,*(undefined4 *)(iVar1 + 0x1c),0);
  return;
}

