// rea decompile_all
// name: FUN_82cf63d0
// address: 0x82cf63d0
// body: available
// range: 0x82cf63d0-0x82cf68bf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82cf63d0(void)

{
  int iVar1;
  double dVar2;
  
  FUN_82efc8d0();
  iVar1 = DAT_83576fd8;
  if (DAT_83576fd8 != 0) {
    dVar2 = (double)func_0x82edab68(DAT_83576fd8,4,0x29,0xffffffff82143e24,0,0);
    DAT_8333b9d0 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143e20,0,0);
    DAT_8333b9d4 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143e1c,0,0);
    DAT_8333b9d8 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143e18,0,0);
    DAT_8333ba3c = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143e14,0,0);
    DAT_8333b9dc = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143e10,0,0);
    DAT_8333b9e0 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143e0c,0,0);
    DAT_8333b9e4 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143e08,0,0);
    DAT_8333b9e8 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143e04,0,0);
    DAT_8333b9ec = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143e00,0,0);
    DAT_8333b9f0 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dfc,0,0);
    DAT_8333b9f4 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143df8,0,0);
    DAT_8333b9f8 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143df4,0,0);
    DAT_8333b9fc = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143df0,0,0);
    DAT_8333ba00 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff821354d4,0,0);
    DAT_8333ba04 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dec,0,0);
    DAT_8333ba08 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143de8,0,0);
    DAT_8333ba0c = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143de4,0,0);
    DAT_8333ba10 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143de0,0,0);
    DAT_8333ba14 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143ddc,0,0);
    DAT_8333ba18 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dd8,0,0);
    DAT_8333ba1c = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dd4,0,0);
    DAT_8333ba20 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dd0,0,0);
    DAT_8333ba24 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dcc,0,0);
    DAT_8333ba28 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dc8,0,0);
    DAT_8333ba2c = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dc4,0,0);
    DAT_8333ba30 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dc0,0,0);
    DAT_8333ba34 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dbc,0,0);
    DAT_8333ba38 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,&DAT_82143e24,1,0);
    DAT_8333ba40 = (float)dVar2;
    func_0x82edab68(iVar1,4,0x29,&DAT_82143e20,1,0);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

