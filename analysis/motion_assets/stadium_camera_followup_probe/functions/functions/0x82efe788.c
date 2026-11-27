// rea decompile_all
// name: FUN_82efe788
// address: 0x82efe788
// body: available
// range: 0x82efe788-0x82efe7ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ec69310e6fa54f0c629d939c01c86740299604b78cb81859b63ddde4379abd2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stadium_camera_followup_probe/seeds.tsv (sha256 753140768fe53c22a967a85b49f947dcbe682fad66fa2a87d325e0698b9c44cb: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82efe788(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined1 auStack_3c [60];
  
  iVar1 = FUN_82efc90c();
  FUN_82efca20(auStack_3c,0,0x1c);
  if (((param_2 & 0xffffffff) != 0) && (iVar1 != 0)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  puVar2 = (undefined4 *)func_0x82f03c60();
  *puVar2 = 0x16;
  FUN_82efe360();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

