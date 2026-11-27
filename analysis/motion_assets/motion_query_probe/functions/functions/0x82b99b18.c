// rea decompile_all
// name: FUN_82b99b18
// address: 0x82b99b18
// body: available
// range: 0x82b99b18-0x82b99cc3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aab63a7b9ba5a95f68241363faa767dd0eba164c6bb0653ddb9521f5fd2e35f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_query_probe/seeds.tsv (sha256 c63c61d36c683e6376aec40bcf3f5c550e155b5b31f3ad7d8d9c3ebad6bc1c3d: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b99b18(undefined8 param_1,int param_2,undefined8 param_3)

{
  uint uVar1;
  bool bVar2;
  undefined8 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  uint auStack_70 [2];
  ulonglong uStack_68;
  undefined8 uStack_60;
  uint uStack_58;
  undefined4 auStack_50 [20];
  
  uVar3 = FUN_82efc908();
  iVar4 = FUN_82b994e8(uVar3,param_3);
  if ((iVar4 != 0) && (iVar4 = *(int *)(iVar4 + 0x14), iVar4 != 0)) {
    auStack_50[0] = 0xdd;
    uStack_68 = 0xffffffffffffffff;
    uStack_60 = 0xffffffffffffffff;
    auStack_50[1] = 0x20;
    auStack_50[2] = 0x8f;
    uStack_58 = 0xffffffff;
    auStack_50[3] = 0xe7;
    auStack_50[4] = 0x21;
    auStack_50[5] = 0x10;
    auStack_50[6] = 0xf4;
    if (*(int *)(iVar4 + 8) == 1) {
      if (*(char *)(iVar4 + 0x2e) != -1) {
        uStack_68 = (ulonglong)CONCAT14(*(char *)(iVar4 + 0x2e),0xffffffff);
      }
      if ((char)*(undefined4 *)(iVar4 + 0x2c) != -1) {
        uStack_68 = CONCAT44(uStack_68._0_4_,*(undefined4 *)(iVar4 + 0x2c)) & 0xffffffff000000ff;
      }
      if (*(char *)(iVar4 + 0x30) != -1) {
        uStack_60 = (ulonglong)CONCAT14(*(char *)(iVar4 + 0x30),0xffffffff);
      }
      if (*(byte *)(iVar4 + 0x31) != 0xff) {
        uStack_60 = CONCAT44(uStack_60._0_4_,(uint)*(byte *)(iVar4 + 0x31));
      }
      if (*(byte *)(iVar4 + 0x32) != 0xff) {
        uStack_58 = (uint)*(byte *)(iVar4 + 0x32);
      }
      iVar4 = *(int *)(param_2 + 0x24);
      bVar2 = false;
      uStack_7c = *(undefined4 *)(param_2 + 0x28);
      uStack_78 = *(undefined4 *)(param_2 + 0x2c);
      if (iVar4 != 0) {
        iVar6 = 0;
        iStack_80 = iVar4;
        do {
          uVar1 = *(uint *)((int)auStack_70 + iVar6);
          if (((-1 < (int)uVar1) &&
              (iVar5 = func_0x8223a3b8(iVar4,*(undefined4 *)(iVar4 + 8),
                                       *(undefined4 *)((int)auStack_50 + iVar6)), iVar5 != 0)) &&
             (*(ushort *)(iVar5 + 2) != uVar1)) {
            bVar2 = true;
            *(short *)(iVar5 + 2) = (short)uVar1;
          }
          iVar6 = iVar6 + 4;
        } while (iVar6 < 0x1c);
        if (bVar2) {
          func_0x82235d18(&iStack_80);
        }
      }
    }
  }
  return;
}

