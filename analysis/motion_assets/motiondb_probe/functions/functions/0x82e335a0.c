// rea decompile_all
// name: FUN_82e335a0
// address: 0x82e335a0
// body: available
// range: 0x82e335a0-0x82e33847 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c01ff6c2f3c1dd81dbd71c743edda4fb2f8b9ac5179bb0c4bc955e4e440a8ed
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motiondb_probe/seeds.tsv (sha256 161fb56e5fec87923707d187b50c28ab72b710e08fd8e14d240364e6bbed9a96: 31 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 30 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined8 FUN_82e335a0(undefined8 param_1,ulonglong param_2)

{
  byte bVar1;
  byte bVar2;
  undefined4 uVar3;
  int iVar5;
  int iVar6;
  ulonglong uVar4;
  uint uVar7;
  char cVar10;
  undefined4 *puVar8;
  undefined2 uVar9;
  int *piVar11;
  undefined8 uVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  undefined8 local_d0;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined8 local_c0 [2];
  undefined1 auStack_b0 [176];
  
  FUN_82efc8f8();
  if ((param_2 & 0xffffffff) != 0) {
    piVar11 = (int *)param_2;
    iVar5 = (**(code **)(*piVar11 + 0xbc))(param_2);
    if ((((-1 < iVar5) && (iVar5 < 10)) &&
        (iVar5 = *(int *)((iVar5 + 0x5f) * 4 + DAT_83574a08), iVar5 != 0)) &&
       (iVar6 = func_0x82ea1808(param_2), uVar3 = DAT_83576fd8, iVar6 != 0)) {
      local_c8 = 0xe;
      local_c4 = 0xf;
      local_d0 = 0xc0000000d;
      uVar4 = func_0x82edaa48(DAT_83576fd8,4,0x25,param_2 + 0x5638,0,0);
      uVar7 = func_0x822e9cb8(iVar5 + 0xdb4,
                              *(undefined4 *)
                               ((int)&local_d0 + ((uint)((uVar4 & 0xffffffff) << 3) ^ 8) + 4));
      uVar4 = func_0x822e9cb8(param_2 + 0xdb4,
                              *(undefined4 *)((int)&local_d0 + (int)((uVar4 & 0xffffffff) << 3)));
      bVar1 = *(byte *)(iVar5 + 0xdc5);
      bVar2 = *(byte *)(piVar11 + 0x371);
      dVar13 = (double)func_0x82edbfd8(DAT_83576fd0,0x2b7);
      dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,0x2b8);
      dVar15 = (double)func_0x82edbfd8(DAT_83576fd0,0x2b9);
      local_d0 = (ulonglong)bVar1;
      dVar16 = (double)func_0x82edbfd8(DAT_83576fd0,0x2ba);
      uVar12 = 0;
      dVar13 = (double)((float)((double)(longlong)local_d0 * dVar15 -
                               (double)(float)(dVar16 * (double)bVar2)) +
                       (float)((double)uVar7 * dVar13 -
                              (double)(float)((double)(uVar4 & 0xffffffff) * dVar14)));
      local_d0 = uVar4 & 0xffffffff;
      FUN_82efcac0(auStack_b0,iVar6 + 0x158,0x50,bVar2);
      cVar10 = func_0x82904660(auStack_b0);
      if ((cVar10 != '\0') &&
         (puVar8 = (undefined4 *)func_0x82b9c8a8(param_2,auStack_b0), puVar8 != (undefined4 *)0x0))
      {
        local_c0[0] = *(undefined8 *)(iVar6 + 0x1fc);
        iVar5 = FUN_82ef1920(DAT_83577768,local_c0,*puVar8,piVar11[0x1c92]);
        if (iVar5 != 0) {
          local_d0 = CONCAT17(*(undefined1 *)(iVar5 + 0xe),
                              CONCAT16(*(undefined1 *)(iVar5 + 0xf),(int6)local_d0)) &
                     0xffff0000ffffffff;
          uVar12 = FUN_82efe768(&local_d0);
        }
      }
      uVar9 = func_0x82c5d490(param_2);
      iVar5 = func_0x82eddc18(uVar3,4,0x24,uVar9,uVar12,param_2,0);
      if ((float)((double)(longlong)iVar5 + dVar13) <= (float)(longlong)*(int *)(iVar6 + 0x94)) {
        return 1;
      }
    }
  }
  return 0;
}

