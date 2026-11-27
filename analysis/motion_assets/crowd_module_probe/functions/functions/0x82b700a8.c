// rea decompile_all
// name: FUN_82b700a8
// address: 0x82b700a8
// body: available
// range: 0x82b700a8-0x82b70317 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b700a8(void)

{
  char cVar1;
  char cVar2;
  short sVar3;
  char *pcVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  bool bVar9;
  int iVar10;
  int iVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  int iVar14;
  undefined4 *puVar15;
  int iVar16;
  undefined4 *puVar17;
  
  iVar10 = FUN_82efc8d4();
  if (*(int *)(iVar10 + 0x17c) != 0) {
    iVar14 = 0;
    uVar6 = *(uint *)(iVar10 + 0x43938);
    iVar7 = *(int *)((int)(((ulonglong)uVar6 + 0x6b & 0xffffffff) << 2) + iVar10);
    if (0 < *(int *)(iVar10 + 0x31be8)) {
      puVar15 = (undefined4 *)(iVar10 + 0x31bf4);
      do {
        pcVar4 = (char *)*puVar15;
        bVar9 = false;
        iVar11 = *(int *)((int)((0x10e4c - (ulonglong)uVar6 & 0xffffffff) << 2) + iVar10);
        sVar3 = *(short *)(pcVar4 + 0x94);
        iVar5 = *(int *)(iVar11 + 0x90);
        if ((iVar5 != 0) &&
           ((*(uint *)(((int)sVar3 >> 5) * 4 + iVar5) >> ((int)sVar3 & 0x1fU) & 1) != 0)) {
          bVar9 = true;
        }
        iVar5 = *(int *)(iVar11 + 0x8c);
        if ((((iVar5 != 0) &&
             ((*(uint *)(((int)sVar3 >> 5) * 4 + iVar5) >> ((int)sVar3 & 0x1fU) & 1) != 0)) ||
            (bVar9)) || (iVar7 != 0)) {
          cVar1 = *pcVar4;
          uVar13 = (ulonglong)cVar1;
          if ((-1 < cVar1) && (cVar1 < '\x14')) {
            if (((uint)*(ushort *)(pcVar4 + 8) & *(uint *)(iVar10 + 0x43940)) ==
                (uint)*(ushort *)(pcVar4 + 10)) {
              uVar12 = uVar13 + 0xd98f;
              if (pcVar4[1] != '\0') {
                uVar12 = uVar13 + 0xd9a3;
              }
              iVar5 = *(int *)((int)((uVar12 & 0xffffffff) << 2) + iVar10);
              if (iVar5 != 0) {
                puVar17 = (undefined4 *)(iVar10 + 0x4393c);
                uVar8 = *(undefined4 *)
                         ((int)((uVar13 + (uVar13 & 0x7fffffff) * 2 & 0xffffffff) << 2) + iVar10 +
                         0x366dc);
                iVar11 = func_0x82be03b8(*(undefined4 *)(iVar10 + 0x4393c),
                                         *(undefined4 *)(pcVar4 + 0x10));
                if (iVar11 != 0) {
                  cVar1 = pcVar4[4];
                  cVar2 = pcVar4[3];
                  iVar11 = func_0x82be03b8(*puVar17,*(undefined4 *)(pcVar4 + 0x10));
                  iVar11 = (int)((float)(longlong)*(int *)(iVar11 + 0x2d8) *
                                *(float *)(iVar11 + 0x2e4));
                  iVar16 = (int)cVar2;
                  if (iVar11 < cVar2) {
                    iVar16 = iVar11;
                  }
                  if ((cVar1 < iVar16) && (-1 < *(int *)(pcVar4 + 0x18))) {
                    func_0x82be0900((double)(float)((double)(longlong)(iVar16 - cVar1) /
                                                   (double)(longlong)iVar16),*puVar17,pcVar4,iVar5,
                                    uVar8);
                  }
                  else {
                    func_0x82be0708(*puVar17,pcVar4,iVar5,uVar8,0);
                  }
                }
              }
            }
          }
        }
        iVar14 = iVar14 + 1;
        puVar15 = puVar15 + 0x11;
      } while (iVar14 < *(int *)(iVar10 + 0x31be8));
    }
  }
  return;
}

