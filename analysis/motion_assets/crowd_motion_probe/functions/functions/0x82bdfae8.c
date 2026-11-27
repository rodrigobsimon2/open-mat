// rea decompile_all
// name: FUN_82bdfae8
// address: 0x82bdfae8
// body: available
// range: 0x82bdfae8-0x82bdfc97 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bdfae8(undefined8 param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  short *psVar6;
  int local_70;
  int local_6c;
  undefined4 local_68;
  int local_64;
  char local_60;
  int local_5c;
  int local_58;
  uint local_54;
  int local_50;
  undefined1 local_4c;
  
  iVar4 = FUN_82efc8fc();
  if (*(int *)(iVar4 + 0x24) != 0) {
    if (*(int *)(iVar4 + 0x5c) == 0) {
      if (param_2 < *(int *)(*(int *)(iVar4 + 0x28) + 0x10)) {
        psVar6 = (short *)(*(int *)(iVar4 + 0x38) + param_2 * 0x10);
      }
      else {
        psVar6 = (short *)0x0;
      }
      sVar3 = *psVar6;
      local_68 = 0;
      local_5c = 0;
      local_64 = 0xffffffff;
      local_6c = 10;
      local_60 = 0xff;
      local_58 = 0;
      local_70 = (int)sVar3;
      local_54 = 0;
      local_50 = 0xffffffff;
      local_4c = 0;
      if (DAT_83574a08 != 0) {
        iVar5 = func_0x82b7b860();
        if ((((iVar5 == 0) && (iVar5 = func_0x82b44ad0(DAT_83574a08), iVar5 == 0)) &&
            (DAT_8344ac7c != 0)) &&
           (((*(int *)(DAT_8344ac7c + 0x34) != 0 &&
             (iVar5 = func_0x82c5b868(*(int *)(DAT_8344ac7c + 0x34),sVar3,0), iVar5 != 0)) &&
            (*(int *)(iVar5 + 0x28) != 0)))) {
          if (*(char *)(psVar6 + 1) == '\0') {
            local_6c = 10;
          }
          else {
            local_6c = *(char *)(psVar6 + 1) + -1;
          }
          local_68 = *(undefined4 *)(psVar6 + 2);
          if (*(byte *)((int)psVar6 + 3) == 0) {
            local_64 = -1;
          }
          else {
            local_64 = *(byte *)((int)psVar6 + 3) - 1;
          }
          local_60 = -1;
          if (*(char *)(psVar6 + 4) != '\0') {
            local_60 = *(char *)(psVar6 + 4);
          }
          bVar1 = *(byte *)((int)psVar6 + 9);
          bVar2 = *(byte *)(psVar6 + 5);
          local_5c = (uint)bVar1 + (-(uint)(bVar1 == 0) - (bVar1 - 1));
          local_58 = (uint)bVar2 - ((bVar2 - 1) + (uint)(bVar2 == 0));
          local_54 = (uint)(*(char *)((int)psVar6 + 0xb) != '\0');
          if (*(byte *)(psVar6 + 6) == 0) {
            local_50 = -1;
          }
          else {
            local_50 = *(byte *)(psVar6 + 6) - 1;
          }
          local_4c = *(undefined1 *)((int)psVar6 + 0xd);
          FUN_82bdf430(iVar4,&local_70);
        }
      }
    }
  }
  return;
}

