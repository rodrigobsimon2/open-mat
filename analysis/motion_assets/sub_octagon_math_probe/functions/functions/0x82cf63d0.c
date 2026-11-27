// rea decompile_all
// name: FUN_82cf63d0
// address: 0x82cf63d0
// body: available
// range: 0x82cf63d0-0x82cf6c0f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7525d0bfcebf58f46aaa85865c852f9b14a4ad94f245d355c3ab6a18b73a672b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cf6c0c to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_octagon_math_probe/seeds.tsv (sha256 3247db60c20dee5c1f49b8edb8d7b6a98416c8cbb33a8bb76367bea5fde590b1: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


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
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,&DAT_82143e20,1,0);
    DAT_8333ba44 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,&DAT_82143e1c,1,0);
    DAT_8333ba48 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,&DAT_82143e18,1,0);
    DAT_8333baac = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,&DAT_82143e14,1,0);
    DAT_8333ba4c = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,&DAT_82143e10,1,0);
    DAT_8333ba50 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,&DAT_82143e0c,1,0);
    DAT_8333ba54 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,&DAT_82143e08,1,0);
    DAT_8333ba58 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,&DAT_82143e04,1,0);
    DAT_8333ba5c = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,&DAT_82143e00,1,0);
    DAT_8333ba60 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,&DAT_82143dfc,1,0);
    DAT_8333ba64 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143df8,1,0);
    DAT_8333ba68 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143df4,1,0);
    DAT_8333ba6c = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143df0,1,0);
    DAT_8333ba70 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff821354d4,1,0);
    DAT_8333ba74 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dec,1,0);
    DAT_8333ba78 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143de8,1,0);
    DAT_8333ba7c = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143de4,1,0);
    DAT_8333ba80 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143de0,1,0);
    DAT_8333ba84 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143ddc,1,0);
    DAT_8333ba88 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dd8,1,0);
    DAT_8333ba8c = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dd4,1,0);
    DAT_8333ba90 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dd0,1,0);
    DAT_8333ba94 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dcc,1,0);
    DAT_8333ba98 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dc8,1,0);
    DAT_8333ba9c = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dc4,1,0);
    DAT_8333baa0 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,0xffffffff82143dc0,1,0);
    DAT_8333baa4 = (float)dVar2;
    dVar2 = (double)func_0x82edab68(iVar1,4,0x29,&DAT_82143dbc,1,0);
    DAT_8333baa8 = (float)dVar2;
  }
  FUN_82efc920();
  return;
}

