// rea decompile_all
// name: FUN_82b9a348
// address: 0x82b9a348
// body: available
// range: 0x82b9a348-0x82b9a473 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aab63a7b9ba5a95f68241363faa767dd0eba164c6bb0653ddb9521f5fd2e35f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_query_probe/seeds.tsv (sha256 c63c61d36c683e6376aec40bcf3f5c550e155b5b31f3ad7d8d9c3ebad6bc1c3d: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b9a348(undefined8 param_1,int param_2,int param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  undefined1 auStack_b8 [24];
  undefined8 uStack_a0;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  
  piVar1 = (int *)FUN_82efc8f8();
  iVar2 = piVar1[0x1bb9];
  uStack_98 = 0;
  uStack_94 = 0xffffffff;
  uStack_90 = 0;
  uStack_84 = 0;
  uStack_8c = 0;
  uStack_88 = 0;
  uStack_80 = 8;
  uStack_7c = 1;
  uStack_78 = 0;
  uStack_74 = 0xffffffff;
  uStack_70 = 0;
  uStack_6c = 0;
  uStack_68 = 0;
  uStack_64 = 0xffffffff;
  uStack_60 = 0xffffffff;
  uStack_5c = 0xffffffff;
  uStack_58 = 0;
  uStack_54 = 0;
  FUN_82efcac0(auStack_b8,&uStack_68,0x18);
  iVar2 = func_0x82c26910(iVar2,uStack_a0,CONCAT44(uStack_98,uStack_94),
                          CONCAT44(uStack_90,uStack_8c),CONCAT44(uStack_88,uStack_84),
                          CONCAT44(uStack_80,uStack_7c),CONCAT44(uStack_78,uStack_74),
                          CONCAT44(uStack_70,uStack_6c));
  if (1 < iVar2) {
    iVar2 = (**(code **)(*piVar1 + 0xbc))(piVar1);
    if ((-1 < iVar2) && (iVar2 < 10)) {
      iVar2 = *(int *)((iVar2 + 0x5f) * 4 + DAT_83574a08);
      if (iVar2 != 0) {
        *(undefined4 *)(iVar2 + 0x6680) = 0xffffffff;
        *(undefined4 *)(iVar2 + 0x6684) = 0;
        *(undefined4 *)(iVar2 + 0x6688) = 0;
      }
    }
  }
  piVar1[0x19a0] = param_2;
  piVar1[0x19a1] = param_3;
  piVar1[0x19a2] = param_4;
  return;
}

