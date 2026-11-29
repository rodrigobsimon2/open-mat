// rea decompile_all
// name: FUN_82cd2388
// address: 0x82cd2388
// body: available
// range: 0x82cd2388-0x82cd24e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 737627bb57122d4426fb292faee46e117c34f7c5bf77480ce60d5c042943aa06
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam2/seeds.tsv (sha256 45db74bb7b93003870adca6a570e7227843cabae00259b6685655c588e08da08: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82cd2388(undefined8 param_1,uint param_2,uint param_3)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  ushort *puVar7;
  ulonglong uVar8;
  
  piVar1 = (int *)FUN_82efc90c();
  iVar4 = *piVar1;
  if ((iVar4 != 0) && (uVar2 = piVar1[1], uVar2 != 0)) {
    if (param_3 == 0xffffffff) {
      uVar8 = 0;
      if (uVar2 != 0) {
        iVar3 = 0;
        do {
          if ((((ushort *)(iVar3 + iVar4))[2] != 0) && (param_2 == *(ushort *)(iVar3 + iVar4))) {
            uVar8 = uVar8 + 1;
          }
          iVar3 = iVar3 + 0x14;
          uVar2 = uVar2 - 1;
        } while (uVar2 != 0);
        if ((int)uVar8 != 0) {
          uVar2 = func_0x82ecf7e8(0x15,0);
          uVar6 = 0;
          trapWord(6,uVar8,0);
          iVar3 = 0;
          if (piVar1[1] != 0) {
            iVar4 = *piVar1;
            iVar5 = 0;
            do {
              if ((((ushort *)(iVar5 + iVar4))[2] != 0) && (param_2 == *(ushort *)(iVar5 + iVar4)))
              {
                if (iVar3 == uVar2 - (int)((ulonglong)uVar2 / (uVar8 & 0xffffffff)) * (int)uVar8) {
LAB_82cd247c:
                  return uVar6 * 0x14 + iVar4;
                }
                iVar3 = iVar3 + 1;
              }
              uVar6 = uVar6 + 1;
              iVar5 = iVar5 + 0x14;
              if ((uint)piVar1[1] <= uVar6) {
                return 0;
              }
            } while( true );
          }
        }
      }
    }
    else {
      uVar6 = 0;
      if (uVar2 != 0) {
        iVar3 = 0;
        do {
          puVar7 = (ushort *)(iVar3 + iVar4);
          if (((puVar7[2] != 0) && (param_2 == *puVar7)) && (param_3 == puVar7[1]))
          goto LAB_82cd247c;
          uVar6 = uVar6 + 1;
          iVar3 = iVar3 + 0x14;
        } while (uVar6 < uVar2);
      }
    }
  }
  return 0;
}

