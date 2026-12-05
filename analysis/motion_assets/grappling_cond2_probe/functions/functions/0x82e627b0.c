// rea decompile_all
// name: FUN_82e627b0
// address: 0x82e627b0
// body: available
// range: 0x82e627b0-0x82e62b47 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cbd60f5649f6c469191a9c7a691f627da6f6edf8b02aabd95b37a8d1029af878
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_cond2_probe/seeds.tsv (sha256 cafb3306804a5b5dffa73176a84fba8dfe8f934fed8880337579cac6fc0a3131: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e627b0(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  uint uVar2;
  undefined4 *puVar4;
  ulonglong uVar3;
  int iVar5;
  int iVar6;
  
  puVar4 = (undefined4 *)FUN_82efc90c();
  uVar3 = func_0x82d70fb0(*puVar4);
  iVar5 = func_0x82b8f880(param_2,10);
  iVar6 = (int)param_2;
  if ((iVar5 == 0) || (*(short *)(iVar5 + 10) != 0x1fb)) {
    if (*(int *)(&UNK_82158590 + (int)((uVar3 & 0xffffffff) << 2)) == -1) {
      uVar2 = *(uint *)(*(int *)(iVar6 + 0x426c) + 0x1b4);
      if ((uVar2 & 0x200000) != 0) {
        if ((((((uVar2 & 0x8000000) == 0) && ((uVar2 & 0x4000000) == 0)) &&
             ((uVar2 & 0x2000000) == 0)) &&
            (((uVar2 & 0x1000000) == 0 && ((uVar2 & 0x100000) == 0)))) &&
           (((uVar2 & 0x80000) == 0 &&
            (((uVar2 & 0x40000) == 0 && (*(int *)(*(int *)(iVar6 + 0x426c) + 0x188) == 0)))))) {
          return;
        }
        if (puVar4[7] == 0) {
          return;
        }
        puVar4[5] = 1;
        puVar4[6] = 1;
        return;
      }
      goto LAB_82e62808;
    }
  }
  else if (*(int *)(&UNK_82158590 + (int)((uVar3 & 0xffffffff) << 2)) == -1) {
LAB_82e62808:
    puVar4[4] = 0;
    puVar4[3] = 1;
    puVar4[0x10] = 0;
    return;
  }
  if (puVar4[3] != 0) {
    return;
  }
  if (*(int *)(*(int *)(iVar6 + 0x426c) + 0x188) == 0) {
    if (puVar4[7] == 0) {
      return;
    }
    puVar4[5] = 1;
    return;
  }
  *(undefined4 *)(*(int *)(iVar6 + 0x426c) + 0x3f0) = 1;
  iVar6 = *(int *)(*(int *)(iVar6 + 0x426c) + 0x2ec);
  if (DAT_8333b254 == 0) {
    iVar5 = puVar4[0xb];
    if (iVar6 == *(char *)((int)puVar4 + iVar5 + 0x20)) {
      puVar4[0xb] = iVar5 + 1;
      if (*(char *)((int)puVar4 + iVar5 + 0x21) != -1) {
        return;
      }
      puVar4[3] = 1;
      return;
    }
    if ((0 < iVar5) && (iVar6 == *(char *)((int)puVar4 + iVar5 + 0x1f))) {
      return;
    }
    if (puVar4[7] == 0) {
      return;
    }
    puVar4[5] = 1;
    return;
  }
  if (DAT_8333b254 == 1) {
    if (puVar4[0xb] == 0) {
      if (puVar4[0xe] == 0) {
        if (iVar6 == 0) {
          return;
        }
        if (iVar6 == 7) {
          return;
        }
        if (iVar6 == 6) {
LAB_82e62a98:
          puVar4[0xb] = 1;
          puVar4[0xf] = 0;
          return;
        }
        if (iVar6 == 1) {
          puVar4[0xf] = 1;
          puVar4[0xb] = 1;
          return;
        }
      }
      else if (puVar4[0xe] == 1) {
        if (iVar6 == 4) {
          return;
        }
        if (iVar6 == 3) {
          return;
        }
        if (iVar6 == 5) goto LAB_82e62a98;
        if (iVar6 == 2) {
          puVar4[0xf] = 1;
          puVar4[0xb] = 1;
          return;
        }
      }
LAB_82e62b30:
      if (puVar4[7] == 0) {
        return;
      }
      puVar4[5] = 1;
      return;
    }
    if (puVar4[0xb] != 1) {
      return;
    }
    if (puVar4[0xe] == 0) {
      if (puVar4[0xf] == 0) {
        if (iVar6 == 7) {
          return;
        }
        if (iVar6 == 6) {
          return;
        }
        bVar1 = iVar6 == 5;
      }
      else {
        if (puVar4[0xf] != 1) goto LAB_82e62a5c;
        if (iVar6 == 0) {
          return;
        }
        if (iVar6 == 1) {
          return;
        }
        bVar1 = iVar6 == 2;
      }
LAB_82e629e0:
      if (bVar1) goto LAB_82e629e4;
    }
    else if (puVar4[0xe] == 1) {
      if (puVar4[0xf] == 0) {
        if (iVar6 == 4) {
          return;
        }
        if (iVar6 == 5) {
          return;
        }
        bVar1 = iVar6 == 6;
        goto LAB_82e629e0;
      }
      if (puVar4[0xf] == 1) {
        if (iVar6 == 2) {
          return;
        }
        if (iVar6 == 3) {
          return;
        }
        if (iVar6 == 1) goto LAB_82e629e4;
      }
    }
LAB_82e62a5c:
    if (puVar4[7] != 0) {
      puVar4[5] = 1;
    }
  }
  else {
    if (DAT_8333b254 != 2) {
      return;
    }
    iVar6 = func_0x82e618a0(0xbff0000000000000,puVar4 + 0xb,puVar4 + 0xc,param_2,0);
    if (iVar6 != 1) {
      if (iVar6 != 2) {
        return;
      }
      goto LAB_82e62b30;
    }
LAB_82e629e4:
    puVar4[3] = 1;
  }
  return;
}

