// rea decompile_all
// name: FUN_82e3cd00
// address: 0x82e3cd00
// body: available
// range: 0x82e3cd00-0x82e3d1d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 35d0345e943acbb3b9493e0e748b4cf85274c01cca8bf3b2558900cf9afddf3a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_controller_probe/seeds.tsv (sha256 4d8b1c699af8e57bfc403bcd016e3647542daa18dec47c7365687e9c0c2b5f1e: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82e3cd00(undefined8 param_1,int param_2,ulonglong param_3)

{
  int iVar1;
  uint local_ac [43];
  
  iVar1 = FUN_82efc8dc();
  if ((DAT_83534558 & 1) == 0) {
    DAT_83534558 = DAT_83534558 | 1;
    DAT_835342e0 = 0;
    DAT_835342ec = 0;
    DAT_835342d8 = 0x40d;
    DAT_835342f0 = 0;
    DAT_835342e4 = 0xffffffff;
    DAT_835342f8 = 8;
    DAT_835342fc = 1;
    DAT_835342e8 = 0;
    DAT_835342f4 = 0;
    DAT_83534338 = 0;
    DAT_83534344 = 0;
    DAT_83534388 = 0;
    DAT_83534394 = 0;
    DAT_835343d8 = 0;
    DAT_835343e4 = 0;
    DAT_83534300 = 0;
    DAT_835342dc = 2;
    DAT_83534304 = 0xffffffff;
    DAT_83534314 = 0xffffffff;
    DAT_8353433c = 0;
    DAT_83534340 = 0;
    DAT_83534308 = 0;
    DAT_8353430c = 0;
    DAT_83534310 = 0;
    DAT_83534320 = 0;
    DAT_83534324 = 0;
    DAT_83534330 = 0;
    DAT_83534350 = 0;
    DAT_83534358 = 0;
    DAT_83534334 = 0xffffffff;
    DAT_8353435c = 0;
    DAT_83534360 = 0;
    DAT_83534364 = 0xffffffff;
    DAT_83534318 = 0xffffffff;
    DAT_8353431c = 0xffffffff;
    DAT_83534328 = 0x40f;
    DAT_8353432c = 2;
    DAT_83534348 = 8;
    DAT_8353434c = 1;
    DAT_83534354 = 0xffffffff;
    DAT_83534368 = 0xffffffff;
    DAT_83534370 = 0;
    DAT_8353436c = 0xffffffff;
    DAT_83534374 = 0;
    DAT_8353437c = 2;
    DAT_83534380 = 0;
    DAT_83534378 = 0x40f;
    DAT_83534428 = 0;
    DAT_8353438c = 0;
    DAT_83534398 = 8;
    DAT_8353439c = 1;
    DAT_83534390 = 0;
    DAT_835343a0 = 0;
    DAT_83534384 = 0xffffffff;
    DAT_835343c8 = 0x40f;
    DAT_835343ac = 0;
    DAT_835343a8 = 0;
    DAT_835343b4 = 0xffffffff;
    DAT_835343a4 = 0xffffffff;
    DAT_835343b8 = 0xffffffff;
    DAT_835343b0 = 0;
    DAT_835343ec = 1;
    DAT_835343e8 = 8;
    DAT_835343c0 = 0;
    DAT_835343c4 = 0;
    DAT_835343bc = 0xffffffff;
    DAT_835343d0 = 0;
    DAT_835343cc = 2;
    DAT_835343e0 = 0;
    DAT_835343dc = 0;
    DAT_835343f0 = 0;
    DAT_835343d4 = 0xffffffff;
    DAT_835343fc = 0;
    DAT_835343f8 = 0;
    DAT_83534404 = 0xffffffff;
    DAT_835343f4 = 0xffffffff;
    DAT_83534408 = 0xffffffff;
    DAT_83534400 = 0;
    DAT_83534410 = 0;
    DAT_83534414 = 0;
    DAT_83534420 = 0;
    DAT_8353440c = 0xffffffff;
    DAT_83534424 = 0xffffffff;
    DAT_8353442c = 0;
    DAT_83534444 = 0xffffffff;
    DAT_83534460 = 0;
    DAT_83534464 = 0;
    DAT_83534418 = 0x411;
    DAT_8353441c = 2;
    DAT_8353445c = 0xffffffff;
    DAT_83534430 = 0;
    DAT_83534438 = 8;
    DAT_83534440 = 0;
    DAT_83534448 = 0;
    DAT_83534434 = 0;
    DAT_83534478 = 0;
    DAT_83534484 = 0;
    DAT_835344b8 = 0x413;
    DAT_835344c8 = 0;
    DAT_835344d4 = 0;
    DAT_835344d8 = 8;
    DAT_83534518 = 0;
    DAT_83534524 = 0;
    DAT_835344a0 = 0;
    DAT_835344a4 = 0xffffffff;
    DAT_835344a8 = 0xffffffff;
    DAT_835344dc = 1;
    DAT_83534508 = 0x413;
    DAT_835344ac = 0xffffffff;
    DAT_8353444c = 0;
    DAT_83534528 = 8;
    DAT_835344b0 = 0;
    DAT_8353443c = 1;
    DAT_835344b4 = 0;
    DAT_83534450 = 0;
    DAT_83534454 = 0xffffffff;
    DAT_83534458 = 0xffffffff;
    DAT_83534468 = 0x413;
    DAT_8353446c = 2;
    DAT_83534470 = 0;
    DAT_83534474 = 0xffffffff;
    DAT_8353447c = 0;
    DAT_83534480 = 0;
    DAT_83534488 = 8;
    DAT_8353448c = 1;
    DAT_83534490 = 0;
    DAT_83534494 = 0xffffffff;
    DAT_83534498 = 0;
    DAT_8353449c = 0;
    DAT_835344bc = 2;
    DAT_835344c4 = 0xffffffff;
    DAT_835344c0 = 0;
    DAT_835344cc = 0;
    DAT_835344d0 = 0;
    DAT_835344e4 = 0xffffffff;
    DAT_835344e0 = 0;
    DAT_835344e8 = 0;
    DAT_835344f0 = 0;
    DAT_835344ec = 0;
    DAT_835344f4 = 0xffffffff;
    DAT_835344fc = 0xffffffff;
    DAT_835344f8 = 0xffffffff;
    DAT_83534500 = 0;
    DAT_83534504 = 0;
    DAT_8353450c = 2;
    DAT_83534514 = 0xffffffff;
    DAT_83534510 = 0;
    DAT_8353451c = 0;
    DAT_8353452c = 1;
    DAT_83534520 = 0;
    DAT_83534534 = 0xffffffff;
    DAT_83534530 = 0;
    DAT_83534538 = 0;
    DAT_83534540 = 0;
    DAT_8353453c = 0;
    DAT_83534544 = 0xffffffff;
    DAT_8353454c = 0xffffffff;
    DAT_83534548 = 0xffffffff;
    DAT_83534550 = 0;
    DAT_83534554 = 0;
  }
  local_ac[0] = 0;
  local_ac[1] = 7;
  local_ac[2] = 6;
  local_ac[3] = 5;
  local_ac[4] = 4;
  local_ac[5] = 3;
  local_ac[6] = 2;
  local_ac[7] = 1;
  if (param_2 != 0) {
    param_3 = (ulonglong)*(uint *)((int)local_ac + (int)((param_3 & 0xffffffff) << 2));
  }
  FUN_82efcac0(iVar1,((param_3 & 7) + (param_3 & 7) * 4) * 0x10 + -0x7cacbd28,0x50);
  *(int *)(iVar1 + 0x18) = param_2;
  return iVar1;
}

