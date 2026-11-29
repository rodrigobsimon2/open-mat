// rea decompile_all
// name: FUN_82cd3c20
// address: 0x82cd3c20
// body: available
// range: 0x82cd3c20-0x82cd3f67 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 737627bb57122d4426fb292faee46e117c34f7c5bf77480ce60d5c042943aa06
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam2/seeds.tsv (sha256 45db74bb7b93003870adca6a570e7227843cabae00259b6685655c588e08da08: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cd3c20(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4)

{
  int iVar5;
  int *piVar6;
  int iVar7;
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  int iVar8;
  undefined4 uVar9;
  undefined8 uVar10;
  undefined4 *puVar11;
  ulonglong uVar12;
  ulonglong uVar14;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 uVar13;
  
  iVar5 = FUN_82efc8f8();
  if (DAT_8333a884 != 0xffffffff) {
    param_4 = (ulonglong)DAT_8333a884;
  }
  if (*(int *)(iVar5 + 0x250) < 4) {
    local_68 = 3;
    local_64 = 3;
    local_70 = 1;
    local_6c = 2;
    local_60 = 4;
    local_5c = 5;
    local_58 = 6;
    local_54 = 7;
    puVar11 = &local_6c;
    if (*(int *)(iVar5 + 800) != 1) {
      puVar11 = &local_70;
    }
    uVar14 = (ulonglong)*(uint *)((int)((param_2 & 0xffffffff) << 3) + (int)puVar11);
  }
  else {
    uVar14 = 1;
  }
  piVar6 = (int *)FUN_82eda978(*(undefined4 *)(iVar5 + 0x254));
  iVar8 = *(int *)((int)((uVar14 + (uVar14 & 0x7fffffff) * 2 & 0xffffffff) << 2) + *piVar6);
  piVar6 = (int *)FUN_82eda978(*(undefined4 *)(iVar5 + 0x254));
  iVar8 = (int)param_3 * 8 + *piVar6 + iVar8;
  if (*(int *)(iVar8 + 0x70) == 1) {
    *(undefined4 *)((int)((uVar14 + 0x26b & 0xffffffff) << 2) + iVar5) = 0;
    *(undefined4 *)((int)((uVar14 + 0x262 & 0xffffffff) << 2) + iVar5) = 0;
  }
  else {
    iVar7 = func_0x82ecfa48();
    if (iVar7 != 0) {
      piVar6 = (int *)func_0x82ecfa28();
      param_4 = (**(code **)(*piVar6 + 0xcc))();
    }
    iVar7 = (int)param_4;
    if (iVar7 < 0) {
      uVar12 = 0;
      uVar13 = 0;
      uVar9 = 0;
      uVar1 = func_0x82cd0ec8(uVar14);
      if (0 < (int)uVar1) {
        uVar2 = func_0x82cd0dc0(iVar5,uVar14);
        uVar3 = func_0x82cd0e30(iVar5,uVar14,param_3,0);
        if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
          uVar10 = 2;
        }
        else {
          uVar10 = 1;
        }
        uVar4 = func_0x82cd0f18(uVar2,*(undefined4 *)(iVar8 + 0x70),uVar1,uVar3,uVar10);
        iVar8 = (int)uVar4;
        if (1 < iVar8) {
          trapWord(6,uVar4,0);
          uVar12 = (ulonglong)*(uint *)(DAT_83574a08 + 0xa0) -
                   (longlong)(int)((ulonglong)*(uint *)(DAT_83574a08 + 0xa0) / (uVar4 & 0xffffffff))
                   * (longlong)iVar8;
          if (((2 < iVar8) &&
              (iVar8 = *(int *)((int)((uVar14 + 0x275 & 0xffffffff) << 2) + iVar5), iVar8 != 0)) &&
             ((int)uVar12 == *(int *)((int)((param_3 & 0xffffffff) << 2) + iVar8))) {
            uVar12 = uVar12 + 1;
            uVar12 = ((uVar4 & 0xffffffff) >> 0x1f) -
                     (((uVar12 & 0xffffffff) >> 0x1f) + (ulonglong)(uVar12 < uVar4)) & uVar12;
          }
        }
        uVar13 = (undefined4)uVar12;
        uVar9 = func_0x82cd1118(uVar2);
      }
      iVar8 = *(int *)((int)((uVar14 + 0x275 & 0xffffffff) << 2) + iVar5);
      if (iVar8 != 0) {
        *(undefined4 *)((int)((param_3 & 0xffffffff) << 2) + iVar8) = uVar13;
      }
      *(undefined4 *)((int)((uVar14 + 0x262 & 0xffffffff) << 2) + iVar5) = uVar9;
      *(undefined4 *)((int)((uVar14 + 0x26b & 0xffffffff) << 2) + iVar5) = uVar13;
    }
    else if (iVar7 < *(int *)(iVar8 + 0x70)) {
      uVar12 = param_4;
      uVar1 = func_0x82cd0ec8(uVar14);
      uVar9 = (undefined4)uVar12;
      if (0 < (int)uVar1) {
        uVar2 = func_0x82cd0dc0(iVar5,uVar14);
        uVar3 = func_0x82cd0e30(iVar5,uVar14,param_3,0);
        if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
          uVar10 = 2;
        }
        else {
          uVar10 = 1;
        }
        uVar9 = func_0x82cd1118(uVar2,*(undefined4 *)(iVar8 + 0x70),uVar1,uVar3,uVar10,param_4);
      }
      iVar8 = *(int *)((int)((uVar14 + 0x275 & 0xffffffff) << 2) + iVar5);
      *(undefined4 *)((int)((uVar14 + 0x262 & 0xffffffff) << 2) + iVar5) = uVar9;
      *(int *)((int)((uVar14 + 0x26b & 0xffffffff) << 2) + iVar5) = iVar7;
      if (iVar8 != 0) {
        *(int *)((int)((param_3 & 0xffffffff) << 2) + iVar8) = iVar7;
      }
    }
  }
  return;
}

