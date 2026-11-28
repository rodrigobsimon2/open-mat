// rea decompile_all
// name: FUN_82d4fcd0
// address: 0x82d4fcd0
// body: available
// range: 0x82d4fcd0-0x82d50053 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 201db6aba16643c94bcfba3be3db7e63d1b26e78c7ff87a06b73b1676c31e01c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure6_probe/seeds.tsv (sha256 2b68eec111438a1e559b43eaea7b1b6f168fb0f96a2d825a22a18574ba5c1339: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d4fcd0(undefined8 param_1,ulonglong param_2)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar9;
  int iVar10;
  ulonglong uVar8;
  int *piVar11;
  int iVar12;
  int iVar13;
  longlong lVar14;
  uint uVar15;
  byte *pbVar16;
  uint uVar17;
  uint uVar18;
  longlong lVar19;
  undefined1 auStack_70 [112];
  
  uVar9 = FUN_82efc8f8();
  if ((param_2 & 0xffffffff) != 0) {
    uVar17 = 0;
    lVar14 = param_2 + 0x28;
    iVar10 = 0;
    lVar19 = 0x1b;
    do {
      if (iVar10 != 0xe) {
        puVar2 = (undefined4 *)lVar14;
        puVar2[-6] = 0;
        puVar2[-5] = 0;
        puVar2[-4] = 0;
        puVar2[-3] = 0;
        puVar2[-2] = 0x3f800000;
        puVar2[-1] = 0x3f800000;
        *puVar2 = 0x3f800000;
        puVar2[1] = 0x3f800000;
        puVar2[2] = 0;
      }
      uVar7 = DAT_835749f0;
      iVar10 = iVar10 + 1;
      lVar14 = lVar14 + 0x30;
      lVar19 = lVar19 + -1;
    } while (lVar19 != 0);
    iVar10 = func_0x8224a5b8(DAT_835749f0,0xffffffff8214f058,auStack_70);
    if ((iVar10 != 0) && (uVar8 = func_0x8224c598(uVar7,auStack_70,0), (uVar8 & 0xffffffff) != 0)) {
      piVar11 = (int *)func_0x82249e18();
      func_0x8224bc88(DAT_835749f0,uVar8);
      if ((*piVar11 == 0x10000) && (uVar9 < (uint)piVar11[8])) {
        iVar10 = (piVar11[3] + 8) * 4;
        cVar1 = *(char *)((int)piVar11 + uVar9 + iVar10);
        if (cVar1 != '\0') {
          iVar13 = 0;
          iVar12 = 0;
          iVar3 = piVar11[5] * 4 + piVar11[4] + iVar10;
          iVar4 = piVar11[6] * 8 + iVar3;
          uVar18 = 0;
          uVar15 = 0;
          if (1 < (int)uVar9) {
            do {
              iVar5 = uVar15 + iVar10;
              iVar6 = uVar15 + iVar10 + 1;
              uVar15 = uVar15 + 2;
              iVar13 = (uint)*(byte *)((int)piVar11 + iVar5) + iVar13;
              iVar12 = (uint)*(byte *)((int)piVar11 + iVar6) + iVar12;
            } while (uVar15 < uVar9 - 1);
          }
          if (uVar15 < uVar9) {
            uVar18 = (uint)*(byte *)((int)piVar11 + uVar15 + iVar10);
          }
          if (cVar1 != '\0') {
            pbVar16 = (byte *)((int)piVar11 +
                              (iVar13 + iVar12 + uVar18) * 4 + piVar11[4] + iVar10 + 3);
            do {
              iVar12 = (int)param_2;
              if (pbVar16[-1] != 0xff) {
                *(float *)((uint)pbVar16[-2] * 0x30 + iVar12 + 0x10) =
                     (float)(longlong)*(short *)((int)piVar11 + (uint)pbVar16[-1] * 8 + iVar3) *
                     0.01;
                *(float *)((uint)pbVar16[-2] * 0x30 + iVar12 + 0x14) =
                     (float)(longlong)*(short *)((int)piVar11 + (uint)pbVar16[-1] * 8 + iVar3 + 2) *
                     0.01;
                *(float *)((uint)pbVar16[-2] * 0x30 + iVar12 + 0x18) =
                     (float)(longlong)*(short *)((int)piVar11 + (uint)pbVar16[-1] * 8 + iVar3 + 4) *
                     0.01;
              }
              if (*pbVar16 != 0xff) {
                *(float *)((uint)pbVar16[-2] * 0x30 + iVar12 + 0x20) =
                     (float)*(byte *)((int)piVar11 + (uint)*pbVar16 * 4 + iVar4) * 0.01;
                *(float *)((uint)pbVar16[-2] * 0x30 + iVar12 + 0x24) =
                     (float)*(byte *)((int)piVar11 + (uint)*pbVar16 * 4 + iVar4 + 1) * 0.01;
                *(float *)((uint)pbVar16[-2] * 0x30 + iVar12 + 0x28) =
                     (float)*(byte *)((int)piVar11 + (uint)*pbVar16 * 4 + iVar4 + 2) * 0.01;
                *(float *)((uint)pbVar16[-2] * 0x30 + iVar12 + 0x2c) =
                     (float)*(byte *)((int)piVar11 + (uint)*pbVar16 * 4 + iVar4 + 3) * 0.01;
              }
              uVar17 = uVar17 + 1;
              pbVar16 = pbVar16 + 4;
            } while (uVar17 < *(byte *)((int)piVar11 + uVar9 + iVar10));
          }
        }
        return 1;
      }
    }
  }
  return 0;
}

