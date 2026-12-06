// rea decompile_all
// name: FUN_82be7ed0
// address: 0x82be7ed0
// body: available
// range: 0x82be7ed0-0x82be81db inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined8 FUN_82be7ed0(void)

{
  uint uVar1;
  int iVar2;
  code *pcVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  code *local_50;
  int iStack_4c;
  undefined4 local_48;
  undefined4 uStack_44;
  int local_40;
  int iStack_3c;
  
  pcVar3 = local_50;
  piVar4 = (int *)FUN_82efc900();
  iVar5 = func_0x82b5dd10();
  if (iVar5 == 0) {
    uVar1 = piVar4[0xf];
    if (uVar1 == 0xffffffff) {
      local_50 = (code *)0x0;
      iStack_4c = 0;
      local_48 = 0;
      uStack_44 = 0xffffffff;
      piVar4[0xb] = 0;
      piVar4[0xc] = 0;
      piVar4[0xd] = -1;
      piVar4[0xe] = -1;
      piVar4[0xf] = -1;
      piVar4[0x10] = 0;
      piVar4[0x12] = (int)pcVar3;
      piVar4[0x16] = 0;
      piVar4[0x17] = 0;
      piVar4[0x13] = 0;
      piVar4[0x14] = 0;
      piVar4[0x15] = -1;
      (**(code **)(*piVar4 + 4))(piVar4);
      uVar1 = piVar4[0xd];
    }
    else if (uVar1 == piVar4[0xe]) {
      (**(code **)(*piVar4 + 8))(piVar4);
      piVar4[0xb] = 0;
      piVar4[0xc] = 0;
      piVar4[0xd] = -1;
      piVar4[0xe] = -1;
      piVar4[0xf] = -1;
      piVar4[0x10] = 0;
      piVar4[0x16] = 0;
      piVar4[0x17] = 0;
      piVar4[0x14] = 0;
      piVar4[0x13] = 0;
      piVar4[0x12] = (int)local_50;
      piVar4[0x15] = -1;
      return 1;
    }
    if ((piVar4[0xd] <= (int)uVar1) && ((int)uVar1 < piVar4[0xe])) {
      lVar7 = (ulonglong)uVar1 - (ulonglong)(uint)piVar4[0xd];
      (**(code **)(*piVar4 + 0x14))(piVar4,lVar7,&local_50);
      piVar4[0xc] = local_40;
      piVar4[0xb] = local_40;
      if (local_40 == 0) {
        iVar5 = 0;
        iVar6 = piVar4[0xe] - piVar4[0xd];
        if ((int)lVar7 < iVar6) {
          iVar2 = 0;
          do {
            if ((iVar5 != 0) && (iVar2 != 0)) {
LAB_82be8140:
              if (((int)lVar7 < iVar6) &&
                 (iVar5 = (**(code **)(*piVar4 + 0x10))(piVar4), iVar5 == 0)) {
                return 0;
              }
              break;
            }
            piVar4[0x10] = 0;
            (*local_50)(iStack_4c + (int)piVar4);
            iVar5 = iStack_3c;
            if ((iStack_3c == 0) || ((piVar4[0x10] != 0 || (piVar4[0xe] <= piVar4[0xf]))))
            goto LAB_82be8140;
            lVar7 = (ulonglong)(uint)piVar4[0xf] - (ulonglong)(uint)piVar4[0xd];
            (**(code **)(*piVar4 + 0x14))(piVar4,lVar7,&local_50);
            iVar2 = local_40;
          } while ((int)lVar7 < iVar6);
        }
        (**(code **)(*piVar4 + 8))(piVar4);
        piVar4[0xb] = 0;
        piVar4[0xc] = 0;
        piVar4[0xd] = -1;
        piVar4[0xe] = -1;
        piVar4[0xf] = -1;
        piVar4[0x10] = 0;
        piVar4[0x16] = 0;
        piVar4[0x17] = 0;
        piVar4[0x14] = 0;
        piVar4[0x12] = (int)pcVar3;
        piVar4[0x15] = -1;
        piVar4[0x13] = 0;
        return 1;
      }
      piVar4[0x10] = 0;
      *(ulonglong *)(piVar4 + 0x12) = CONCAT44(local_50,iStack_4c);
      *(ulonglong *)(piVar4 + 0x14) = CONCAT44(local_48,uStack_44);
      *(ulonglong *)(piVar4 + 0x16) = CONCAT44(local_40,iStack_3c);
      iVar5 = func_0x823696b8(DAT_8335eec4,0xffffffff82b5dd80,piVar4);
      if (iVar5 == 0) {
        piVar4[0xc] = 0;
        piVar4[0xb] = 0;
      }
    }
  }
  return 0;
}

