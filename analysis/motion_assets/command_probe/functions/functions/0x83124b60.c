// rea decompile_all
// name: FUN_83124b60
// address: 0x83124b60
// body: available
// range: 0x83124b60-0x83124f7f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 21a0dd0f6d7ec10e9c25d85673df10625779410bb862ec5e7dd15ed52678838a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/command_probe/seeds.tsv (sha256 99725935852a0fad2251f924db61ffe89653eea32474037669ad1b602bf17304: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_83124b60(undefined8 param_1,ulonglong param_2,longlong param_3,int param_4)

{
  ulonglong uVar1;
  int iVar2;
  char *pcVar3;
  char local_11f [16];
  undefined1 local_10f;
  undefined1 local_10e;
  undefined1 auStack_10d [14];
  undefined1 local_ff;
  undefined1 local_fe;
  undefined1 auStack_fd [14];
  undefined1 local_ef;
  undefined1 local_ee;
  undefined1 auStack_ed [14];
  undefined1 local_df;
  undefined1 local_de;
  undefined1 auStack_dd [14];
  undefined1 local_cf;
  undefined1 local_ce;
  undefined1 auStack_cd [14];
  undefined1 local_bf;
  undefined1 local_be;
  undefined1 auStack_bd [14];
  undefined1 local_af;
  undefined1 local_ae;
  undefined1 auStack_ad [14];
  undefined1 local_9f;
  undefined1 local_9e;
  undefined1 auStack_9d [14];
  undefined1 local_8f;
  undefined1 local_8e;
  undefined1 auStack_8d [14];
  undefined1 local_7f;
  undefined1 local_7e;
  undefined1 auStack_7d [14];
  undefined1 local_6f;
  undefined1 local_6e;
  undefined1 auStack_6d [14];
  undefined1 local_5f;
  undefined1 local_5e;
  undefined1 auStack_5d [14];
  undefined1 local_4f;
  undefined1 local_4e;
  undefined1 auStack_4d [14];
  undefined1 local_3f;
  undefined1 local_3e;
  undefined1 auStack_3d [14];
  undefined1 local_2f;
  undefined1 local_2e;
  undefined1 auStack_2d [45];
  
  FUN_82efc90c();
  if ((DAT_83574928 == 8) || (iVar2 = DAT_83574a08, DAT_83574928 == 9)) {
    iVar2 = 0;
  }
  if ((((-1 < (int)param_3) && ((int)param_3 < 10)) &&
      (iVar2 = *(int *)((int)((param_3 + 0x5fU & 0xffffffff) << 2) + iVar2), iVar2 != 0)) &&
     ((-1 < (int)param_2 && (iVar2 = *(int *)(iVar2 + 0x7248), iVar2 != 0)))) {
    local_11f[0] = 'A';
    local_11f[1] = 0;
    FUN_82efca20(local_11f + 2,0,0xd);
    local_10f = 0x43;
    local_10e = 0;
    FUN_82efca20(auStack_10d,0,0xd);
    local_ff = 0x45;
    local_fe = 0;
    FUN_82efca20(auStack_fd,0,0xd);
    local_ef = 0x47;
    local_ee = 0;
    FUN_82efca20(auStack_ed,0,0xd);
    local_df = 0x49;
    local_de = 0;
    FUN_82efca20(auStack_dd,0,0xd);
    local_cf = 0x42;
    local_ce = 0;
    FUN_82efca20(auStack_cd,0,0xd);
    local_bf = 0x44;
    local_be = 0;
    FUN_82efca20(auStack_bd,0,0xd);
    local_af = 0x46;
    local_ae = 0;
    FUN_82efca20(auStack_ad,0,0xd);
    local_9f = 0x48;
    local_9e = 0;
    FUN_82efca20(auStack_9d,0,0xd);
    local_8f = 0x4a;
    local_8e = 0;
    FUN_82efca20(auStack_8d,0,0xd);
    local_7f = 0x4b;
    local_7e = 0;
    FUN_82efca20(auStack_7d,0,0xd);
    local_6f = 0x4c;
    local_6e = 0;
    FUN_82efca20(auStack_6d,0,0xd);
    local_5f = 0x4d;
    local_5e = 0;
    FUN_82efca20(auStack_5d,0,0xd);
    local_4f = 0x4e;
    local_4e = 0;
    FUN_82efca20(auStack_4d,0,0xd);
    local_3f = 0x4f;
    local_3e = 0;
    FUN_82efca20(auStack_3d,0,0xd);
    local_2f = 0x31;
    local_2e = 0;
    FUN_82efca20(auStack_2d,0,0xd);
    if (param_4 == DAT_83325ea4) {
      uVar1 = 0;
      iVar2 = (int)((param_2 & 0xffffffff) << 5) + iVar2;
      pcVar3 = local_11f;
      do {
        if ((*(char *)(iVar2 + 8) == pcVar3[-1]) && (*(char *)(iVar2 + 9) == *pcVar3)) {
          return uVar1;
        }
        uVar1 = uVar1 + 1;
        pcVar3 = pcVar3 + 0x10;
      } while ((uVar1 & 0xffffffff) < 0x10);
    }
  }
  return 0xffffffffffffffff;
}

