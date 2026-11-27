// rea decompile_all
// name: FUN_82cdfb68
// address: 0x82cdfb68
// body: available
// range: 0x82cdfb68-0x82cdfbc7 inclusive
// range: 0x82cdfbf4-0x82cdfdf3 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ec69310e6fa54f0c629d939c01c86740299604b78cb81859b63ddde4379abd2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stadium_camera_followup_probe/seeds.tsv (sha256 753140768fe53c22a967a85b49f947dcbe682fad66fa2a87d325e0698b9c44cb: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cdfb68(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  undefined1 *puVar3;
  ulonglong uVar2;
  longlong lVar4;
  undefined1 local_10;
  char local_f;
  char local_e;
  
  puVar3 = &local_10;
  local_10 = 0;
  lVar4 = 7;
  do {
    puVar3 = puVar3 + 1;
    *puVar3 = 0;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  func_0x82b97ad0(param_2,&local_10);
  switch(local_10) {
  case 0x42:
    if (local_f == 'E') {
      uVar2 = (longlong)local_e - 0x30;
      if ((uVar2 & 0xffffffff) < 4) {
        bVar1 = (int)uVar2 != 0;
        if ((longlong)local_e == 0x31 && bVar1) {
          return 1;
        }
        if (uVar2 != 2 || !bVar1) {
          if (!bVar1) {
            return 0;
          }
          return 3;
        }
        return 2;
      }
    }
    else if (local_f == 'F') {
      uVar2 = (longlong)local_e - 0x30;
      if ((uVar2 & 0xffffffff) < 4) {
        bVar1 = (int)uVar2 != 0;
        if ((longlong)local_e == 0x31 && bVar1) {
          return 5;
        }
        if (uVar2 != 2 || !bVar1) {
          if (!bVar1) {
            return 4;
          }
          return 7;
        }
        return 6;
      }
    }
    else if (local_f == 'G') {
      uVar2 = (longlong)local_e - 0x30;
      if ((uVar2 & 0xffffffff) < 4) {
        bVar1 = (int)uVar2 != 0;
        if ((longlong)local_e == 0x31 && bVar1) {
          return 9;
        }
        if (uVar2 != 2 || !bVar1) {
          if (!bVar1) {
            return 8;
          }
          return 0xb;
        }
        return 10;
      }
    }
    break;
  case 0x43:
    return 0xc;
  case 0x45:
    return 0xd;
  case 0x48:
    return 0xe;
  case 0x4b:
    return 0xf;
  case 0x4c:
    return 0x10;
  }
  return 0xffffffffffffffff;
}

