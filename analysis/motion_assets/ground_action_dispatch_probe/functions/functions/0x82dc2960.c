// rea decompile_all
// name: FUN_82dc2960
// address: 0x82dc2960
// body: available
// range: 0x82dc2960-0x82dc2b3f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 664c325d7d5728f5b5a884a7f867376f37603bc6075abf63684c8455aaf139b0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_action_dispatch_probe/seeds.tsv (sha256 b3ec1602aa97b661d71d62ed2ebfdee315c9fcc6b7aa8a768681afb6a413310d: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82dc2960(undefined8 param_1,undefined8 param_2,undefined8 param_3,int param_4)

{
  undefined4 *puVar2;
  undefined8 uVar1;
  int iVar3;
  char cVar4;
  int *piVar5;
  undefined1 auStack_80 [128];
  
  puVar2 = (undefined4 *)FUN_82efc904();
  *puVar2 = 0;
  puVar2[4] = 0;
  puVar2[1] = 0;
  puVar2[7] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0xffffffff;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[8] = 8;
  puVar2[9] = 1;
  puVar2[10] = 0;
  puVar2[0xb] = 0xffffffff;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0xffffffff;
  puVar2[0x10] = 0xffffffff;
  puVar2[0x11] = 0xffffffff;
  puVar2[0x12] = 0;
  puVar2[0x13] = 0;
  piVar5 = (int *)param_2;
  uVar1 = (**(code **)(*piVar5 + 0x198))(auStack_80);
  FUN_82efcac0(puVar2,uVar1,0x50);
  if (param_4 == 0) {
    if (((~*(uint *)(*(int *)(piVar5[1] + 0x426c) + 0x1b4) & 0x180000) == 0) &&
       (iVar3 = func_0x82d70fb0(param_3), iVar3 == 1)) {
      *(undefined4 *)(piVar5[1] + 0x319c) = 1;
    }
    uVar1 = func_0x82c8c648(auStack_80,piVar5[1],puVar2);
    FUN_82efcac0(puVar2,uVar1,0x50);
    cVar4 = func_0x82904660(puVar2);
    if (cVar4 != '\0') {
      if (((int)param_3 == 1000) || ((int)param_3 == 0x3f2)) {
        iVar3 = piVar5[1];
        FUN_82efcac0(auStack_80,puVar2,0x50);
        if ((iVar3 != 0) &&
           ((iVar3 = func_0x822c1278(iVar3,auStack_80), iVar3 != 0 &&
            (*(short *)(iVar3 + 8) == 0x206)))) {
          iVar3 = func_0x82ec55c0(param_2);
          iVar3 = *(int *)(iVar3 + 0x664);
          if ((-1 < iVar3) && (iVar3 < 2)) {
            iVar3 = *(int *)((iVar3 + 1) * 4 + DAT_83574a68);
            if (iVar3 != 0) {
              func_0x82bb59f8(iVar3,0x13,0);
            }
          }
        }
      }
      if (piVar5[1] != 0) {
        func_0x82d82848();
      }
      iVar3 = func_0x82ec55c0(param_2);
      if (iVar3 != 0) {
        func_0x82ec55c0(param_2);
        func_0x82d82848();
      }
    }
  }
  return puVar2;
}

