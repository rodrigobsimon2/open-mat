// rea decompile_all
// name: FUN_82df9880
// address: 0x82df9880
// body: available
// range: 0x82df9880-0x82df98b7 inclusive
// range: 0x82df9910-0x82dfa59f inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4bbb710228889f5c6cea28279916814737b49cc99b0d03131d8e949d580e339
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/fight_position_probe/seeds.tsv (sha256 3edb0201b9b5e376394c2c0441cf53cc272655285706b35b329bcec189122064: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82df9880(void)

{
  short sVar1;
  int iVar2;
  undefined4 uVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  int iVar10;
  float *pfVar11;
  longlong lVar12;
  double dVar13;
  float local_50 [2];
  float local_48;
  int iStack_44;
  
  iVar7 = FUN_82efc904();
  switch(*(undefined4 *)(iVar7 + 8)) {
  case 0:
    func_0x82e02740(iVar7,1);
    func_0x82b46c30(DAT_83574a08,0,0x3c);
    *(undefined4 *)(iVar7 + 4) = 0;
    *(undefined4 *)(iVar7 + 8) = 1;
    break;
  case 1:
    if ((*(int *)(DAT_833c80a8 + 0x38) == 0) || (*(float *)(DAT_833c80a8 + 0x34) == 0.0)) {
      bVar6 = false;
LAB_82df9998:
      bVar4 = bVar6;
      bVar5 = false;
    }
    else {
      bVar4 = true;
      bVar5 = true;
      bVar6 = true;
      if (*(float *)(DAT_833c80a8 + 0x30) <= *(float *)(DAT_833c80a8 + 0x34) + 1.0)
      goto LAB_82df9998;
    }
    iVar10 = func_0x82df9300(iVar7);
    if (((iVar10 != 0) && (DAT_83574a08[0xea1] == 2)) && ((!bVar4 || (bVar5)))) {
      iVar10 = func_0x82ee89e8(DAT_83574a00);
      if (iVar10 != 0) {
        func_0x82ee8998(DAT_83574a00);
      }
      if (*(int *)(*(int *)(DAT_8335d4a0 + 0x3c) + 8) == 0) {
        DAT_83574a08[0xfc1] = 0;
      }
      (**(code **)(**(int **)(iVar7 + 0x18) + 0x20))();
      (**(code **)(**(int **)(iVar7 + 0x18) + 0x24))();
      func_0x82b80188(DAT_83574a08);
      func_0x82df93d8(iVar7);
      FUN_822fb618(*(undefined4 *)(DAT_8335d4a0 + 0x3c));
      FUN_82df9038();
      func_0x822f9278(*(undefined4 *)(DAT_8335d4a0 + 0x3c));
      func_0x82e02740(iVar7,1);
      *(undefined4 *)(iVar7 + 0x20) = 0x28;
      *(undefined4 *)(iVar7 + 8) = 2;
    }
    break;
  case 2:
    iVar10 = func_0x82df9300(iVar7);
    if ((iVar10 != 0) &&
       (lVar12 = (ulonglong)*(uint *)(iVar7 + 0x20) - 1, *(int *)(iVar7 + 0x20) = (int)lVar12,
       lVar12 < 1)) {
      iVar10 = func_0x82b7b3a8(DAT_83574a08,0);
      *(undefined4 *)(iVar10 + 0x45c) = 0;
      iVar10 = func_0x82b7b3a8(DAT_83574a08,1);
      *(undefined4 *)(iVar10 + 0x45c) = 0;
      *(undefined4 *)(iVar7 + 8) = 3;
      func_0x82b46bb0(DAT_83574a08,0x3c);
    }
    break;
  case 3:
    if ((*(int *)(DAT_833c80a8 + 0x38) == 0) || (*(float *)(DAT_833c80a8 + 0x34) == 0.0)) {
      bVar6 = false;
LAB_82df9b44:
      bVar4 = bVar6;
      bVar5 = false;
    }
    else {
      bVar4 = true;
      bVar5 = true;
      bVar6 = true;
      if (*(float *)(DAT_833c80a8 + 0x30) <= *(float *)(DAT_833c80a8 + 0x34) + 1.0)
      goto LAB_82df9b44;
    }
    iVar10 = func_0x82df9300(iVar7);
    if ((iVar10 != 0) && (((DAT_83574a08[0xea1] != 1 || (!bVar4)) || (bVar5)))) {
      *(undefined4 *)(iVar7 + 8) = 4;
    }
    break;
  case 4:
    iVar10 = func_0x822363f8(*(undefined4 *)(iVar7 + 0x18));
    if (iVar10 != 0) {
      func_0x82e02740(iVar7,0);
      if (*(int *)(*(int *)(DAT_8335d4a0 + 0x3c) + 8) == 0) {
        *(undefined4 *)(iVar7 + 8) = 7;
        *(undefined4 *)(iVar7 + 4) = 1;
      }
      else {
        *(undefined4 *)(iVar7 + 8) = 0xc;
        *(undefined4 *)(iVar7 + 4) = 2;
      }
    }
    break;
  case 5:
    func_0x82df9080();
    *(undefined4 *)(iVar7 + 8) = 6;
    break;
  case 6:
    iVar10 = func_0x82df90e0();
    if (iVar10 == 0) {
      *(undefined4 *)(iVar7 + 4) = 2;
      *(undefined4 *)(iVar7 + 8) = 0xc;
      func_0x82e02740(iVar7,0);
    }
    break;
  case 7:
    if ((*(int *)(iVar7 + 0xc) == 0) || (*(int *)(iVar7 + 0xc) == 2)) {
      if ((DAT_8335d4a0 != 0) &&
         ((*(int *)(DAT_8335d4a0 + 0x3c) != 0 &&
          (*(int *)(*(int *)(DAT_8335d4a0 + 0x3c) + 0x38) != 0)))) {
        *(undefined4 *)(DAT_8344adc0 + 0x20) = 1;
        func_0x82e02740(iVar7,1);
        *(undefined4 *)(iVar7 + 0xc) = 0;
        *(undefined4 *)(iVar7 + 8) = 8;
        *(undefined4 *)(iVar7 + 0x28) = 0xb4;
        return;
      }
      if (*(int *)(iVar7 + 0x10) != 0) {
        *(undefined4 *)(iVar7 + 4) = 3;
        *(undefined4 *)(iVar7 + 0xc) = 0;
        *(undefined4 *)(iVar7 + 8) = 0xd;
        return;
      }
    }
    goto LAB_82df9cb0;
  case 8:
    iVar10 = 0;
    if (DAT_83574a08 != (int *)0x0) {
      iVar10 = DAT_83574a08[0x5f];
    }
    iVar8 = func_0x822c2840(iVar10);
    iVar2 = *(int *)(*(int *)(iVar10 + 0x6ee4) + 0xb64);
    if ((((iVar2 == 3) || (iVar2 == 0)) || (iVar10 = func_0x82ba0000(iVar10), iVar10 != 0)) ||
       ((iVar8 != 0 &&
        (((((iVar10 = func_0x82b95cf8(iVar8), iVar10 != 0 ||
            (sVar1 = *(short *)(iVar8 + 2), sVar1 == 2)) ||
           ((sVar1 == 3 || ((sVar1 == 5 || (*(short *)(iVar8 + 10) == 600)))))) ||
          (*(short *)(iVar8 + 10) == 0x259)) ||
         ((*(short *)(iVar8 + 8) == 500 || (*(short *)(iVar8 + 8) == 0x1f5)))))))) {
      bVar6 = true;
    }
    else {
      bVar6 = false;
    }
    lVar12 = (ulonglong)*(uint *)(iVar7 + 0x28) - 1;
    *(int *)(iVar7 + 0x28) = (int)lVar12;
    if ((lVar12 < 1) || (bVar6)) {
      *(undefined4 *)(iVar7 + 8) = 9;
    }
    break;
  case 9:
    dVar13 = 0.0;
    if ((*(int *)(DAT_833c80a8 + 0x38) == 0) || (*(float *)(DAT_833c80a8 + 0x34) == 0.0)) {
      bVar6 = false;
LAB_82df9e04:
      bVar4 = bVar6;
      bVar5 = false;
    }
    else {
      bVar4 = true;
      bVar5 = true;
      bVar6 = true;
      if (*(float *)(DAT_833c80a8 + 0x30) <= *(float *)(DAT_833c80a8 + 0x34) + 1.0)
      goto LAB_82df9e04;
    }
    if (DAT_83574a68 != 0) {
      *(undefined4 *)(DAT_83574a68 + 0xf8) = 0;
    }
    if (DAT_83574a08 == (int *)0x0) {
      return;
    }
    iVar10 = func_0x82df9300(iVar7);
    if (iVar10 == 0) {
      return;
    }
    if (DAT_83574a08[0xea1] != 0) {
      if (DAT_83574a08[0xea1] != 2) {
        return;
      }
      if ((bVar4) && (!bVar5)) {
        return;
      }
      func_0x82df93d8(iVar7);
      func_0x82df9470(iVar7);
      uVar3 = *(undefined4 *)(DAT_8335d4a0 + 0x3c);
      func_0x822f9220(uVar3);
      func_0x822f9358(uVar3);
      FUN_822fb618(*(undefined4 *)(DAT_8335d4a0 + 0x3c));
      FUN_82df9038();
      iVar10 = DAT_8344adc0;
      *(float *)(DAT_8344adc0 + 0x10) = (float)dVar13;
      *(undefined4 *)(iVar10 + 0x20) = 0;
      piVar9 = (int *)func_0x82b7b3a8(DAT_83574a08,0);
      (**(code **)(*piVar9 + 0x24))(piVar9,0);
      piVar9 = (int *)func_0x82b7b3a8(DAT_83574a08,1);
      (**(code **)(*piVar9 + 0x24))(piVar9,1);
      *(undefined4 *)(iVar7 + 0x20) = 0x28;
      *(undefined4 *)(iVar7 + 8) = 10;
      return;
    }
    goto LAB_82df9e4c;
  case 10:
    iVar10 = func_0x82df9300(iVar7);
    if ((iVar10 != 0) &&
       (lVar12 = (ulonglong)*(uint *)(iVar7 + 0x20) - 1, *(int *)(iVar7 + 0x20) = (int)lVar12,
       lVar12 < 1)) {
      iVar10 = func_0x82b7b3a8(DAT_83574a08,0);
      *(undefined4 *)(iVar10 + 0x45c) = 0;
      iVar10 = func_0x82b7b3a8(DAT_83574a08,1);
      *(undefined4 *)(iVar10 + 0x45c) = 0;
      *(undefined4 *)(iVar7 + 8) = 0xb;
      func_0x82b46bb0(DAT_83574a08,0x3c);
    }
    break;
  case 0xb:
    iVar10 = func_0x82df9300(iVar7);
    if (iVar10 == 0) {
      return;
    }
    if ((*(int *)(DAT_833c80a8 + 0x38) == 0) || (*(float *)(DAT_833c80a8 + 0x34) == 0.0)) {
      bVar6 = false;
LAB_82df9ff0:
      bVar4 = bVar6;
      bVar5 = false;
    }
    else {
      bVar4 = true;
      bVar5 = true;
      bVar6 = true;
      if (*(float *)(DAT_833c80a8 + 0x30) <= *(float *)(DAT_833c80a8 + 0x34) + 1.0)
      goto LAB_82df9ff0;
    }
    if (((DAT_83574a08[0xea1] != 1) || (!bVar4)) || (bVar5)) {
      DAT_83574a08[0xfc1] = 1;
      (**(code **)(*DAT_83574a08 + 0x60))(DAT_83574a08,0xe,0xffffffffffffffff,0xffffffffffffffff,0);
      *(undefined4 *)(iVar7 + 8) = 5;
    }
    break;
  case 0xc:
    if (((*(int *)(iVar7 + 0xc) == 0) || (*(int *)(iVar7 + 0xc) == 2)) &&
       (((DAT_8335d4a0 != 0 &&
         ((*(int *)(DAT_8335d4a0 + 0x3c) != 0 &&
          (*(int *)(*(int *)(DAT_8335d4a0 + 0x3c) + 0x38) != 0)))) ||
        (iVar10 = func_0x82df9268(iVar7), iVar10 != 0)))) {
      iVar10 = DAT_8344adc0;
      iVar8 = func_0x822f9958(*(undefined4 *)(DAT_8335d4a0 + 0x3c));
      iVar2 = DAT_8344adc0;
      _local_48 = CONCAT44((float)(longlong)iVar8,iVar8);
      pfVar11 = local_50;
      local_50[0] = 1000.0;
      if ((float)(longlong)iVar8 <= 1000.0) {
        pfVar11 = &local_48;
      }
      *(float *)(iVar10 + 0x10) = *pfVar11;
      *(undefined4 *)(iVar2 + 0x20) = 1;
      *(undefined4 *)(iVar7 + 4) = 3;
      *(undefined4 *)(iVar7 + 0xc) = 0;
      *(undefined4 *)(iVar7 + 8) = 0xd;
      return;
    }
LAB_82df9cb0:
    FUN_82df9560(iVar7);
    FUN_82df9038();
    break;
  case 0xd:
    if (DAT_83574a08 != (int *)0x0) {
      (**(code **)(*DAT_83574a08 + 0x60))(DAT_83574a08,0x36,0xffffffffffffffff,0xffffffffffffffff,0)
      ;
      DAT_83574a08[0xf80] = 1;
    }
    *(undefined4 *)(iVar7 + 8) = 0xe;
    break;
  case 0xe:
    func_0x82e02740(iVar7,1);
    func_0x82df9138();
    *(undefined4 *)(iVar7 + 8) = 0xf;
    break;
  case 0xf:
    iVar10 = func_0x82df9198();
    if ((((iVar10 == 0) && (*(undefined4 *)(iVar7 + 8) = 0x15, *(int *)(iVar7 + 0x10) == 0)) &&
        (DAT_8335d4a0 != 0)) &&
       (iVar10 = func_0x822f9b90(*(undefined4 *)(DAT_8335d4a0 + 0x3c)), iVar10 == 0)) {
      *(undefined4 *)(iVar7 + 8) = 0x10;
    }
    break;
  case 0x10:
    if ((DAT_83574a00 != 0) && (DAT_83574a08 != (int *)0x0)) {
      func_0x82ee8d30(DAT_83574a00,0x237b,0xffffffffffffffff,0);
      func_0x82b46e00(DAT_83574a08,DAT_8333a048,0);
      *(undefined4 *)(iVar7 + 8) = 0x11;
    }
    break;
  case 0x11:
    if ((DAT_83574a00 != 0) &&
       (iVar10 = func_0x82ee8db0(DAT_83574a00,0xffffffffffffffff), iVar10 != 0)) {
      lVar12 = func_0x82ee8de0(DAT_83574a00,0xffffffffffffffff);
      *(uint *)(iVar7 + 8) = (-(uint)(lVar12 != 0) & 3) + 0x12;
      func_0x82b46e20(DAT_83574a08,0);
    }
    break;
  case 0x12:
    dVar13 = 0.0;
    if ((*(int *)(DAT_833c80a8 + 0x38) == 0) || (*(float *)(DAT_833c80a8 + 0x34) == 0.0)) {
      bVar6 = false;
LAB_82dfa340:
      bVar4 = bVar6;
      bVar5 = false;
    }
    else {
      bVar4 = true;
      bVar5 = true;
      bVar6 = true;
      if (*(float *)(DAT_833c80a8 + 0x30) <= *(float *)(DAT_833c80a8 + 0x34) + 1.0)
      goto LAB_82dfa340;
    }
    iVar10 = func_0x82df9300(iVar7);
    if (iVar10 == 0) {
      return;
    }
    if (DAT_83574a08[0xea1] != 0) {
      if (DAT_83574a08[0xea1] != 2) {
        return;
      }
      if ((bVar4) && (!bVar5)) {
        return;
      }
      (**(code **)(**(int **)(iVar7 + 0x18) + 0x20))();
      (**(code **)(**(int **)(iVar7 + 0x18) + 0x24))();
      func_0x82b80188(DAT_83574a08);
      func_0x82df93d8(iVar7);
      func_0x82df9470(iVar7);
      uVar3 = *(undefined4 *)(DAT_8335d4a0 + 0x3c);
      func_0x822f9220(uVar3);
      func_0x822f9358(uVar3);
      FUN_822fb618(*(undefined4 *)(DAT_8335d4a0 + 0x3c));
      FUN_82df9038();
      iVar10 = DAT_8344adc0;
      *(float *)(DAT_8344adc0 + 0x10) = (float)dVar13;
      *(undefined4 *)(iVar10 + 0x20) = 0;
      piVar9 = (int *)func_0x82b7b3a8(DAT_83574a08,0);
      (**(code **)(*piVar9 + 0x24))(piVar9,0);
      piVar9 = (int *)func_0x82b7b3a8(DAT_83574a08,1);
      (**(code **)(*piVar9 + 0x24))(piVar9,1);
      *(undefined4 *)(iVar7 + 0x20) = 0x28;
      *(undefined4 *)(iVar7 + 8) = 0x13;
      return;
    }
LAB_82df9e4c:
    func_0x82b46c30(DAT_83574a08,0,0x3c);
    break;
  case 0x13:
    iVar10 = func_0x82df9300(iVar7);
    if ((iVar10 != 0) &&
       (lVar12 = (ulonglong)*(uint *)(iVar7 + 0x20) - 1, *(int *)(iVar7 + 0x20) = (int)lVar12,
       lVar12 < 1)) {
      iVar10 = func_0x82b7b3a8(DAT_83574a08,0);
      *(undefined4 *)(iVar10 + 0x45c) = 0;
      iVar10 = func_0x82b7b3a8(DAT_83574a08,1);
      *(undefined4 *)(iVar10 + 0x45c) = 0;
      *(undefined4 *)(iVar7 + 8) = 0x14;
      func_0x82b46bb0(DAT_83574a08,0x3c);
    }
    break;
  case 0x14:
    iVar10 = func_0x82df9300(iVar7);
    if (iVar10 == 0) {
      return;
    }
    if ((*(int *)(DAT_833c80a8 + 0x38) == 0) || (*(float *)(DAT_833c80a8 + 0x34) == 0.0)) {
      bVar6 = false;
LAB_82dfa524:
      bVar4 = bVar6;
      bVar5 = false;
    }
    else {
      bVar4 = true;
      bVar5 = true;
      bVar6 = true;
      if (*(float *)(DAT_833c80a8 + 0x30) <= *(float *)(DAT_833c80a8 + 0x34) + 1.0)
      goto LAB_82dfa524;
    }
    if (((DAT_83574a08[0xea1] != 1) || (!bVar4)) || (bVar5)) {
      *(undefined4 *)(iVar7 + 8) = 5;
      DAT_83574a08[0xf80] = 0;
    }
    break;
  case 0x15:
    *(undefined4 *)(iVar7 + 4) = 4;
    (**(code **)(**(int **)(iVar7 + 0x18) + 0x28))();
    *(undefined4 *)(iVar7 + 8) = 0x16;
  }
  return;
}

