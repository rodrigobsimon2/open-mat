// rea decompile_all
// name: FUN_82e745f8
// address: 0x82e745f8
// body: available
// range: 0x82e745f8-0x82e749e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 529f524722dbab06ec36f21c643d05da7dbcbef2cc9c2b2c4bd9883fe7aa10e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_pending_writers_probe/seeds.tsv (sha256 559ba5c3030904fb7ac322df8819dddad5ffa6987ae2acfcf49e7efa7b66c325: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82e745f8(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  uint uVar2;
  bool bVar3;
  int *piVar5;
  undefined8 uVar4;
  int iVar6;
  char cVar9;
  int iVar7;
  int iVar8;
  undefined1 auStack_168 [24];
  undefined1 auStack_150 [8];
  longlong local_148;
  undefined8 local_140;
  undefined8 local_138;
  undefined8 local_130;
  undefined8 local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined8 local_110;
  undefined1 auStack_108 [24];
  undefined4 local_f0;
  int iStack_ec;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined8 local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined1 auStack_b8 [24];
  undefined1 auStack_a0 [4];
  int local_9c;
  
  piVar5 = (int *)FUN_82efc8f8();
  FUN_82efcac0(&local_f0);
  FUN_82efcac0(auStack_a0,(ulonglong)(uint)piVar5[0x1bc5] + 0x330,0x50);
  if (iStack_ec == 3) {
    uVar4 = func_0x82b9c7e8(piVar5,&local_f0);
    iVar6 = func_0x82b97330(piVar5,uVar4);
  }
  else {
    uVar4 = func_0x82b994e8();
    iVar6 = func_0x82b99578(piVar5,uVar4);
  }
  if (local_9c == 3) {
    uVar4 = func_0x82b9c7e8(piVar5,auStack_a0);
    uVar4 = func_0x82b97330(piVar5,uVar4);
  }
  else {
    uVar4 = func_0x82b994e8();
    uVar4 = func_0x82b99578(piVar5,uVar4);
  }
  func_0x82b9cb50(auStack_150,piVar5,&local_f0,0,0);
  bVar3 = false;
  cVar9 = func_0x82904660(piVar5 + 0x1968);
  if (cVar9 != '\0') {
    FUN_82efcac0(param_2,piVar5 + 0x1968,0x50);
    piVar5[0x1969] = 0;
    piVar5[0x196b] = -1;
    iVar6 = func_0x822c1278(piVar5,param_2);
    if ((iVar6 != 0) && (*(short *)(iVar6 + 8) == 0x21)) {
      bVar3 = true;
    }
    goto LAB_82e74990;
  }
  if (0.0 < (float)piVar5[0x1094]) {
    local_148 = (longlong)piVar5[0x1096];
    if ((float)local_148 <= (float)piVar5[0x1094]) {
      FUN_82efcac0(param_2,piVar5 + 0x184c,0x50);
      goto LAB_82e74990;
    }
  }
  iVar8 = piVar5[0x14b1];
  if (iVar8 != 0) {
    iVar7 = func_0x82b6dfa8(iVar6);
    if ((iVar7 != 0) && (*(int *)(piVar5[0x1bb9] + 0x570) != 0)) {
      func_0x82dbf188(&local_140,piVar5[0x154a],0);
      cVar9 = func_0x82904660(&local_140);
      if (cVar9 != '\0') {
        FUN_82efcac0(param_2,&local_140,0x50);
        piVar5[0xe53] = 1;
      }
      goto LAB_82e74990;
    }
    if (iVar8 != 0) {
      iVar7 = func_0x82b6dfa8(uVar4);
      if ((iVar7 != 0) && (*(int *)(piVar5[0x1bc5] + 0x570) != 0)) {
        func_0x82dbf188(&local_140,piVar5[0x154a],1);
        piVar5[0x14b1] = 0;
        piVar5[0xe53] = 1;
        goto LAB_82e74990;
      }
      if ((iVar8 != 0) && ((iVar8 = func_0x82c1e830(auStack_150), iVar8 == 0 && (iVar6 != 0)))) {
        sVar1 = *(short *)(iVar6 + 4);
        if (sVar1 == 4) {
LAB_82e74864:
          if (*(short *)(iVar6 + 8) != 0x16) {
LAB_82e74870:
            if (*(int *)(piVar5[0x1bb9] + 0xb64) == 0) {
              FUN_82efcac0(auStack_a0,piVar5 + 0x184c,0x50);
              cVar9 = func_0x82904660(auStack_a0);
              if (cVar9 != '\0') {
                FUN_82efcac0(param_2,auStack_a0,0x50);
              }
              goto LAB_82e74990;
            }
          }
        }
        else if ((sVar1 == 0x195) || (*(short *)(iVar6 + 8) == 0x203)) {
          if (sVar1 == 4) goto LAB_82e74864;
          goto LAB_82e74870;
        }
      }
    }
  }
  if (*(int *)(piVar5[0x1bb9] + 0x4d4) != 0) {
    func_0x82dbef18(&local_140,piVar5[0x154a],*(int *)(piVar5[0x1bb9] + 0x4d4));
    cVar9 = func_0x82904660(&local_140);
    if (cVar9 != '\0') {
      FUN_82efcac0(param_2,&local_140,0x50);
      uVar2 = piVar5[0x1bb9];
      FUN_82efcac0(auStack_168,auStack_108,0x18);
      cVar9 = func_0x82b7be60((ulonglong)uVar2 + 0x330,local_140,local_138,local_130,local_128,
                              local_120,local_118,local_110);
      if (cVar9 != '\0') {
        func_0x8223dc70((ulonglong)uVar2);
        iVar6 = (**(code **)(*piVar5 + 0xbc))(piVar5);
        if ((iVar6 < 0) || (9 < iVar6)) {
          iVar6 = 0;
        }
        else {
          iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
        }
        func_0x8223dc70(*(undefined4 *)(iVar6 + 0x6ee4));
      }
    }
  }
LAB_82e74990:
  FUN_82efcac0(auStack_168,auStack_b8,0x18);
  cVar9 = func_0x82b7be60(param_2,CONCAT44(local_f0,iStack_ec),local_e8,local_e0,local_d8,local_d0,
                          local_c8,local_c0);
  if ((cVar9 != '\0') || (uVar4 = 0, bVar3)) {
    uVar4 = 1;
  }
  return uVar4;
}

