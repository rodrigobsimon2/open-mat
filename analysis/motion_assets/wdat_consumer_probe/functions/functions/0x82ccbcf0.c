// rea decompile_all
// name: FUN_82ccbcf0
// address: 0x82ccbcf0
// body: available
// range: 0x82ccbcf0-0x82ccbf77 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82ccbcf0(undefined8 param_1,longlong param_2,ulonglong param_3,undefined4 param_4,
            undefined4 param_5,uint param_6,undefined4 param_7,int param_8)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  uint *puVar6;
  uint uVar7;
  int iVar8;
  longlong lVar9;
  char cStack0000002c;
  char cStack0000002d;
  char cStack0000002e;
  char cStack0000002f;
  char cStack00000034;
  char cStack00000035;
  char cStack00000036;
  char cStack00000037;
  undefined1 uStack_41;
  uint local_40;
  undefined4 local_3c;
  undefined1 local_38 [56];
  
  FUN_82efc904();
  iVar3 = DAT_83574a08;
  if (param_8 == 0) {
    return 0;
  }
  if (DAT_83574a08 == 0) {
    return 0;
  }
  if (*(int *)(DAT_83574a08 + 0x17c) == 0) {
    return 0;
  }
  if (*(int *)(DAT_83574a08 + 0x180) == 0) {
    return 0;
  }
  puVar4 = (undefined1 *)((int)&local_3c + 3);
  iVar2 = 0;
  lVar9 = 8;
  puVar5 = &uStack_41;
  do {
    puVar5 = puVar5 + 1;
    puVar4 = puVar4 + 1;
    *puVar4 = *puVar5;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  local_40 = param_6;
  local_3c = param_7;
  if (DAT_8357776c != 0) {
    iVar2 = func_0x82ef1268(DAT_8357776c,local_38,0);
    iVar3 = DAT_83574a08;
  }
  uVar7 = local_40;
  puVar6 = &local_40;
  local_40 = local_40 & 0xffffff;
  lVar9 = 7;
  do {
    puVar6 = (uint *)((int)puVar6 + 1);
    *(undefined1 *)puVar6 = 0;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  cStack0000002c = (char)((uint)param_4 >> 0x18);
  bVar1 = cStack0000002c != '-';
  if (bVar1) {
    local_40 = CONCAT13(cStack0000002c,(int3)uVar7);
  }
  uVar7 = (uint)bVar1;
  cStack0000002d = (char)((uint)param_4 >> 0x10);
  if (cStack0000002d != '-') {
    *(char *)((int)&local_40 + (uint)bVar1) = cStack0000002d;
    uVar7 = uVar7 + 1;
  }
  cStack0000002e = (char)((uint)param_4 >> 8);
  if (cStack0000002e != '-') {
    *(char *)((int)&local_40 + uVar7) = cStack0000002e;
    uVar7 = uVar7 + 1;
  }
  cStack0000002f = (char)param_4;
  if (cStack0000002f != '-') {
    *(char *)((int)&local_40 + uVar7) = cStack0000002f;
    uVar7 = uVar7 + 1;
  }
  cStack00000034 = (char)((uint)param_5 >> 0x18);
  if (cStack00000034 != '-') {
    *(char *)((int)&local_40 + uVar7) = cStack00000034;
    uVar7 = uVar7 + 1;
  }
  cStack00000035 = (char)((uint)param_5 >> 0x10);
  if (cStack00000035 != '-') {
    *(char *)((int)&local_40 + uVar7) = cStack00000035;
    uVar7 = uVar7 + 1;
  }
  cStack00000036 = (char)((uint)param_5 >> 8);
  if (cStack00000036 != '-') {
    *(char *)((int)&local_40 + uVar7) = cStack00000036;
    uVar7 = uVar7 + 1;
  }
  cStack00000037 = (char)param_5;
  if (cStack00000037 != '-') {
    *(char *)((int)&local_40 + uVar7) = cStack00000037;
  }
  if (DAT_83577768 == 0) {
    return 0;
  }
  iVar8 = (int)param_2;
  if ((param_3 & 0xffffffff) == 0) {
    if (iVar8 == -1) {
      iVar3 = *(int *)(iVar3 + 0x17c);
      goto LAB_82ccbf1c;
    }
    if (-1 < iVar8) goto LAB_82ccbeec;
  }
  else {
    if ((param_3 & 0xffffffff) == 1) {
      if (iVar8 == 0) {
        iVar3 = *(int *)(iVar3 + 0x180);
      }
      else {
        iVar3 = *(int *)((int)((((param_2 + -1) - (param_2 + -2 + (ulonglong)(param_2 + -1 == 0))) +
                                0x5f & 0xffffffff) << 2) + iVar3);
      }
      goto LAB_82ccbf1c;
    }
    param_2 = 0;
    if ((param_3 & 0xffffffff) < 3) {
      iVar3 = *(int *)(iVar3 + 0x184);
      goto LAB_82ccbf1c;
    }
LAB_82ccbeec:
    if ((int)param_2 < 10) {
      iVar3 = *(int *)((int)((param_2 + 0x5fU & 0xffffffff) << 2) + iVar3);
      goto LAB_82ccbf1c;
    }
  }
  iVar3 = 0;
LAB_82ccbf1c:
  iVar3 = FUN_82ef1738(DAT_83577768,&local_40,*(undefined4 *)(iVar3 + 0x7248));
  if ((iVar3 != 0) && (*(undefined4 **)(iVar3 + 0x1c) != (undefined4 *)0x0)) {
    func_0x82ef13d8(DAT_8357776c,**(undefined4 **)(iVar3 + 0x1c),local_38,0);
    iVar3 = func_0x82ef1268(DAT_8357776c,local_38,0);
    if (iVar3 == iVar2) {
      return 1;
    }
  }
  return 0;
}

