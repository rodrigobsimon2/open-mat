// rea decompile_all
// name: FUN_82e93fb8
// address: 0x82e93fb8
// body: available
// range: 0x82e93fb8-0x82e940ff inclusive
// range: 0x82e94140-0x82e94377 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ccf8853d90cae5ebd958ffe6c3463930b1e15c02fff87796222b68db1cc9680
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_gesture_probe/seeds.tsv (sha256 dbd0ce61646c9d40f719b9bc303ca92ea289161b9161aad27ac56e4ec6bb279e: 34 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 33 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82e93fb8(undefined8 param_1,int param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  int iVar3;
  int iVar4;
  char cVar5;
  int *piVar6;
  bool bVar7;
  int iVar8;
  int local_120 [20];
  undefined1 auStack_d0 [80];
  int local_80;
  int local_7c;
  
  uVar1 = FUN_82efc904();
  iVar3 = *(int *)(param_2 + 0x5c);
  FUN_82efcac0(&local_80,(ulonglong)*(uint *)(iVar3 + 0x6ee4) + 0x330,0x50);
  if (local_7c == 3) {
    uVar2 = func_0x82b9c7e8(iVar3,&local_80);
    iVar3 = func_0x82b97330(iVar3,uVar2);
  }
  else {
    uVar2 = func_0x82b994e8();
    iVar3 = func_0x82b99578(iVar3,uVar2);
  }
  iVar8 = 0;
  if ((iVar3 == 0) ||
     (((*(short *)(iVar3 + 2) != 2 && (*(short *)(iVar3 + 2) != 3)) && (*(short *)(iVar3 + 6) != 1))
     )) {
    iVar4 = func_0x82b95cf8((ulonglong)*(uint *)(param_2 + 0x5c) + 0x563e);
    bVar7 = false;
    if (iVar4 != 0) goto LAB_82e9406c;
  }
  else {
LAB_82e9406c:
    bVar7 = true;
  }
  iVar4 = *(int *)(param_2 + 0x5c);
  local_120[2] = 0;
  local_120[5] = 0;
  local_120[1] = 2;
  local_120[0] = -1;
  local_120[4] = 0;
  local_120[3] = 0xffffffff;
  local_120[7] = 0;
  local_120[6] = 0;
  local_120[8] = 8;
  local_120[9] = 1;
  local_120[10] = 0;
  local_120[0xb] = 0xffffffff;
  local_120[0xc] = 0;
  local_120[0xd] = 0;
  local_120[0xe] = 0;
  local_120[0xf] = 0xffffffff;
  local_120[0x10] = 0xffffffff;
  local_120[0x11] = 0xffffffff;
  local_120[0x12] = 0;
  local_120[0x13] = 0;
  switch(*(int *)(iVar4 + 0x76e0)) {
  case 1:
  case 4:
  case 10:
    *(undefined4 *)(iVar4 + 0x76e4) = 1;
    func_0x82b7fe00(auStack_d0,local_120,0x7a229);
    iVar3 = func_0x82cb82b8(*(undefined4 *)(param_2 + 0x5c));
    if (iVar3 == 0) {
      local_120[2] = 1;
    }
    goto switchD_82e940fc_caseD_d;
  case 2:
  case 0xc:
    if ((iVar3 != 0) && (*(short *)(iVar3 + 4) == 0x19)) goto switchD_82e940fc_caseD_d;
    *(undefined4 *)(*(int *)(param_2 + 0x5c) + 0x76e4) = 1;
    if (*(int *)(*(int *)(param_2 + 0x5c) + 0x7708) == 2) {
      uVar2 = 0x7a23a;
    }
    else {
      uVar2 = 0x7a23b;
    }
    break;
  case 3:
  case 5:
  case 7:
  case 8:
  case 0xb:
    if (*(int *)(iVar4 + 0x7640) == 1) {
      iVar3 = -*(int *)(DAT_83574a08 + 0x3a50) + 1;
      if ((-1 < iVar3) && (iVar3 < 10)) {
        iVar8 = *(int *)((-*(int *)(DAT_83574a08 + 0x3a50) + 0x60) * 4 + DAT_83574a08);
      }
      if ((*(int *)(iVar8 + 0xef8) == 0) && (*(int *)(iVar4 + 0x76e0) != 7)) {
        if ((local_7c != 2) || ((local_80 != 0x7a22a && (local_80 != 0x7a235))))
        goto switchD_82e940fc_caseD_d;
        *(undefined4 *)(iVar4 + 0x76e4) = 1;
        uVar2 = 0x7a234;
      }
      else {
        if ((local_7c != 2) || ((local_80 != 0x7a22a && (local_80 != 0x7a235))))
        goto switchD_82e940fc_caseD_d;
        *(undefined4 *)(iVar4 + 0x76e4) = 1;
        uVar2 = 0x7a233;
      }
    }
    else {
      if (!bVar7) goto switchD_82e940fc_caseD_d;
      if (((local_80 == 0x7a122) || (local_80 == 0x7a123)) ||
         ((local_80 == 0x7a12b || (local_80 == 0x7a12c)))) {
        uVar2 = 0x7a235;
      }
      else {
        uVar2 = 0x7a22a;
      }
    }
    break;
  case 6:
  case 9:
    if (*(int *)(iVar4 + 0x76bc) == 0) goto switchD_82e940fc_caseD_d;
    *(undefined4 *)(iVar4 + 0x76e4) = 1;
    uVar2 = 0x7a237;
    break;
  default:
    goto switchD_82e940fc_caseD_d;
  case 0xe:
    *(undefined4 *)(iVar4 + 0x76e4) = 1;
    uVar2 = 0x7a238;
    break;
  case 0xf:
  case 0x10:
    *(undefined4 *)(iVar4 + 0x76e4) = 1;
    func_0x82b7fe00(auStack_d0,local_120,0x7a239);
    local_120[2] = func_0x82bfed68();
    goto switchD_82e940fc_caseD_d;
  }
  func_0x82b7fe00(auStack_d0,local_120,uVar2);
switchD_82e940fc_caseD_d:
  cVar5 = func_0x82904660(local_120);
  piVar6 = local_120;
  if (cVar5 == '\0') {
    piVar6 = &local_80;
  }
  FUN_82efcac0(uVar1,piVar6,0x50);
  return uVar1;
}

