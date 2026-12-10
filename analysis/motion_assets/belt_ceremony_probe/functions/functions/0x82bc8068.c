// rea decompile_all
// name: FUN_82bc8068
// address: 0x82bc8068
// body: available
// range: 0x82bc8068-0x82bc89bf inclusive
// range: 0x82bc8aa0-0x82bc8bb3 inclusive
// range: 0x82bc8c78-0x82bc8cbb inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2ccd0fd19ba23515b96764295a833cdf4d06fa2b18313812175df08ee803f29e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony_probe/seeds.tsv (sha256 deba3ed3c2dbfb4da001c7df174b4fd8d4d31873044c3b997cb89273927cf519: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x82bc88fc) */
/* WARNING: Removing unreachable block (ram,0x82bc8aa8) */
/* WARNING: Removing unreachable block (ram,0x82bc8b40) */
/* WARNING: Removing unreachable block (ram,0x82bc8b38) */
/* WARNING: Removing unreachable block (ram,0x82bc8b50) */

void FUN_82bc8068(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7,int param_8)

{
  bool bVar1;
  uint uVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  undefined2 uVar9;
  int extraout_r4;
  char *pcVar10;
  undefined1 *puVar11;
  int iVar12;
  int *unaff_r13;
  uint uVar13;
  undefined **ppuVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  double extraout_f1;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs58 [16];
  undefined1 local_ea0 [4];
  uint local_e9c;
  undefined **local_e98;
  int local_e94;
  int local_e90;
  uint local_e8c;
  int local_e88;
  undefined1 *local_e70;
  undefined **local_e6c;
  undefined **local_e68;
  uint local_e64;
  undefined *local_e40;
  undefined1 local_e3c;
  undefined1 auStack_e10 [96];
  undefined1 auStack_db0 [32];
  undefined *local_d90;
  undefined1 local_d8c [268];
  undefined *local_c80;
  undefined1 local_c7c [268];
  undefined **local_b70;
  undefined1 local_b6c;
  undefined **local_a60;
  undefined1 local_a5c;
  undefined **local_840;
  undefined1 local_83c [268];
  undefined1 auStack_730 [96];
  undefined **local_6d0;
  undefined1 local_6cc;
  undefined **local_3a0;
  undefined1 local_39c;
  undefined1 auStack_290 [224];
  undefined **local_1b0 [66];
  
  puVar3 = (undefined4 *)FUN_82efc8d0();
  puVar3[7] = 0;
  puVar3[8] = 0;
  iVar12 = *unaff_r13;
  puVar3[9] = 0x80000000;
  puVar3[10] = 0;
  puVar3[0x11] = 0;
  puVar3[0x12] = 0;
  puVar3[0x13] = 0x80000000;
  puVar3[0x14] = 0;
  puVar3[0x15] = 0;
  puVar3[0x16] = 0x80000000;
  puVar3[0x17] = 0;
  puVar3[0x18] = 0;
  puVar3[0x19] = 0x80000000;
  puVar3[3] = (float)extraout_f1;
  puVar3[4] = param_7;
  puVar3[0x1b] = 0;
  puVar3[0x1c] = 0;
  puVar3[1] = param_3;
  puVar3[2] = param_4;
  local_e9c = 0;
  piVar4 = *(int **)(*(int *)(iVar12 + 8) + 0x2c);
  puVar5 = (undefined4 *)(**(code **)(*piVar4 + 4))(piVar4,0x14);
  *(undefined2 *)(puVar5 + 1) = 0x14;
  *puVar5 = &DAT_8206dd58;
  *(undefined2 *)((int)puVar5 + 6) = 1;
  puVar5[2] = 0;
  puVar5[3] = 0;
  puVar5[4] = 0x80000000;
  *puVar3 = puVar5;
  func_0x824b6130(auStack_db0,puVar3[1],puVar3[2],2);
  uVar6 = (**(code **)(*(int *)*puVar3 + 0x24))((int *)*puVar3,auStack_db0);
  uVar7 = func_0x824b6360(&DAT_833b7950);
  iVar12 = func_0x824eb2d8(uVar6,uVar7,0);
  local_e90 = iVar12;
  func_0x824b61c0(auStack_db0);
  puVar3[0xe] = extraout_r4;
  puVar3[0xb] = param_5;
  puVar3[0xf] = 0;
  puVar3[0x10] = 0;
  puVar3[0x1a] = 0;
  puVar3[5] = 0;
  puVar3[6] = 0;
  puVar3[0xc] = 1;
  puVar3[0xd] = 1;
  if (iVar12 == 0) {
    halt_baddata();
  }
  uVar13 = *(uint *)(iVar12 + 0xc);
  uVar18 = -uVar13 & 0xfffffff0;
  local_e64 = uVar13;
  FUN_82efe0e4();
  iVar15 = 0;
  iVar16 = 0;
  *(BADSPACEBASE **)(&stack0xfffff110 + uVar18) = register0x00000004;
  puVar11 = local_ea0 + uVar18;
  local_e70 = puVar11;
  FUN_82efca20(puVar11,0,uVar13);
  local_e3c = 0;
  local_e88 = 1;
  ppuVar14 = &PTR_FUN_820012a0;
  local_e40 = &DAT_820012b4;
  local_e98 = &PTR_FUN_820012a0;
  if (extraout_r4 == 0) {
    pcVar10 = "trunks";
  }
  else if (extraout_r4 == 2) {
    pcVar10 = "shirt";
  }
  else {
    if (extraout_r4 != 3) {
      local_e88 = 0;
      puVar3[0xf] = uVar13;
      goto LAB_82bc834c;
    }
    pcVar10 = "hair";
  }
  func_0x827a3098(&local_e40,pcVar10);
  uVar18 = 0;
  if (uVar13 != 0) {
    iVar17 = 0;
    do {
      local_a60 = (undefined **)&DAT_82003d9c;
      local_b70 = (undefined **)&DAT_82003d9c;
      local_a5c = 0;
      local_b6c = 0;
      func_0x827a3098(&local_b70,*(uint *)(*(int *)(iVar17 + *(int *)(iVar12 + 8)) + 8) & 0xfffffffe
                     );
      func_0x82bc6be8(puVar3,&local_a60,&local_b70);
      local_6d0 = (undefined **)&DAT_82003d9c;
      local_6cc = 0;
      func_0x827a3628(&local_6d0,&local_e40);
      iVar8 = func_0x82bc6c80(puVar3,&local_b70,&local_6d0);
      local_6d0 = &PTR_FUN_820012a0;
      if (iVar8 != 0) {
        puVar3[0xf] = puVar3[0xf] + 1;
        iVar8 = func_0x827a2bf8(&local_a60,"Bip R ");
        if (iVar8 == 0) {
          iVar15 = iVar15 + 1;
          puVar11[uVar18] = 1;
        }
        else {
          iVar8 = func_0x827a2bf8(&local_a60,"Bip L ");
          if (iVar8 == 0) {
            iVar16 = iVar16 + 1;
            puVar11[uVar18] = 2;
          }
        }
      }
      uVar18 = uVar18 + 1;
      local_a60 = &PTR_FUN_820012a0;
      local_b70 = &PTR_FUN_820012a0;
      iVar17 = iVar17 + 4;
    } while (uVar18 < uVar13);
  }
  puVar3[0xf] = (puVar3[0xf] - iVar15) + iVar16;
LAB_82bc834c:
  uVar18 = puVar3[0xf];
  if (0 < (int)uVar18) {
    iVar12 = uVar18 << 2;
    if (0x3fffffff < uVar18) {
      iVar12 = -1;
    }
    iVar15 = func_0x8279d3b0();
    if (iVar15 == 0) {
      uVar6 = func_0x8279dd90(iVar12 + 0xfU >> 4,2);
    }
    else {
      uVar6 = func_0x8279cf88(iVar12);
    }
    puVar3[0x10] = uVar6;
    iVar12 = puVar3[0xf];
    if ((int)(puVar3[0x13] & 0x3fffffff) < iVar12) {
      iVar15 = (puVar3[0x13] & 0x3fffffff) << 1;
      if (iVar15 <= iVar12) {
        iVar15 = iVar12;
      }
      func_0x824b39d0(&PTR_DAT_8327bccc,puVar3 + 0x11,iVar15,0x40);
    }
    puVar3[0x12] = iVar12;
    iVar12 = puVar3[0xf];
    if ((int)(puVar3[0x16] & 0x3fffffff) < iVar12) {
      iVar15 = (puVar3[0x16] & 0x3fffffff) << 1;
      if (iVar15 <= iVar12) {
        iVar15 = iVar12;
      }
      func_0x824b39d0(&PTR_DAT_8327bccc,puVar3 + 0x14,iVar15,0x40);
    }
    puVar3[0x15] = iVar12;
    iVar12 = puVar3[0xf];
    if ((int)(puVar3[0x19] & 0x3fffffff) < iVar12) {
      iVar15 = (puVar3[0x19] & 0x3fffffff) << 1;
      if (iVar15 <= iVar12) {
        iVar15 = iVar12;
      }
      func_0x824b39d0(&PTR_DAT_8327bccc,puVar3 + 0x17,iVar15,0x40);
    }
    puVar3[0x18] = iVar12;
    iVar12 = puVar3[0xf] << 1;
    if (0x7fffffff < (uint)puVar3[0xf]) {
      iVar12 = -1;
    }
    iVar15 = func_0x8279d3b0();
    if (iVar15 == 0) {
      uVar6 = func_0x8279dd90(iVar12 + 0xfU >> 4,2);
    }
    else {
      uVar6 = func_0x8279cf88(iVar12);
    }
    puVar3[0x1a] = uVar6;
    iVar12 = puVar3[0xf] << 4;
    if (0xfffffff < (uint)puVar3[0xf]) {
      iVar12 = -1;
    }
    iVar15 = func_0x8279d3b0();
    if (iVar15 == 0) {
      uVar6 = func_0x8279dd90(iVar12 + 0xfU >> 4,2);
    }
    else {
      uVar6 = func_0x8279cf88(iVar12);
    }
    puVar3[5] = uVar6;
    iVar12 = puVar3[0xf] << 6;
    if (0x3ffffff < (uint)puVar3[0xf]) {
      iVar12 = -1;
    }
    iVar15 = func_0x8279d3b0();
    if (iVar15 == 0) {
      uVar6 = func_0x8279dd90(iVar12 + 0xfU >> 4,2);
    }
    else {
      uVar6 = func_0x8279cf88(iVar12);
    }
    puVar3[6] = uVar6;
    if (param_8 == 0) {
      puVar3[0x1b] = 0;
      puVar3[0x1c] = 0;
    }
    else {
      iVar12 = puVar3[0xf] << 2;
      if (0x3fffffff < (uint)puVar3[0xf]) {
        iVar12 = -1;
      }
      uVar6 = func_0x827a9df0(iVar12);
      puVar3[0x1c] = uVar6;
      iVar12 = puVar3[0xf] << 4;
      if (0xfffffff < (uint)puVar3[0xf]) {
        iVar12 = -1;
      }
      uVar6 = func_0x827a9df0(iVar12);
      puVar3[0x1b] = uVar6;
      iVar12 = 0;
      if (0 < (int)puVar3[0xf]) {
        iVar15 = 0;
        iVar16 = 0;
        do {
          iVar12 = iVar12 + 1;
          puVar5 = (undefined4 *)(iVar16 + puVar3[0x1b]);
          iVar16 = iVar16 + 0x10;
          *puVar5 = 0;
          puVar5[3] = 0x3f800000;
          puVar5[1] = 0;
          puVar5[2] = 0;
          *(undefined4 *)(iVar15 + puVar3[0x1c]) = 0x3f800000;
          iVar15 = iVar15 + 4;
        } while (iVar12 < (int)puVar3[0xf]);
      }
      iVar12 = *(int *)(param_8 + 0xe8);
      local_ea0[0] = *(undefined1 *)(iVar12 + 0x172);
      local_ea0[1] = *(undefined1 *)(iVar12 + 0x173);
      local_ea0[2] = *(undefined1 *)(iVar12 + 0x174);
      local_ea0[3] = *(undefined1 *)(iVar12 + 0x175);
      if (puVar3[0xe] == 0) {
        iVar12 = func_0x827e3210(param_8);
        if (iVar12 != 0) {
          func_0x827ebfd0(local_ea0,iVar12,auStack_730);
        }
      }
      else if ((puVar3[0xe] == 2) && (iVar12 = func_0x827e3218(param_8), iVar12 != 0)) {
        func_0x827ec500(local_ea0,iVar12,auStack_290);
      }
    }
    local_e8c = 0;
    if (uVar13 != 0) {
      local_e94 = 0;
      local_e68 = &PTR_s_Bip_Pelvis_833224e4;
      local_e6c = &PTR_s_Bip_L_ThighTwis_833224cc;
      uVar18 = local_e9c;
      do {
        uVar2 = local_e8c;
        iVar12 = local_e94;
        local_d90 = &DAT_82003d9c;
        local_c80 = &DAT_82003d9c;
        local_c7c[0] = 0;
        local_d8c[0] = 0;
        func_0x827a3098(&local_c80,
                        *(uint *)(*(int *)(local_e94 + *(int *)(local_e90 + 8)) + 8) & 0xfffffffe);
        func_0x827a3628(&local_d90,&local_c80);
        FUN_82efcf48(local_d8c,local_c7c,0x100);
        iVar15 = func_0x827a2b80(&local_d90,0x3a);
        if (-1 < iVar15) {
          func_0x827a3940(local_1b0,&local_d90,iVar15);
          uVar6 = func_0x82822f48();
          local_840 = (undefined **)&DAT_82003d9c;
          local_83c[0] = 0;
          func_0x827a3098(&local_840,uVar6);
          local_1b0[0] = ppuVar14;
          func_0x827a3628(&local_d90,&local_840);
          FUN_82efcf48(local_d8c,local_83c,0x100);
          local_840 = ppuVar14;
        }
        if (local_e88 == 0) {
LAB_82bc87ec:
          bVar1 = false;
        }
        else {
          local_3a0 = (undefined **)&DAT_82003d9c;
          local_39c = 0;
          func_0x827a3628(&local_3a0,&local_e40);
          uVar18 = uVar18 | 1;
          local_e9c = uVar18;
          iVar15 = func_0x82bc6c80(puVar3,&local_c80,&local_3a0);
          bVar1 = true;
          if (iVar15 != 0) goto LAB_82bc87ec;
        }
        if ((uVar18 & 1) != 0) {
          uVar18 = uVar18 & 0xfffffffe;
          local_e9c = uVar18;
          local_3a0 = ppuVar14;
        }
        if (((!bVar1) &&
            (uVar13 = local_e64, ppuVar14 = local_e98, uVar18 = local_e9c,
            local_e70[uVar2] != '\x01')) && ((local_e70[uVar2] == '\x02') != 0xffffffff)) {
          *(undefined4 *)puVar3[0x10] = *(undefined4 *)(iVar12 + *(int *)(local_e90 + 8));
          uVar6 = func_0x82822f48(&local_d90);
          func_0x8279ff18(auStack_e10,0x10,uVar6,0xf);
          uVar7 = puVar3[0xb];
          uVar6 = func_0x82754e18(auStack_e10);
          uVar9 = func_0x82754e90(uVar7,uVar6);
          *(undefined2 *)puVar3[0x1a] = uVar9;
          if (param_8 != 0) {
            if (puVar3[0xe] == 0) {
              puVar11 = auStack_730;
              uVar6 = 6;
              ppuVar14 = local_e6c;
            }
            else {
              if (puVar3[0xe] != 2) goto LAB_82bc88f4;
              puVar11 = auStack_290;
              uVar6 = 0xe;
              ppuVar14 = local_e68;
            }
            func_0x82bc6890(puVar3,0,uVar6,ppuVar14,puVar11);
          }
LAB_82bc88f4:
          if (param_8 == 0) {
            func_0x82bc6950(extraout_f1,*(undefined4 *)puVar3[0x10]);
          }
          if (*(short *)puVar3[0x1a] == -1) {
            (**(code **)(*(int *)puVar3[0xb] + 8))((int *)puVar3[0xb],(int)*(short *)puVar3[0x1a]);
            altv207_13(in_vs32,in_vs35);
            altv207_13(in_vs35,in_vs56);
            altv207_13(in_vs39,in_vs57);
            altv207_13(in_vs39,in_vs58);
                    /* WARNING: Bad instruction - Truncating control flow here */
            halt_baddata();
          }
          altv207_13(in_vs32,in_vs39);
          altv207_13(in_vs42,in_vs41);
                    /* WARNING: Bad instruction - Truncating control flow here */
          halt_baddata();
        }
        local_e8c = uVar2 + 1;
        local_e94 = iVar12 + 4;
      } while (local_e8c < uVar13);
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

