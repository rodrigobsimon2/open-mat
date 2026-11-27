// rea decompile_all
// name: FUN_82d5c6e0
// address: 0x82d5c6e0
// body: available
// range: 0x82d5c6e0-0x82d5c99f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d5c6e0(undefined8 param_1,int param_2,ulonglong param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined1 uVar8;
  undefined8 *puVar6;
  undefined4 *puVar7;
  char *pcVar9;
  uint *puVar10;
  uint uVar11;
  int iVar12;
  longlong lVar13;
  undefined1 auStack_60 [15];
  undefined1 uStack_51;
  undefined8 local_50;
  undefined8 local_48;
  
  iVar5 = FUN_82efc900();
  lVar13 = param_3 * 0xb8 + (ulonglong)*(uint *)(param_2 + 0x14);
  uVar11 = 0x12;
  iVar12 = (int)lVar13;
  if (*(int *)(param_2 + 0x18) != 0) {
    uVar11 = *(uint *)(&DAT_83336c88 + *(int *)(iVar12 + 0x5c) * 4) | 0x1010;
  }
  uVar11 = *(uint *)(&DAT_83336ca4 + (*(uint *)(iVar12 + 0xa4) & 0xff) * 4) | uVar11;
  if (*(int *)(iVar5 + 0x398) == 2) {
    uVar11 = uVar11 | 0x10000;
  }
  iVar12 = 8;
  if ((uVar11 & 0x10) != 0) {
    iVar12 = 0xc;
  }
  if ((uVar11 & 0x40) != 0) {
    iVar12 = iVar12 + 4;
  }
  uVar1 = uVar11 & 0xf00;
  if (uVar1 < 0x301) {
    if (uVar1 == 0x300) {
      iVar12 = iVar12 + 0xc;
    }
    else if (uVar1 == 0x100) {
      iVar12 = iVar12 + 4;
    }
    else if (uVar1 == 0x200) {
      iVar12 = iVar12 + 8;
    }
  }
  else if (uVar1 == 0x400) {
    iVar12 = iVar12 + 0x10;
  }
  if (((((uVar11 & 0xe) == 0xe) || ((uVar11 & 0xc) == 0xc)) || ((uVar11 & 10) == 10)) ||
     ((uVar11 & 8) == 8)) {
    iVar12 = iVar12 + 4;
  }
  else if ((uVar11 & 6) != 6) goto LAB_82d5c80c;
  iVar12 = iVar12 + 4;
LAB_82d5c80c:
  if ((uVar11 & 0x10000) != 0) {
    iVar12 = iVar12 + 4;
  }
  iVar2 = (int)((param_3 & 0x1fffffff) << 3);
  *(uint *)(*(int *)(iVar5 + 0x478) + iVar2) = uVar11;
  *(int *)(*(int *)(iVar5 + 0x478) + iVar2 + 4) = iVar12;
  func_0x82d5b750(iVar5,param_3);
  func_0x82d5a878(iVar5,param_3);
  uVar11 = 0;
  lVar13 = lVar13 + 0x7c;
  local_48 = 0;
  iVar12 = 0;
  local_50 = 0;
  do {
    iVar3 = (int)lVar13;
    uVar8 = func_0x82f02140(*(undefined1 *)(iVar12 + iVar3));
    *(undefined1 *)(iVar12 + iVar3) = uVar8;
    iVar12 = iVar12 + 1;
  } while (iVar12 < 0x10);
  func_0x827a0568(&local_50,lVar13);
  puVar6 = (undefined8 *)func_0x8277dc80(auStack_60,DAT_833c8bdc,&local_50);
  *(undefined8 *)(iVar2 + *(int *)(iVar5 + 0x47c)) = *puVar6;
  uVar4 = DAT_833c8bdc;
  do {
    pcVar9 = (char *)lVar13;
    lVar13 = lVar13 + 1;
  } while (*pcVar9 != '\0');
  iVar3 = (int)lVar13 - iVar3;
  (&uStack_51)[iVar3] = 0x43;
  *(undefined1 *)((int)&local_50 + iVar3) = 0;
  puVar7 = (undefined4 *)func_0x8277dc80(auStack_60,uVar4,&local_50);
  iVar12 = *(int *)(iVar5 + 0x480);
  *(undefined4 *)(iVar2 + iVar12) = *puVar7;
  *(undefined4 *)(iVar2 + iVar12 + 4) = puVar7[1];
  uVar1 = *(uint *)(iVar2 + *(int *)(iVar5 + 0x480));
  if (((uVar1 & 0xffff) < (uint)(*(int *)(DAT_833c8be8 + 0x10) - *(int *)(DAT_833c8be8 + 8) >> 3))
     && (puVar10 = (uint *)((uVar1 & 0xffff) * 8 + *(int *)(DAT_833c8be8 + 8)), *puVar10 == uVar1))
  {
    uVar11 = puVar10[1];
  }
  *(uint *)(iVar2 + *(int *)(iVar5 + 0x480) + 4) = uVar11;
  if (uVar11 == 0) {
    iVar12 = *(int *)(iVar5 + 0x47c);
    iVar3 = *(int *)(iVar5 + 0x480);
    *(undefined4 *)(iVar2 + iVar3) = *(undefined4 *)(iVar2 + iVar12);
    *(undefined4 *)(iVar2 + iVar3 + 4) = *(undefined4 *)(iVar2 + iVar12 + 4);
  }
  func_0x82d59070(iVar5,param_3);
  func_0x82d5b818(iVar5,param_3);
  return;
}

