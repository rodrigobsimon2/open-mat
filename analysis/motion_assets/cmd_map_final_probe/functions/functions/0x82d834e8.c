// rea decompile_all
// name: FUN_82d834e8
// address: 0x82d834e8
// body: available
// range: 0x82d834e8-0x82d835d3 inclusive
// range: 0x82d835fc-0x82d83807 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b1c5fa0b8d9f53cdaea659a5e6191c03583142604104f35a9959a1fa467fff4f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/cmd_map_final_probe/seeds.tsv (sha256 2e15699a3922fc31aa0bad21911537b31ca089b1fedf4771662a6967836a5136: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82d834e8(undefined8 param_1,int param_2,int param_3,uint *param_4)

{
  int iVar2;
  int iVar3;
  longlong lVar1;
  uint uVar4;
  uint *puVar5;
  ulonglong uVar6;
  
  iVar2 = FUN_82efc908();
  puVar5 = &DAT_821504e8;
  uVar6 = 0xffffffffffffffff;
  do {
    if ((int)uVar6 != -1) break;
    uVar4 = puVar5[1];
    if ((((uVar4 == 0) || ((uVar4 & ~*(uint *)(param_2 + 0x1b4)) != 0)) && (uVar4 != 0xd80000)) &&
       ((uVar4 != 0 || ((*(uint *)(param_2 + 0x1b4) & 0xd80000) != 0))))
    goto switchD_82d835d0_default;
    uVar4 = puVar5[2];
    if (((int)uVar4 < 0) || (0xf < (int)uVar4)) {
      if (((int)uVar4 < 0x10) || (0x1f < (int)uVar4)) {
        if ((0x1f < (int)uVar4) && ((int)uVar4 < 0x2a)) {
          switch(uVar4) {
          case 0x20:
            uVar4 = *(uint *)(param_2 + 0x1bc) & 0x8000000;
            break;
          case 0x21:
            uVar4 = *(uint *)(param_2 + 0x1bc) & 0x4000000;
            break;
          case 0x22:
            uVar4 = *(uint *)(param_2 + 0x1bc) & 0x2000000;
            break;
          case 0x23:
            uVar4 = *(byte *)(param_2 + 0x1bc) & 1;
            break;
          case 0x24:
            uVar4 = *(uint *)(param_2 + 0x1bc) & 0x10000000;
            break;
          case 0x25:
            uVar4 = *(uint *)(param_2 + 0x1bc) & 0x40000000;
            break;
          case 0x26:
            uVar4 = *(uint *)(param_2 + 0x1bc) & 0x20000000;
            break;
          case 0x27:
            uVar4 = *(uint *)(param_2 + 0x1bc) & 0x80000000;
            break;
          case 0x28:
            uVar4 = *(uint *)(param_2 + 0x1bc) & 0x200000;
            break;
          case 0x29:
            uVar4 = *(uint *)(param_2 + 0x1bc) & 0x40000;
            break;
          default:
            goto switchD_82d835d0_default;
          }
          if (uVar4 != 0) goto LAB_82d83678;
        }
      }
      else if (uVar4 == param_4[1]) goto LAB_82d83678;
    }
    else {
      if (uVar4 != *param_4) goto switchD_82d835d0_default;
LAB_82d83678:
      uVar6 = (ulonglong)*puVar5;
    }
switchD_82d835d0_default:
    puVar5 = puVar5 + 3;
  } while ((int)puVar5 < -0x7deaf434);
  iVar3 = func_0x82d71c78(uVar6,0xd80000);
  if (iVar3 != 0) {
    uVar4 = *(uint *)(param_2 + 0x1b4);
    if ((uVar4 >> 0x16 & uVar4 >> 0x17 & 1) == 0) {
      if ((uVar4 >> 0x17 & 1) == 0) {
        if ((uVar4 >> 0x16 & 1) == 0) {
          if ((uVar4 & 0x100000) == 0) {
            if ((uVar4 & 0x80000) != 0) {
              lVar1 = func_0x82d70fb0(uVar6);
              uVar6 = lVar1 + 0x44c;
            }
          }
          else {
            lVar1 = func_0x82d70fb0(uVar6);
            uVar6 = lVar1 + 0x442;
          }
        }
        else {
          lVar1 = func_0x82d70fb0(uVar6);
          uVar6 = lVar1 + 0x438;
        }
      }
      else {
        lVar1 = func_0x82d70fb0(uVar6);
        uVar6 = lVar1 + 0x42e;
      }
    }
    else {
      lVar1 = func_0x82d70fb0(uVar6);
      uVar6 = lVar1 + 0x456;
    }
  }
  iVar3 = func_0x82d71d70(uVar6,0xd80000);
  if (iVar3 != 0) {
    uVar4 = *(uint *)(param_2 + 0x1b4);
    if ((uVar4 >> 0x16 & uVar4 >> 0x17 & 1) == 0) {
      if ((uVar4 >> 0x17 & 1) == 0) {
        if ((uVar4 >> 0x16 & 1) == 0) {
          if ((uVar4 & 0x100000) == 0) {
            if ((uVar4 & 0x80000) != 0) {
              lVar1 = func_0x82d70fb0(uVar6);
              uVar6 = lVar1 + 0x834;
            }
          }
          else {
            lVar1 = func_0x82d70fb0(uVar6);
            uVar6 = lVar1 + 0x82a;
          }
        }
        else {
          lVar1 = func_0x82d70fb0(uVar6);
          uVar6 = lVar1 + 0x820;
        }
      }
      else {
        lVar1 = func_0x82d70fb0(uVar6);
        uVar6 = lVar1 + 0x816;
      }
    }
    else {
      lVar1 = func_0x82d70fb0(uVar6);
      uVar6 = lVar1 + 0x83e;
    }
  }
  if ((int)uVar6 == -1) {
    *(undefined4 *)(param_3 * 0x410 + iVar2 + 0x34) = 0;
  }
  return uVar6;
}

