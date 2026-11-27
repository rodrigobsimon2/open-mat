// rea decompile_all
// name: FUN_8224a2c0
// address: 0x8224a2c0
// body: available
// range: 0x8224a2c0-0x8224a4c3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b22f5b7901afb08f9fd5763ad0ebb14d5a7aeb2015094d4ab79f684aab17c108
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_probe/seeds.tsv (sha256 65a5e2bafb7b731416bf1a1b77e82f05ae1ed14f36b9bfa30a9696cda2f113c2: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_8224a2c0(undefined8 param_1,int param_2,longlong param_3)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  int iVar4;
  bool bVar5;
  bool bVar6;
  int iVar8;
  longlong lVar7;
  int iVar9;
  int iVar10;
  ulonglong uVar11;
  char *pcVar12;
  longlong lVar13;
  char cStack_d1;
  int aiStack_d0 [52];
  
  iVar8 = FUN_82efc8f8();
  if (*(int *)(iVar8 + 0x2c) == 0) {
    return 0;
  }
  iVar4 = *(int *)(iVar8 + 0x24);
  cVar1 = *(char *)param_3;
  iVar9 = 0;
  bVar5 = true;
  iVar10 = (-(uint)(iVar4 != 0) & 0x1c) + 4;
  while (bVar6 = true, cVar1 != '\0') {
    if (iVar10 <= iVar9) goto LAB_8224a384;
    cVar2 = *(char *)param_3;
    if ((cVar2 == '\\') || (cVar2 == '/')) {
      param_3 = param_3 + 1;
      bVar6 = false;
      break;
    }
    param_3 = param_3 + 1;
    cVar1 = *(char *)param_3;
    *(char *)((int)aiStack_d0 + iVar9) = cVar2;
    iVar9 = iVar9 + 1;
  }
  bVar5 = bVar6;
  if (iVar9 < iVar10) {
    pcVar12 = &cStack_d1 + iVar9;
    for (iVar10 = iVar10 - iVar9; iVar10 != 0; iVar10 = iVar10 + -1) {
      pcVar12 = pcVar12 + 1;
      *pcVar12 = '\0';
    }
  }
LAB_8224a384:
  lVar13 = 0;
  if (iVar4 == 0) {
    iVar4 = param_2 * 0xc + *(int *)(iVar8 + 0x2c);
    uVar3 = *(ushort *)(iVar4 + 2);
    pcVar12 = (char *)(*(int *)(iVar4 + 8) * 0xc + *(int *)(iVar8 + 0x2c));
    if (uVar3 != 0) {
      while (*pcVar12 == '\0') {
        if (*(int *)(pcVar12 + 4) == aiStack_d0[0]) {
          uVar11 = (ulonglong)*(uint *)(iVar4 + 8);
          if (bVar5) {
LAB_8224a420:
            return uVar11 + lVar13;
          }
          lVar7 = FUN_8224a2c0(iVar8,uVar11 + lVar13,param_3);
          if (-1 < (int)lVar7) {
            return lVar7;
          }
        }
        lVar13 = lVar13 + 1;
        pcVar12 = pcVar12 + 0xc;
        if ((int)(uint)uVar3 <= (int)lVar13) {
          return -1;
        }
      }
    }
  }
  else {
    iVar4 = param_2 * 0x28 + *(int *)(iVar8 + 0x2c);
    uVar3 = *(ushort *)(iVar4 + 2);
    pcVar12 = (char *)(*(int *)(iVar4 + 0x24) * 0x28 + *(int *)(iVar8 + 0x2c));
    if (uVar3 != 0) {
      do {
        if (*pcVar12 != '\0') {
          return -1;
        }
        iVar9 = FUN_8224a0c0(pcVar12 + 4,aiStack_d0,0x1f);
        if (iVar9 == 0) {
          uVar11 = (ulonglong)*(uint *)(iVar4 + 0x24);
          if (bVar5) goto LAB_8224a420;
          lVar7 = FUN_8224a2c0(iVar8,uVar11 + lVar13,param_3);
          if (-1 < (int)lVar7) {
            return lVar7;
          }
        }
        lVar13 = lVar13 + 1;
        pcVar12 = pcVar12 + 0x28;
      } while ((int)lVar13 < (int)(uint)uVar3);
    }
  }
  return -1;
}

