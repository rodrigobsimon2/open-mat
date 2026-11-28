// rea decompile_all
// name: FUN_82cedea0
// address: 0x82cedea0
// body: available
// range: 0x82cedea0-0x82cee0ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cedea0(void)

{
  int *piVar1;
  char cVar3;
  int iVar2;
  undefined8 uVar4;
  int *piVar5;
  int iVar6;
  longlong lVar7;
  
  piVar1 = (int *)FUN_82efc908();
  *(uint *)(*piVar1 + 0x3d70) = *(uint *)(*piVar1 + 0x3d70) & 0xfffff7ff;
  iVar2 = DAT_8344ac48;
  if (DAT_8344ac48 == 0) {
    iVar2 = *piVar1;
    *(undefined4 *)(iVar2 + 0x3d14) = 0;
  }
  else {
    piVar1[7] = 0;
    piVar1[8] = 0;
    piVar1[9] = 0;
    piVar1[6] = -1;
    piVar5 = piVar1 + 9;
    lVar7 = 10;
    do {
      piVar5 = piVar5 + 1;
      *piVar5 = -1;
      lVar7 = lVar7 + -1;
    } while (lVar7 != 0);
    if (*(int **)(*piVar1 + 0x3e28) != (int *)0x0) {
      (**(code **)(**(int **)(*piVar1 + 0x3e28) + 0x24))();
    }
    func_0x82b3f108(iVar2);
    if (cRam83574945 == '\x1f') {
      uVar4 = 3;
LAB_82cedf6c:
      func_0x82b41618(iVar2,piVar1 + 10,uVar4);
    }
    else {
      if (cRam83574945 == ' ') {
        uVar4 = 4;
        goto LAB_82cedf6c;
      }
      if (cRam83574945 == '!') {
        uVar4 = 5;
        goto LAB_82cedf6c;
      }
    }
    iVar6 = 0;
    iVar2 = 0;
    piVar5 = piVar1 + 10;
    do {
      if (*piVar5 == -1) break;
      iVar2 = iVar2 + 1;
      iVar6 = iVar6 + 1;
      piVar5 = piVar5 + 1;
    } while (iVar2 < 10);
    piVar1[7] = iVar6;
    iVar2 = *piVar1;
    *(undefined4 *)(iVar2 + 0x3d14) = 0;
    if (iVar6 != 0) {
      *(undefined4 *)(iVar2 + 0x3d10) = 0x7d1;
      *(float *)(*piVar1 + 0x3d18) = DAT_833c80f0 * DAT_8333a044 * 2.0;
      goto LAB_82cee010;
    }
  }
  *(undefined4 *)(iVar2 + 0x3d10) = 0x7d3;
LAB_82cee010:
  piVar1[0x16] = 0;
  if ((iRam8335e8ac != 0) && (cVar3 = func_0x82ee8980(DAT_83574a00), cVar3 == '\v')) {
    if (((int)(*(ushort *)(iRam8335e8ac + 0xa4) >> 4 & 0xf) <= (int)cRam83574944) &&
       (iVar2 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x26), iVar2 != 0)) {
      (**(code **)(*DAT_83574a14 + 0x8c))(DAT_83574a14,0x26,0);
    }
  }
  return 0;
}

