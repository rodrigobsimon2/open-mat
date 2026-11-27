// rea decompile_all
// name: FUN_82ccb9e8
// address: 0x82ccb9e8
// body: available
// range: 0x82ccb9e8-0x82ccbbdf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c01ff6c2f3c1dd81dbd71c743edda4fb2f8b9ac5179bb0c4bc955e4e440a8ed
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motiondb_probe/seeds.tsv (sha256 161fb56e5fec87923707d187b50c28ab72b710e08fd8e14d240364e6bbed9a96: 31 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 30 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82ccb9e8(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,undefined4 param_5
            ,undefined4 param_6,int param_7)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  longlong lVar6;
  char cStack00000034;
  char cStack00000035;
  char cStack00000036;
  char cStack00000037;
  char cStack0000003c;
  char cStack0000003d;
  char cStack0000003e;
  char cStack0000003f;
  int local_30 [2];
  char local_28 [16];
  
  iVar3 = DAT_83574a08;
  if ((((param_7 != 0) && (DAT_83574a08 != 0)) && (*(int *)(DAT_83574a08 + 0x17c) != 0)) &&
     (*(int *)(DAT_83574a08 + 0x180) != 0)) {
    pcVar4 = local_28;
    local_28[0] = '\0';
    lVar6 = 7;
    do {
      pcVar4 = pcVar4 + 1;
      *pcVar4 = '\0';
      lVar6 = lVar6 + -1;
    } while (lVar6 != 0);
    cStack00000034 = (char)((uint)param_5 >> 0x18);
    bVar1 = cStack00000034 != '-';
    if (bVar1) {
      local_28[0] = cStack00000034;
    }
    uVar5 = (uint)bVar1;
    cStack00000035 = (char)((uint)param_5 >> 0x10);
    if (cStack00000035 != '-') {
      local_28[bVar1] = cStack00000035;
      uVar5 = uVar5 + 1;
    }
    cStack00000036 = (char)((uint)param_5 >> 8);
    if (cStack00000036 != '-') {
      local_28[uVar5] = cStack00000036;
      uVar5 = uVar5 + 1;
    }
    cStack00000037 = (char)param_5;
    if (cStack00000037 != '-') {
      local_28[uVar5] = cStack00000037;
      uVar5 = uVar5 + 1;
    }
    cStack0000003c = (char)((uint)param_6 >> 0x18);
    if (cStack0000003c != '-') {
      local_28[uVar5] = cStack0000003c;
      uVar5 = uVar5 + 1;
    }
    cStack0000003d = (char)((uint)param_6 >> 0x10);
    if (cStack0000003d != '-') {
      local_28[uVar5] = cStack0000003d;
      uVar5 = uVar5 + 1;
    }
    cStack0000003e = (char)((uint)param_6 >> 8);
    if (cStack0000003e != '-') {
      local_28[uVar5] = cStack0000003e;
      uVar5 = uVar5 + 1;
    }
    cStack0000003f = (char)param_6;
    if (cStack0000003f != '-') {
      local_28[uVar5] = cStack0000003f;
    }
    if (DAT_83577768 != 0) {
      _cStack00000034 = param_5;
      _cStack0000003c = param_6;
      lVar6 = func_0x82cca290(param_1,param_3,param_4);
      if (((int)lVar6 < 0) || (9 < (int)lVar6)) {
        uVar2 = 0;
      }
      else {
        uVar2 = *(undefined4 *)((int)((lVar6 + 0x5fU & 0xffffffff) << 2) + iVar3);
      }
      iVar3 = FUN_82b97448(uVar2,local_28);
      if (((iVar3 != 0) && (*(int *)(iVar3 + 0x18) != 0)) &&
         ((func_0x8223a598(local_30),
          local_30[0] == *(int *)((int)((lVar6 + 99U & 0xffffffff) << 2) + param_1) ||
          ((local_30[0] == *(int *)((int)((lVar6 + 0x65U & 0xffffffff) << 2) + param_1) ||
           (local_30[0] == *(int *)((int)((lVar6 + 0x67U & 0xffffffff) << 2) + param_1))))))) {
        return 1;
      }
    }
  }
  return 0;
}

