// rea decompile_all
// name: FUN_82b73f18
// address: 0x82b73f18
// body: available
// range: 0x82b73f18-0x82b740e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b73f18(void)

{
  char cVar1;
  short sVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  int iVar12;
  int *piVar13;
  
  iVar8 = FUN_82efc8ec();
  if (*(int *)(iVar8 + 0x17c) != 0) {
    iVar12 = 0;
    uVar5 = *(uint *)(iVar8 + 0x43938);
    iVar6 = *(int *)((int)(((ulonglong)uVar5 + 0x6b & 0xffffffff) << 2) + iVar8);
    if (0 < *(int *)(iVar8 + 0x1664)) {
      piVar13 = (int *)(iVar8 + 0x30470);
      iVar9 = DAT_833c80c0;
      do {
        iVar7 = *(int *)((int)((0x10e4a - (ulonglong)uVar5 & 0xffffffff) << 2) + iVar8);
        iVar3 = *(int *)(iVar7 + 0x90);
        pcVar4 = *(char **)(*piVar13 * 0x30 + iVar8 + 0x1670);
        sVar2 = *(short *)(pcVar4 + 0x94);
        if ((((iVar3 != 0) &&
             ((*(uint *)(((int)sVar2 >> 5) * 4 + iVar3) >> ((int)sVar2 & 0x1fU) & 1) != 0)) ||
            ((iVar3 = *(int *)(iVar7 + 0x8c), iVar3 != 0 &&
             ((*(uint *)(((int)sVar2 >> 5) * 4 + iVar3) >> ((int)sVar2 & 0x1fU) & 1) != 0)))) ||
           (iVar6 != 0)) {
          cVar1 = *pcVar4;
          uVar11 = (ulonglong)cVar1;
          if (((-1 < cVar1) && (cVar1 < '\x14')) &&
             ((iVar9 == 0x1e ||
              (((iVar9 == 0x19 ||
                (((uint)*(ushort *)(pcVar4 + 8) & *(uint *)(iVar8 + 0x43940)) ==
                 (uint)*(ushort *)(pcVar4 + 10))) || (iVar6 != 0)))))) {
            uVar10 = uVar11 + 0xd92a;
            if (pcVar4[1] != '\0') {
              uVar10 = uVar11 + 0xd93e;
            }
            iVar3 = *(int *)((int)((uVar10 & 0xffffffff) << 2) + iVar8);
            if (iVar3 != 0) {
              func_0x82be0708(*(undefined4 *)(iVar8 + 0x4393c),pcVar4,iVar3,
                              *(undefined4 *)
                               ((int)((uVar11 + (uVar11 & 0x7fffffff) * 2 & 0xffffffff) << 2) +
                                iVar8 + 0x36548),0);
              iVar9 = DAT_833c80c0;
            }
          }
        }
        iVar12 = iVar12 + 1;
        piVar13 = piVar13 + 1;
      } while (iVar12 < *(int *)(iVar8 + 0x1664));
    }
  }
  return;
}

