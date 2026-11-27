// rea decompile_all
// name: FUN_82d56ae0
// address: 0x82d56ae0
// body: available
// range: 0x82d56ae0-0x82d56e1b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d56ae0(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  uint uVar1;
  int iVar2;
  int iVar4;
  longlong lVar3;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short *psVar10;
  short sVar11;
  float *pfVar12;
  longlong lVar13;
  ulonglong uVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  
  iVar4 = FUN_82efc8e4();
  if ((*(int *)(iVar4 + 0x38) != 0) && (iVar9 = (int)param_3, 0 < iVar9)) {
    uVar1 = *(uint *)(iVar4 + 0xc);
    uVar15 = (ulonglong)uVar1;
    lVar13 = (longlong)(iVar9 / (int)uVar1);
    trapWord(6,uVar15,0);
    trapWord(5,uVar15 & ~(((param_3 & 0x7fffffff) << 1 | (param_3 & 0xffffffff) >> 0x1f) - 1),0xffff
            );
    if (iVar9 / (int)uVar1 < 1) {
      lVar13 = 1;
    }
    lVar3 = ((ulonglong)uVar1 & 0x3fffffff) << 2;
    if (0x3fffffff < uVar1) {
      lVar3 = -1;
    }
    uVar5 = func_0x827a9df0(lVar3);
    iVar2 = (int)((param_2 & 0x3fffffff) << 2);
    *(undefined4 *)(iVar2 + *(int *)(iVar4 + 0x38)) = uVar5;
    if (0 < (int)uVar1) {
      iVar8 = 0;
      uVar17 = uVar15;
      do {
        *(undefined4 *)(*(int *)(iVar2 + *(int *)(iVar4 + 0x38)) + iVar8) = 0;
        iVar8 = iVar8 + 4;
        uVar17 = uVar17 - 1;
      } while (uVar17 != 0);
    }
    uVar17 = 0;
    if (0 < (int)uVar1) {
      trapWord(6,uVar15,0);
      uVar14 = param_3 - (longlong)(iVar9 / (int)uVar1) * (longlong)(int)uVar1;
      trapWord(5,uVar15 & ~(((param_3 & 0x7fffffff) << 1 | (param_3 & 0xffffffff) >> 0x1f) - 1),
               0xffff);
      iVar8 = 0;
      do {
        iVar7 = *(int *)(iVar2 + *(int *)(iVar4 + 0x38));
        uVar16 = (((~(uVar14 ^ uVar17) & 0xffffffff) >> 0x1f) + (ulonglong)(uVar14 <= uVar17) & 1) +
                 lVar13;
        iVar6 = func_0x8236b478((uVar16 & 0x3ffffff) << 6,8,0);
        *(int *)(iVar7 + iVar8) = iVar6;
        if (iVar6 != 0) {
          iVar7 = func_0x8236c5b8(*(undefined4 *)(*(int *)(iVar2 + *(int *)(iVar4 + 0x38)) + iVar8),
                                  0,0,0);
          if (0 < (int)uVar16) {
            pfVar12 = (float *)(iVar7 + -4);
            do {
              pfVar12[1] = DAT_83336bd0;
              pfVar12[2] = DAT_83336bd4;
              pfVar12[3] = DAT_83336bd8;
              pfVar12[4] = (float)(longlong)((int)DAT_83336c12 << 1 | (int)DAT_83336c10);
              pfVar12[5] = DAT_83336be0;
              pfVar12[6] = DAT_83336be4;
              pfVar12[7] = DAT_83336be8;
              pfVar12[8] = (float)(longlong)((int)DAT_83336c16 << 1 | (int)DAT_83336c14);
              pfVar12[9] = DAT_83336bf0;
              pfVar12[10] = DAT_83336bf4;
              pfVar12[0xb] = DAT_83336bf8;
              pfVar12[0xc] = (float)(longlong)((int)DAT_83336c1a << 1 | (int)DAT_83336c18);
              pfVar12[0xd] = DAT_83336c00;
              pfVar12[0xe] = DAT_83336c04;
              pfVar12[0xf] = DAT_83336c08;
              pfVar12 = pfVar12 + 0x10;
              *pfVar12 = (float)(longlong)((int)DAT_83336c1e << 1 | (int)DAT_83336c1c);
              uVar16 = uVar16 - 1;
            } while (uVar16 != 0);
          }
          func_0x8236b540(*(undefined4 *)(*(int *)(iVar2 + *(int *)(iVar4 + 0x38)) + iVar8));
        }
        uVar17 = uVar17 + 1;
        iVar8 = iVar8 + 4;
      } while ((int)uVar17 < (int)uVar1);
    }
    iVar8 = *(int *)(iVar4 + 0x3c);
    uVar17 = (ulonglong)(param_3 != (longlong)(iVar9 / (int)uVar1) * (longlong)(int)uVar1) + lVar13;
    lVar13 = (uVar17 & 0x1fffffff) << 3;
    trapWord(6,uVar15,0);
    trapWord(5,uVar15 & ~(((param_3 & 0x7fffffff) << 1 | (param_3 & 0xffffffff) >> 0x1f) - 1),0xffff
            );
    iVar7 = func_0x8236b550(lVar13,8,1,0);
    *(int *)(iVar2 + iVar8) = iVar7;
    if (iVar7 != 0) {
      iVar8 = func_0x8236c608(*(undefined4 *)(iVar2 + *(int *)(iVar4 + 0x3c)),0,lVar13,0);
      lVar13 = (uVar17 & 0x3fffffff) << 2;
      if (0 < (int)lVar13) {
        psVar10 = (short *)(iVar8 + -2);
        sVar11 = 0;
        do {
          psVar10 = psVar10 + 1;
          *psVar10 = sVar11;
          lVar13 = lVar13 + -1;
          sVar11 = sVar11 + 1;
        } while (lVar13 != 0);
      }
      func_0x8236b600(*(undefined4 *)(iVar2 + *(int *)(iVar4 + 0x3c)));
    }
    *(int *)(*(int *)(iVar4 + 0x1c) + iVar2) = iVar9;
  }
  return;
}

