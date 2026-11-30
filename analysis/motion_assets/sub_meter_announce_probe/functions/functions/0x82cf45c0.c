// rea decompile_all
// name: FUN_82cf45c0
// address: 0x82cf45c0
// body: available
// range: 0x82cf45c0-0x82cf480b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf45c0(void)

{
  int iVar1;
  float fVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  double dVar6;
  
  iVar3 = FUN_82efc908();
  iVar1 = (int)((*(float *)(iVar3 + 0x34) + *(float *)(iVar3 + 0x30) + *(float *)(iVar3 + 0x2c) +
                 *(float *)(iVar3 + 0x3c) + *(float *)(iVar3 + 0x38) + *(float *)(iVar3 + 0x28) +
                *(float *)(iVar3 + 0x24) + *(float *)(iVar3 + 0x20) + *(float *)(iVar3 + 0x1c) +
                *(float *)(iVar3 + 0x14) + *(float *)(iVar3 + 0xc)) -
               (*(float *)(iVar3 + 0x50) + *(float *)(iVar3 + 0x4c) + *(float *)(iVar3 + 0x48) +
                *(float *)(iVar3 + 0x58) + *(float *)(iVar3 + 0x54) + *(float *)(iVar3 + 0x44) +
               *(float *)(iVar3 + 0x18) + *(float *)(iVar3 + 0x10)));
  *(int *)(iVar3 + 0x94) = iVar1;
  if (iVar1 < 0x65) {
    if (-0x65 < iVar1) goto LAB_82cf46a0;
    uVar5 = 0xffffff9c;
  }
  else {
    uVar5 = 100;
  }
  *(undefined4 *)(iVar3 + 0x94) = uVar5;
LAB_82cf46a0:
  fVar2 = *(float *)(iVar3 + 0x70);
  *(float *)(iVar3 + 0x70) = *(float *)(iVar3 + 0x68);
  *(float *)(iVar3 + 0x78) = *(float *)(iVar3 + 0x68) - fVar2;
  *(float *)(iVar3 + 0x7c) = *(float *)(iVar3 + 0x6c) - *(float *)(iVar3 + 0x74);
  *(float *)(iVar3 + 0x74) = *(float *)(iVar3 + 0x6c);
  iVar1 = DAT_8344ac98;
  if (DAT_8344ac98 != 0) {
    func_0x82b8a108(DAT_8344ac98,*(undefined4 *)(iVar3 + 0x94));
    if ((*(int *)(DAT_83574a08 + 0x17c) != 0) && (*(int *)(DAT_83574a08 + 0x180) != 0)) {
      iVar4 = func_0x82b9a478(*(int *)(DAT_83574a08 + 0x17c),0);
      fVar2 = *(float *)(iVar3 + 0x78);
      if (iVar4 == 0) {
        if ((fVar2 <= 0.0) && (*(float *)(iVar3 + 0x7c) <= 0.0)) {
          return;
        }
        dVar6 = 100.0;
        func_0x8324bda4(iVar1);
        *(int *)(iVar1 + 0x4328) = (int)(fVar2 * 100.0);
        *(undefined4 *)(iVar1 + 0x1c) = 0;
        func_0x8324bdb4(iVar1);
        fVar2 = *(float *)(iVar3 + 0x7c);
        func_0x8324bda4(iVar1);
        *(int *)(iVar1 + 0x435c) = (int)((double)fVar2 * dVar6);
      }
      else {
        if ((fVar2 <= 0.0) && (*(float *)(iVar3 + 0x7c) <= 0.0)) {
          return;
        }
        dVar6 = 100.0;
        func_0x8324bda4(iVar1);
        *(int *)(iVar1 + 0x435c) = (int)(fVar2 * 100.0);
        *(undefined4 *)(iVar1 + 0x1c) = 0;
        func_0x8324bdb4(iVar1);
        fVar2 = *(float *)(iVar3 + 0x7c);
        func_0x8324bda4(iVar1);
        *(int *)(iVar1 + 0x4328) = (int)((double)fVar2 * dVar6);
      }
      *(undefined4 *)(iVar1 + 0x1c) = 0;
      func_0x8324bdb4(iVar1);
    }
  }
  return;
}

