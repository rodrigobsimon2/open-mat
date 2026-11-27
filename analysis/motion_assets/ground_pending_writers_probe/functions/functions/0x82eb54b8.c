// rea decompile_all
// name: FUN_82eb54b8
// address: 0x82eb54b8
// body: available
// range: 0x82eb54b8-0x82eb5747 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 529f524722dbab06ec36f21c643d05da7dbcbef2cc9c2b2c4bd9883fe7aa10e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_pending_writers_probe/seeds.tsv (sha256 559ba5c3030904fb7ac322df8819dddad5ffa6987ae2acfcf49e7efa7b66c325: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_82eb54b8(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  int iVar2;
  char cVar4;
  int iVar3;
  double dVar5;
  undefined1 auStack_108 [24];
  int local_f0 [20];
  undefined1 auStack_a0 [16];
  undefined8 local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined1 auStack_58 [88];
  
  iVar2 = FUN_82efc904();
  if (*(int *)(iVar2 + 0x664) == 1) {
    return false;
  }
  FUN_82efcac0(&local_90,param_2,0x50);
  func_0x82b9cb50(auStack_a0,iVar2,&local_90,0,0);
  iVar3 = iVar2 + 0x65a0;
  cVar4 = func_0x82904660(iVar3);
  bVar1 = false;
  if (cVar4 == '\0') {
    iVar3 = iVar2 + 0x74f0;
    cVar4 = func_0x82904660(iVar3);
    if (cVar4 == '\0') goto LAB_82eb55a8;
    FUN_82efcac0(auStack_108,iVar2 + 0x6168,0x18);
    cVar4 = func_0x82b97cc0(param_2,*(undefined8 *)(iVar2 + 0x6130),*(undefined8 *)(iVar2 + 0x6138),
                            *(undefined8 *)(iVar2 + 0x6140),*(undefined8 *)(iVar2 + 0x6148),
                            *(undefined8 *)(iVar2 + 0x6150),*(undefined8 *)(iVar2 + 0x6158),
                            *(undefined8 *)(iVar2 + 0x6160));
    if (cVar4 == '\0') goto LAB_82eb55a8;
  }
  FUN_82efcac0(param_2,iVar3,0x50);
  *(undefined4 *)(iVar3 + 0xc) = 0xffffffff;
  *(undefined4 *)(iVar3 + 4) = 0;
LAB_82eb55a8:
  iVar3 = func_0x82eb4f78(iVar2,0);
  if ((iVar3 == 0) || (*(int *)(iVar2 + 0x74d0) != 0)) {
    if (*(int *)(iVar2 + 0x74d0) != 0) {
      local_f0[2] = 0;
      local_f0[3] = 0xffffffff;
      local_f0[5] = 0;
      local_f0[6] = 0;
      local_f0[1] = 1;
      dVar5 = 0.0;
      local_f0[4] = 0;
      local_f0[8] = 8;
      local_f0[7] = 0;
      local_f0[9] = 1;
      local_f0[10] = 0;
      local_f0[0] = DAT_83541e2c;
      local_f0[0xb] = 0xffffffff;
      local_f0[0xc] = 0;
      local_f0[0xd] = 0;
      local_f0[0xe] = 0;
      local_f0[0xf] = 0xffffffff;
      local_f0[0x10] = 0xffffffff;
      local_f0[0x11] = 0xffffffff;
      local_f0[0x12] = 0;
      local_f0[0x13] = 0;
      FUN_82efcac0(auStack_108,auStack_58,0x18);
      cVar4 = func_0x82b7be60(local_f0,local_90,local_88,local_80,local_78,local_70,local_68,
                              local_60);
      if ((cVar4 != '\0') && (cVar4 = func_0x82904660(local_f0), cVar4 != '\0')) {
        FUN_82efcac0(param_2,local_f0,0x50);
        *(float *)(iVar2 + 0x74d8) = (float)dVar5;
        *(undefined4 *)(iVar2 + 0x74d0) = 0;
      }
    }
  }
  else {
    if ((((int *)param_2)[1] != 1) || (*(int *)param_2 != DAT_83541e2c)) {
      bVar1 = true;
    }
    if (bVar1) {
      func_0x82c21c10(local_f0,param_2,DAT_83541e28);
      func_0x82e05980(DAT_83532e90);
    }
  }
  FUN_82efcac0(auStack_108,auStack_58,0x18);
  cVar4 = func_0x82b7be60(param_2,local_90,local_88,local_80,local_78,local_70,local_68,local_60);
  return cVar4 != '\0';
}

