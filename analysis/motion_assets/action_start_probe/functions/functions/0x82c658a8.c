// rea decompile_all
// name: FUN_82c658a8
// address: 0x82c658a8
// body: available
// range: 0x82c658a8-0x82c65baf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f9e449f45f1bf6a48c896e9ee782add0d5696af803c63becbc2ebd0dff84b838
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_start_probe/seeds.tsv (sha256 65ec5b98343352bc572fae4db2d2628c8aa18f1605fb9a2fc734f5bf25241171: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c658a8(void)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  char cVar4;
  double dVar5;
  undefined1 auStack_108 [24];
  undefined4 local_f0;
  undefined4 uStack_ec;
  undefined4 local_e8;
  undefined4 uStack_e4;
  undefined4 local_e0;
  undefined4 uStack_dc;
  undefined4 local_d8;
  undefined4 uStack_d4;
  undefined4 local_d0;
  undefined4 uStack_cc;
  undefined4 local_c8;
  undefined4 uStack_c4;
  undefined4 local_c0;
  undefined4 uStack_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  float local_90;
  undefined4 local_8c;
  undefined4 local_88;
  float local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  
  piVar2 = (int *)FUN_82efc8fc();
  if (piVar2[0x1b0e] != 0) {
    func_0x82c5f870(piVar2,0x92,0,0,1);
    iVar3 = (**(code **)(*piVar2 + 0xbc))(piVar2);
    if (((-1 < iVar3) && (iVar3 < 10)) &&
       (iVar3 = *(int *)((iVar3 + 0x5f) * 4 + DAT_83574a08), iVar3 != 0)) {
      func_0x82c5f870(iVar3,0x92,0,0,1);
    }
    local_f0 = 0;
    uStack_ec = 0;
    dVar5 = 0.0;
    local_e8 = 0;
    local_e0 = 0;
    uStack_e4 = 0xffffffff;
    uStack_d4 = 0;
    uStack_dc = 0;
    local_d8 = 0;
    local_d0 = 8;
    uStack_cc = 1;
    local_c8 = 0;
    uStack_c4 = 0xffffffff;
    local_c0 = 0;
    uStack_bc = 0;
    local_b8 = 0;
    local_b4 = 0xffffffff;
    local_b0 = 0xffffffff;
    local_ac = 0xffffffff;
    local_a8 = 0;
    local_a4 = 0;
    iVar3 = func_0x82c642a8(piVar2,&local_f0,0);
    if (((((iVar3 != 0) || (piVar2[0x1b18] == -1)) ||
         ((iVar3 = piVar2[0x1b1d], iVar3 < 0 ||
          ((9 < iVar3 || (iVar3 = *(int *)((iVar3 + 0x5f) * 4 + DAT_83574a08), iVar3 == 0)))))) ||
        (iVar3 = func_0x82c642a8(iVar3,&local_f0,0), iVar3 != 0)) &&
       ((cVar4 = func_0x82904660(&local_f0), cVar4 != '\0' &&
        (iVar3 = func_0x82c5f948(piVar2,&local_f0,1), iVar3 != 0)))) {
      piVar2[0x1b30] = 1;
      if (piVar2[0x1b0e] != 0) {
        iVar3 = func_0x822c1278(piVar2,(ulonglong)(uint)piVar2[0x1bb9] + 0x330);
        bVar1 = false;
        if (((iVar3 != 0) && (*(short *)(iVar3 + 6) == 0x265)) &&
           ((*(short *)(iVar3 + 10) == 0x25e || (*(short *)(iVar3 + 10) == 0x26e)))) {
          bVar1 = true;
        }
        iVar3 = piVar2[0x1bb9];
        if (*(int *)(iVar3 + 0x4dc) == 0) {
          FUN_82efcac0(auStack_108,&local_b8,0x18);
          iVar3 = func_0x82c26910(iVar3,CONCAT44(local_f0,uStack_ec),CONCAT44(local_e8,uStack_e4),
                                  CONCAT44(local_e0,uStack_dc),CONCAT44(local_d8,uStack_d4),
                                  CONCAT44(local_d0,uStack_cc),CONCAT44(local_c8,uStack_c4),
                                  CONCAT44(local_c0,uStack_bc));
          if ((iVar3 < 2) && (bVar1)) {
            local_90 = (float)dVar5;
            local_a0 = 0;
            local_84 = (float)dVar5;
            local_9c = 0;
            local_98 = 0;
            local_94 = 0xffffffff;
            local_8c = 0;
            local_88 = 0;
            local_80 = 8;
            local_7c = 1;
            local_78 = 0;
            local_74 = 0xffffffff;
            local_70 = 0;
            local_6c = 0;
            local_68 = 0;
            local_64 = 0xffffffff;
            local_60 = 0xffffffff;
            local_5c = 0xffffffff;
            local_58 = 0;
            local_54 = 0;
            func_0x82c64728(piVar2,2,&local_a0);
            if ((piVar2[0x1077] < 0) || (piVar2[0x1077] == 0)) {
              iVar3 = (**(code **)(*piVar2 + 0x17c))(piVar2);
              if (iVar3 == 0) {
                return 1;
              }
            }
            else {
              iVar3 = (**(code **)(*piVar2 + 0x17c))(piVar2);
              if (iVar3 != 0) {
                return 1;
              }
            }
            *(undefined4 *)(piVar2[0x1bb9] + 0x56c) = 1;
          }
        }
      }
      return 1;
    }
  }
  return 0;
}

