// rea decompile_all
// name: FUN_82c60608
// address: 0x82c60608
// body: available
// range: 0x82c60608-0x82c60a0f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82c60608(void)

{
  int *piVar1;
  int *piVar3;
  int iVar4;
  ulonglong uVar2;
  char cVar5;
  ulonglong *puVar6;
  uint uVar7;
  longlong lVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  ulonglong local_a0 [2];
  uint local_90;
  float local_8c [35];
  
  piVar3 = (int *)FUN_82efc900();
  iVar4 = (**(code **)(*piVar3 + 0xbc))();
  if (((iVar4 < 0) || (9 < iVar4)) ||
     (piVar1 = *(int **)((iVar4 + 0x5f) * 4 + DAT_83574a08), piVar1 == (int *)0x0)) {
    return 0xffffffffffffffff;
  }
  dVar10 = 0.0;
  dVar11 = dVar10;
  if (piVar3[0xf6e] == 0) {
    iVar4 = (**(code **)(*piVar3 + 0x17c))(piVar3);
    if (iVar4 == 0) {
      dVar11 = (double)*(float *)(piVar3[0x1bb9] + 0xc10);
    }
    else {
      dVar11 = -(double)*(float *)(piVar3[0x1bb9] + 0xc10);
    }
    if ((piVar3[0xf72] == 0) && (piVar1[0xf72] == 0)) {
      dVar9 = (double)(**(code **)(*piVar3 + 200))(piVar3);
      goto LAB_82c606f8;
    }
  }
  dVar9 = (double)func_0x82c5e708(piVar3,piVar3[0xbb9],1);
LAB_82c606f8:
  dVar11 = (double)func_0x827a47f8((double)(float)(dVar9 + dVar11));
  dVar9 = (double)func_0x82c5e708(piVar1,piVar1[0xbb9],1);
  dVar9 = (double)func_0x827a47f8((double)(float)(dVar9 + 3.1415927410125732));
  dVar11 = (double)func_0x827a47f8((double)(float)(dVar9 - dVar11));
  if (dVar10 <= dVar11) {
    if (6.2831854820251465 < dVar11) {
      dVar11 = (double)(float)(dVar11 - 6.2831854820251465);
    }
  }
  else {
    dVar11 = (double)(float)(dVar11 + 6.2831854820251465);
  }
  dVar11 = (double)(float)(dVar11 * 57.2957763671875);
  uVar2 = (**(code **)(*piVar3 + 0x180))(piVar3);
  puVar6 = local_a0;
  local_a0[0] = local_a0[0] & 0xffffffffffffff;
  uVar7 = 0xffffffff;
  lVar8 = 9;
  do {
    puVar6 = (ulonglong *)((int)puVar6 + 1);
    *(undefined1 *)puVar6 = 0;
    lVar8 = lVar8 + -1;
  } while (lVar8 != 0);
  func_0x82b97ad0((ulonglong)(uint)piVar1[0x1bb9] + 0x294,local_a0);
  if (local_a0[0]._0_1_ == 'H') {
    lVar8 = (**(code **)(*piVar3 + 0x17c))(piVar3);
    uVar7 = (uint)(lVar8 != 0);
  }
  iVar4 = func_0x822c2840(piVar3);
  if ((iVar4 != 0) && (*(short *)(iVar4 + 8) == 0x525)) {
    uVar7 = (uint)(uVar2 != 0);
  }
  if ((-1 < (int)uVar7) &&
     (iVar4 = func_0x8223a410(*(undefined4 *)(piVar3[0x1bb9] + 0x24),0,0xdf), iVar4 != 0)) {
    uVar2 = func_0x82c1e4f8(*(undefined4 *)((uVar7 + 1) * 4 + iVar4));
    uVar2 = uVar2 & 1;
    local_a0[0] = (ulonglong)(int)(uint)*(ushort *)(iVar4 + 2);
    if (((float)local_a0[0] <= *(float *)(piVar1[0x1bb9] + 0x30)) &&
       (cVar5 = func_0x82904660(piVar1[0x1bb9] + 0x380), cVar5 != '\0')) {
      uVar2 = (**(code **)(*piVar1 + 0x17c))(piVar1);
    }
  }
  if (piVar3[0xf40] == 1) {
    uVar2 = (ulonglong)((int)uVar2 == 0);
  }
  uVar2 = (ulonglong)(uVar2 != 0);
  func_0x82c5f5c0(piVar3);
  lVar8 = 0;
  do {
    iVar4 = (int)(((uVar2 & 0x3fffffff) * 4 + lVar8 & 0xffffffff) << 3);
    if (dVar11 < (double)*(float *)((int)local_8c + iVar4)) {
      uVar7 = *(uint *)((int)&local_90 + iVar4);
      uVar2 = (ulonglong)uVar7;
      if (uVar7 != 0xffffffff) goto LAB_82c60984;
      break;
    }
    lVar8 = lVar8 + 1;
  } while ((int)lVar8 < 4);
  uVar2 = 0;
LAB_82c60984:
  if ((piVar3[0xf3e] != 2) &&
     (((((iVar4 = piVar3[0xf3f], iVar4 == 2 || (iVar4 == 5)) || (iVar4 == 6)) ||
       ((iVar4 == 0xb || (iVar4 == 0x16)))) ||
      ((iVar4 == 0x2a || ((iVar4 == 0x2d || (iVar4 == 0x2e)))))))) {
    if ((int)uVar2 == 0) {
      uVar2 = 2;
    }
    else {
      uVar2 = -(ulonglong)(uVar2 != 2) & uVar2;
    }
  }
  return uVar2;
}

