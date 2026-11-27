// rea decompile_all
// name: FUN_82df9560
// address: 0x82df9560
// body: available
// range: 0x82df9560-0x82df987f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4bbb710228889f5c6cea28279916814737b49cc99b0d03131d8e949d580e339
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/fight_position_probe/seeds.tsv (sha256 3edb0201b9b5e376394c2c0441cf53cc272655285706b35b329bcec189122064: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82df9560(void)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  bool bVar8;
  float *pfVar10;
  longlong lVar9;
  float local_40 [2];
  float local_38;
  int iStack_34;
  
  iVar4 = FUN_82efc908();
  iVar6 = DAT_8344adc0;
  uVar1 = *(uint *)(iVar4 + 0xc);
  if (4 < uVar1) {
    return;
  }
  if (uVar1 != 1) {
    if (uVar1 == 2) {
      lVar9 = (ulonglong)*(uint *)(iVar4 + 0x24) - 1;
      *(int *)(iVar4 + 0x24) = (int)lVar9;
      if (0 < lVar9) {
        return;
      }
      *(undefined4 *)(iVar4 + 0xc) = 1;
      return;
    }
    if (uVar1 == 3) {
      iVar6 = func_0x82df9300(iVar4);
      if (iVar6 == 0) {
        return;
      }
      lVar9 = (ulonglong)*(uint *)(iVar4 + 0x20) - 1;
      *(int *)(iVar4 + 0x20) = (int)lVar9;
      if (0 < lVar9) {
        return;
      }
      iVar6 = func_0x82b7b3a8(DAT_83574a08,0);
      *(undefined4 *)(iVar6 + 0x45c) = 0;
      iVar6 = func_0x82b7b3a8(DAT_83574a08,1);
      *(undefined4 *)(iVar6 + 0x45c) = 0;
      *(undefined4 *)(iVar4 + 0xc) = 4;
      func_0x82b46bb0(DAT_83574a08,0x3c);
      return;
    }
    if (uVar1 == 0) {
      iVar5 = func_0x822f9958(*(undefined4 *)(DAT_8335d4a0 + 0x3c));
      pfVar10 = local_40;
      _local_38 = CONCAT44((float)(longlong)iVar5,iVar5);
      local_40[0] = 1000.0;
      if ((float)(longlong)iVar5 <= 1000.0) {
        pfVar10 = &local_38;
      }
      *(float *)(iVar6 + 0x10) = *pfVar10;
      if ((*(int *)(iVar4 + 0x14) == 0) &&
         (iVar6 = func_0x822f9a28(*(undefined4 *)(DAT_8335d4a0 + 0x3c)), iVar6 == 0)) {
        return;
      }
      *(undefined4 *)(iVar4 + 0x24) = 10;
      *(undefined4 *)(iVar4 + 0xc) = 2;
      return;
    }
    iVar6 = func_0x82df9300(iVar4);
    if (iVar6 == 0) {
      return;
    }
    if ((*(int *)(DAT_833c80a8 + 0x38) == 0) || (*(float *)(DAT_833c80a8 + 0x34) == 0.0)) {
      bVar8 = false;
    }
    else {
      bVar8 = true;
      bVar2 = true;
      if (*(float *)(DAT_833c80a8 + 0x34) + 1.0 < *(float *)(DAT_833c80a8 + 0x30))
      goto LAB_82df9838;
    }
    bVar2 = false;
LAB_82df9838:
    if (((*(int *)(DAT_83574a08 + 0x3a84) == 1) && (bVar8)) && (!bVar2)) {
      return;
    }
    *(undefined4 *)(iVar4 + 0x14) = 0;
    func_0x82e02740(iVar4,0);
    *(undefined4 *)(iVar4 + 0xc) = 0;
    return;
  }
  if ((*(int *)(DAT_833c80a8 + 0x38) == 0) || (*(float *)(DAT_833c80a8 + 0x34) == 0.0)) {
    bVar8 = false;
  }
  else {
    bVar2 = true;
    bVar3 = true;
    bVar8 = true;
    if (*(float *)(DAT_833c80a8 + 0x34) + 1.0 < *(float *)(DAT_833c80a8 + 0x30)) goto LAB_82df9690;
  }
  bVar2 = bVar8;
  bVar3 = false;
LAB_82df9690:
  iVar6 = func_0x82df9300(iVar4);
  if (iVar6 != 0) {
    if (*(int *)(DAT_83574a08 + 0x3a84) == 0) {
      func_0x82e02740(iVar4,1);
      func_0x82b46c30(DAT_83574a08,0,0x3c);
    }
    else if ((*(int *)(DAT_83574a08 + 0x3a84) == 2) && ((!bVar2 || (bVar3)))) {
      func_0x82df93d8(iVar4);
      func_0x82df9470(iVar4);
      FUN_822fb618(*(undefined4 *)(DAT_8335d4a0 + 0x3c));
      FUN_82df9038();
      piVar7 = (int *)func_0x82b7b3a8(DAT_83574a08,0);
      (**(code **)(*piVar7 + 0x24))(piVar7,0);
      piVar7 = (int *)func_0x82b7b3a8(DAT_83574a08,1);
      (**(code **)(*piVar7 + 0x24))(piVar7,1);
      *(undefined4 *)(iVar4 + 0x20) = 0x28;
      *(undefined4 *)(iVar4 + 0xc) = 3;
    }
  }
  return;
}

