// rea decompile_all
// name: FUN_82cedb40
// address: 0x82cedb40
// body: available
// range: 0x82cedb40-0x82cedd9b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cedb40(void)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  longlong lVar4;
  int *piVar5;
  ulonglong uVar6;
  longlong lVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  int local_60 [24];
  
  puVar2 = (uint *)FUN_82efc8f8();
  *(undefined4 *)(*puVar2 + 0x3d84) = 1;
  uVar9 = 0;
  *(float *)(*puVar2 + 0x3d18) = -(DAT_833c80f0 * DAT_8333a044 - *(float *)(*puVar2 + 0x3d18));
  uVar1 = *puVar2;
  if (*(float *)(uVar1 + 0x3d18) <= 0.0) {
    *(undefined4 *)(uVar1 + 0x3d14) = 0;
    *(undefined4 *)(uVar1 + 0x3d10) = 0x3ed;
    if ((DAT_83574900 == 0xd) || (DAT_83574900 == 0x15)) {
      func_0x82b7dc78(0x40c3880000000000,*puVar2);
      FUN_82b7b7e8(*puVar2);
      FUN_82bc2a88(*puVar2);
      func_0x82b43c78((ulonglong)*puVar2 + 0x350);
      func_0x82b43c78((ulonglong)*puVar2 + 0x1d68);
      uVar1 = *puVar2;
      *(undefined4 *)(uVar1 + 0x3784) = 0;
      *(undefined4 *)(uVar1 + 0x3788) = 0;
      uVar1 = *puVar2;
      *(undefined4 *)(uVar1 + 0x388c) = 0;
      *(undefined4 *)(uVar1 + 0x3888) = 0;
    }
    (**(code **)(*(int *)*puVar2 + 0x18))();
    local_60[0] = 0;
    piVar5 = local_60;
    local_60[1] = 1;
    lVar4 = 2;
    uVar8 = 0x3ff0000000000000;
    do {
      iVar3 = *piVar5;
      if ((-1 < iVar3) && (iVar3 < 10)) {
        uVar6 = (ulonglong)*(uint *)((iVar3 + 0x5f) * 4 + *puVar2);
        if (uVar6 != 0) {
          lVar7 = uVar6 + 0xef0;
          if (lVar7 != 0) {
            func_0x82c75be8(lVar7,uVar6,0);
            FUN_82c73d08(lVar7);
            func_0x82c8bf50(uVar9,uVar8,uVar6);
            if ((((DAT_83574928 == 4) && (DAT_83574900 == 0xe)) && (DAT_8344ad8c != (int *)0x0)) &&
               (*DAT_8344ad8c != 0)) {
              *(undefined4 *)(*DAT_8344ad8c + 0x1c0) = 0;
            }
            iVar3 = func_0x82c8be48(uVar6);
            if (iVar3 != 0) {
              lVar7 = func_0x82c8be48(uVar6);
              func_0x82e62060(lVar7 + 0x120);
            }
          }
        }
      }
      lVar4 = lVar4 + -1;
      piVar5 = piVar5 + 1;
    } while (lVar4 != 0);
    if (DAT_8344add0 != 0) {
      func_0x82bdec70(DAT_8344add0,1);
    }
    uVar6 = func_0x82b7baa8(*puVar2,0);
    if ((uVar6 & 0xffffffff) != 0) {
      func_0x82ba8618(uVar9,uVar6,uVar6 + 0x6130);
      func_0x82cb9fc8(uVar6);
    }
    *(undefined4 *)(*puVar2 + 0x3d18) = 0x42700000;
  }
  return 0;
}

