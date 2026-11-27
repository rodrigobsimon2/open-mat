// rea decompile_all
// name: FUN_82e3c7c0
// address: 0x82e3c7c0
// body: available
// range: 0x82e3c7c0-0x82e3ccfb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 35d0345e943acbb3b9493e0e748b4cf85274c01cca8bf3b2558900cf9afddf3a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_controller_probe/seeds.tsv (sha256 4d8b1c699af8e57bfc403bcd016e3647542daa18dec47c7365687e9c0c2b5f1e: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82e3c7c0(undefined8 param_1,int param_2,ulonglong param_3)

{
  int iVar1;
  uint local_ac [43];
  
  iVar1 = FUN_82efc8dc();
  if ((DAT_8333a2f4 != 0) && (((int)param_3 == 7 || ((int)param_3 == 1)))) {
    param_3 = 0;
  }
  if ((DAT_835342d0 & 1) == 0) {
    DAT_835342d0 = DAT_835342d0 | 1;
    DAT_83534058 = 0;
    DAT_83534064 = 0;
    DAT_83534050 = 0x40d;
    DAT_83534068 = 0;
    DAT_8353405c = 0xffffffff;
    DAT_83534078 = 0;
    DAT_83534054 = 2;
    DAT_83534074 = 1;
    DAT_835340e4 = 0xffffffff;
    DAT_835340dc = 0xffffffff;
    DAT_83534060 = 0;
    DAT_835340ac = 0xffffffff;
    DAT_83534070 = 8;
    DAT_8353407c = 0xffffffff;
    DAT_835340e0 = 0xffffffff;
    DAT_8353406c = 0;
    DAT_835340b0 = 0;
    DAT_835340bc = 0;
    DAT_83534100 = 0;
    DAT_8353410c = 0;
    DAT_83534150 = 0;
    DAT_8353415c = 0;
    DAT_835340b4 = 0;
    DAT_835340b8 = 0;
    DAT_83534080 = 0;
    DAT_83534084 = 0;
    DAT_83534088 = 0;
    DAT_83534098 = 0;
    DAT_8353409c = 0;
    DAT_835340a8 = 0;
    DAT_835340c8 = 0;
    DAT_835340d0 = 0;
    DAT_835340d8 = 0;
    DAT_8353408c = 0xffffffff;
    DAT_83534090 = 0xffffffff;
    DAT_83534094 = 0xffffffff;
    DAT_835340a0 = 0x40e;
    DAT_835340a4 = 2;
    DAT_835340c0 = 8;
    DAT_835340c4 = 1;
    DAT_835340cc = 0xffffffff;
    DAT_835340d4 = 0;
    DAT_835340e8 = 0;
    DAT_835340f0 = 0x40f;
    DAT_835340ec = 0;
    DAT_835340f4 = 2;
    DAT_835340f8 = 0;
    DAT_835340fc = 0xffffffff;
    DAT_83534104 = 0;
    DAT_83534110 = 8;
    DAT_83534114 = 1;
    DAT_8353411c = 0xffffffff;
    DAT_83534108 = 0;
    DAT_83534118 = 0;
    DAT_83534134 = 0xffffffff;
    DAT_8353412c = 0xffffffff;
    DAT_83534140 = 0x410;
    DAT_83534130 = 0xffffffff;
    DAT_8353414c = 0xffffffff;
    DAT_83534120 = 0;
    DAT_83534160 = 8;
    DAT_83534128 = 0;
    DAT_8353416c = 0xffffffff;
    DAT_83534124 = 0;
    DAT_83534164 = 1;
    DAT_83534138 = 0;
    DAT_8353413c = 0;
    DAT_83534184 = 0xffffffff;
    DAT_83534180 = 0xffffffff;
    DAT_83534144 = 2;
    DAT_8353417c = 0xffffffff;
    DAT_83534190 = 0x411;
    DAT_8353419c = 0xffffffff;
    DAT_83534148 = 0;
    DAT_83534154 = 0;
    DAT_83534158 = 0;
    DAT_83534168 = 0;
    DAT_83534170 = 0;
    DAT_83534178 = 0;
    DAT_83534174 = 0;
    DAT_83534188 = 0;
    DAT_8353418c = 0;
    DAT_835341d4 = 0xffffffff;
    DAT_835341a8 = 0;
    DAT_835341d8 = 0;
    DAT_835341dc = 0;
    DAT_83534194 = 2;
    DAT_83534198 = 0;
    DAT_8353421c = 0xffffffff;
    DAT_835341b0 = 8;
    DAT_83534224 = 0xffffffff;
    DAT_835341a0 = 0;
    DAT_83534230 = 0x413;
    DAT_835341ac = 0;
    DAT_8353423c = 0xffffffff;
    DAT_835341f0 = 0;
    DAT_83534254 = 1;
    DAT_83534250 = 8;
    DAT_835341b4 = 1;
    DAT_83534220 = 0xffffffff;
    DAT_8353425c = 0xffffffff;
    DAT_835341fc = 0;
    DAT_835341bc = 0xffffffff;
    DAT_835341cc = 0xffffffff;
    DAT_8353426c = 0xffffffff;
    DAT_83534240 = 0;
    DAT_8353424c = 0;
    DAT_83534290 = 0;
    DAT_8353429c = 0;
    DAT_835341a4 = 0;
    DAT_835341b8 = 0;
    DAT_835341c0 = 0;
    DAT_835341c4 = 0;
    DAT_835341c8 = 0;
    DAT_83534228 = 0;
    DAT_8353422c = 0;
    DAT_835341d0 = 0xffffffff;
    DAT_835341e0 = 0x412;
    DAT_835341e4 = 2;
    DAT_835341e8 = 0;
    DAT_835341ec = 0xffffffff;
    DAT_835341f4 = 0;
    DAT_835341f8 = 0;
    DAT_83534200 = 8;
    DAT_83534204 = 1;
    DAT_83534208 = 0;
    DAT_8353420c = 0xffffffff;
    DAT_83534210 = 0;
    DAT_83534214 = 0;
    DAT_83534218 = 0;
    DAT_83534234 = 2;
    DAT_83534238 = 0;
    DAT_83534244 = 0;
    DAT_83534248 = 0;
    DAT_83534260 = 0;
    DAT_83534258 = 0;
    DAT_83534264 = 0;
    DAT_83534268 = 0;
    DAT_83534278 = 0;
    DAT_83534274 = 0xffffffff;
    DAT_83534270 = 0xffffffff;
    DAT_83534280 = 0x414;
    DAT_83534284 = 2;
    DAT_8353428c = 0xffffffff;
    DAT_8353427c = 0;
    DAT_835342a0 = 8;
    DAT_835342a4 = 1;
    DAT_835342ac = 0xffffffff;
    DAT_83534294 = 0;
    DAT_835342bc = 0xffffffff;
    DAT_83534288 = 0;
    DAT_83534298 = 0;
    DAT_835342b0 = 0;
    DAT_835342a8 = 0;
    DAT_835342b4 = 0;
    DAT_835342b8 = 0;
    DAT_835342c8 = 0;
    DAT_835342c0 = 0xffffffff;
    DAT_835342c4 = 0xffffffff;
    DAT_835342cc = 0;
  }
  local_ac[0] = 0;
  local_ac[6] = 2;
  local_ac[1] = 7;
  local_ac[2] = 6;
  local_ac[3] = 5;
  local_ac[4] = 4;
  local_ac[5] = 3;
  local_ac[7] = 1;
  if (param_2 != 0) {
    param_3 = (ulonglong)*(uint *)((int)local_ac + (int)((param_3 & 0xffffffff) << 2));
  }
  FUN_82efcac0(iVar1,((param_3 & 7) + (param_3 & 7) * 4) * 0x10 + -0x7cacbfb0,0x50);
  *(int *)(iVar1 + 0x18) = param_2;
  return iVar1;
}

