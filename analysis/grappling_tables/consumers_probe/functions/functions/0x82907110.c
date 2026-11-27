// rea decompile_all
// name: FUN_82907110
// address: 0x82907110
// body: available
// range: 0x82907110-0x8290720b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82907110(undefined8 param_1,undefined8 param_2,ulonglong param_3)

{
  int iVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  undefined4 local_50 [20];
  
  uVar2 = FUN_82efc908();
  iVar1 = DAT_8344a8ac;
  if ((int)param_3 < 9) {
    local_50[0] = 0;
    local_50[1] = 0x19a9c7ac;
    local_50[2] = 0x19a9c7af;
    local_50[3] = 0x19a9c7ae;
    local_50[4] = 0x19a9c7a9;
    local_50[5] = 0x19a9c7a8;
    local_50[6] = 0x19a9c7a4;
    local_50[7] = 0x18a9c63a;
    local_50[8] = 0x18a9c63e;
    if (DAT_8344a8ac != 0) {
      func_0x82b29b88(DAT_8344a8ac,2);
      func_0x82b29c10(iVar1,0x5e77116f);
      uVar3 = func_0x82b29cb0(iVar1,*(undefined4 *)
                                     ((int)local_50 + (int)((param_3 & 0xffffffff) << 2)),0);
      if ((uVar3 & 0xffffffff) != 0) {
        func_0x827a0a78(uVar2,param_2,uVar3);
        return 1;
      }
    }
  }
  return 0;
}

