// rea decompile_all
// name: FUN_82efb798
// address: 0x82efb798
// body: available
// range: 0x82efb798-0x82efbbd7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 350d335f7103ffbedf14e6f3a6cfde9f96c65a21e992c809163c95f5696500be
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82efb994 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/grappling_cmd_probe/seeds.tsv (sha256 346865396e7ea6990ca2cfa40ae1ccf75a129a84f63a3c389f5bf9892a8c36c0: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82efb798(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,longlong param_6)

{
  bool bVar1;
  char cVar2;
  short sVar3;
  int iVar4;
  short *psVar5;
  uint *puVar6;
  int iVar7;
  char cVar8;
  char cVar9;
  char cVar10;
  char cVar11;
  char cVar12;
  uint *puVar13;
  int *piVar14;
  uint *puVar15;
  uint uVar16;
  char *pcVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  uint uVar20;
  uint uVar21;
  ulonglong uVar22;
  ulonglong uVar23;
  longlong lVar24;
  int local_c0 [4];
  char local_b0;
  char local_af;
  char local_ae;
  char local_ad;
  char local_ac;
  uint local_a0;
  uint local_98;
  
  puVar13 = (uint *)FUN_82efc8d4();
  local_a0 = 0;
  local_98 = 0;
  uVar21 = 0xffffffff;
  piVar14 = (int *)func_0x82b9c7e8(param_5,param_3);
  if (piVar14 != (int *)0x0) {
    if (piVar14[2] == 1) {
      uVar21 = piVar14[0x21];
    }
    else {
      if (piVar14[2] != 2) goto LAB_82efb80c;
      uVar21 = piVar14[0x16];
    }
    uVar21 = uVar21 & 0x3f;
  }
LAB_82efb80c:
  local_c0[0] = 0;
  pcVar17 = &local_b0;
  local_b0 = '\0';
  lVar24 = 9;
  do {
    pcVar17 = pcVar17 + 1;
    *pcVar17 = '\0';
    lVar24 = lVar24 + -1;
  } while (lVar24 != 0);
  func_0x82b9cb50(local_c0 + 1,param_5,param_3,local_c0,0);
  func_0x82b97ad0(local_c0 + 1,&local_b0);
  cVar12 = local_ac;
  cVar11 = local_ad;
  cVar10 = local_ae;
  cVar9 = local_af;
  cVar8 = local_b0;
  iVar7 = local_c0[0];
  uVar18 = param_6 + 4;
  uVar19 = ((longlong)*(short *)param_6 + ((longlong)*(short *)param_6 & 0x7fffffffU) * 2 &
           0x1fffffff) * 8 + uVar18;
  uVar22 = uVar18;
  if ((uVar18 & 0xffffffff) == (uVar19 & 0xffffffff)) {
LAB_82efb974:
    uVar21 = 0;
    uVar16 = local_a0;
    uVar20 = local_98;
LAB_82efb980:
    puVar13[2] = uVar20;
    puVar13[1] = uVar21;
    *puVar13 = uVar16;
    FUN_82efc924(puVar13);
    return;
  }
LAB_82efb894:
  iVar4 = (int)uVar22;
  cVar2 = *(char *)(iVar4 + 0x15);
  if (cVar2 == '\x01') {
    bVar1 = *(uint *)(iVar4 + 0x10) == uVar21;
LAB_82efb954:
    if ((bVar1) && (*(char *)(iVar4 + 0x14) == iVar7)) {
      if ((uVar22 & 0xffffffff) == (uVar19 & 0xffffffff)) goto LAB_82efb974;
      uVar21 = 0xffffffff;
      puVar15 = (uint *)func_0x82b9c7e8(param_5,param_4);
      if (puVar15 != (uint *)0x0) {
        if (puVar15[2] == 1) {
          uVar21 = puVar15[0x21];
        }
        else {
          if (puVar15[2] != 2) goto LAB_82efb9e0;
          uVar21 = puVar15[0x16];
        }
        uVar21 = uVar21 & 0x3f;
      }
LAB_82efb9e0:
      local_c0[2] = 0;
      pcVar17 = &local_b0;
      local_b0 = '\0';
      lVar24 = 9;
      do {
        pcVar17 = pcVar17 + 1;
        *pcVar17 = '\0';
        lVar24 = lVar24 + -1;
      } while (lVar24 != 0);
      func_0x82b9cb50(local_c0 + 1,param_5,param_4,local_c0 + 2,0);
      func_0x82b97ad0(local_c0 + 1,&local_b0);
      cVar12 = local_ac;
      cVar11 = local_ad;
      cVar10 = local_ae;
      cVar9 = local_af;
      cVar8 = local_b0;
      iVar7 = local_c0[2];
      uVar20 = 0;
      do {
        psVar5 = (short *)uVar22;
        uVar23 = ((longlong)psVar5[2] + ((longlong)psVar5[2] & 0x7fffffffU) * 2 & 0x3fffffff) * 4 +
                 uVar19 + 4;
        uVar22 = ((longlong)psVar5[3] + ((longlong)psVar5[3] & 0x7fffffffU) * 2 & 0x3fffffff) * 4 +
                 uVar23;
        if ((uVar23 & 0xffffffff) != (uVar22 & 0xffffffff)) {
          do {
            puVar6 = (uint *)uVar23;
            cVar2 = *(char *)((int)puVar6 + 5);
            if (cVar2 == '\x01') {
              bVar1 = *puVar6 == uVar21;
LAB_82efbb38:
              if ((bVar1) && (*(char *)(puVar6 + 1) == iVar7)) {
                uVar16 = *puVar6;
                uVar21 = puVar6[1];
                uVar20 = puVar6[2];
                goto LAB_82efb980;
              }
            }
            else if (cVar2 == '\x02') {
              if (puVar15 != (uint *)0x0) {
                bVar1 = *puVar6 == *puVar15;
                goto LAB_82efbb38;
              }
            }
            else if (cVar2 == '\x03') {
              local_c0[1] = 0;
              func_0x82c5de10(local_c0 + 1,*puVar6);
              func_0x82b97ad0(local_c0 + 1,&local_b0);
              if (((local_b0 == cVar8) && (local_af == cVar9)) &&
                 ((local_ae == cVar10 && (local_ad == cVar11)))) {
                bVar1 = local_ac == cVar12;
                goto LAB_82efbb38;
              }
            }
            uVar23 = uVar23 + 0xc;
          } while ((uVar23 & 0xffffffff) != (uVar22 & 0xffffffff));
        }
        sVar3 = psVar5[4];
        if (((sVar3 < 0) || (*psVar5 == sVar3)) ||
           (uVar20 = uVar20 + 1, uVar22 = uVar18, 100 < uVar20)) goto LAB_82efb974;
        while ((*(short *)uVar22 != sVar3 ||
               (*(char *)((short *)uVar22 + 1) != *(char *)(psVar5 + 5)))) {
          uVar22 = uVar22 + 0x18;
          if ((uVar22 & 0xffffffff) == (uVar19 & 0xffffffff)) goto LAB_82efb974;
        }
        if ((uVar22 & 0xffffffff) == (uVar19 & 0xffffffff)) goto LAB_82efb974;
      } while( true );
    }
  }
  else if (cVar2 == '\x02') {
    if (piVar14 != (int *)0x0) {
      bVar1 = *(int *)(iVar4 + 0x10) == *piVar14;
      goto LAB_82efb954;
    }
  }
  else if (cVar2 == '\x03') {
    local_c0[1] = 0;
    func_0x82c5de10(local_c0 + 1,*(undefined4 *)(iVar4 + 0x10));
    func_0x82b97ad0(local_c0 + 1,&local_b0);
    if ((((local_b0 == cVar8) && (local_af == cVar9)) && (local_ae == cVar10)) &&
       (local_ad == cVar11)) {
      bVar1 = local_ac == cVar12;
      goto LAB_82efb954;
    }
  }
  uVar22 = uVar22 + 0x18;
  if ((uVar22 & 0xffffffff) == (uVar19 & 0xffffffff)) goto LAB_82efb974;
  goto LAB_82efb894;
}

