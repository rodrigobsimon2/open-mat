// rea decompile_all
// name: FUN_82ba0118
// address: 0x82ba0118
// body: available
// range: 0x82ba0118-0x82ba0257 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af3a26b0031e67cbfffdd72a0498c6ef40c9fe47257d062346913ec4935d6fab
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_executor_probe/seeds.tsv (sha256 b6a16685feb7c429ddca7a8535072c46a9d63aef5a0af432f7e3b3f81987e43d: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba0118(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  longlong lVar4;
  double dVar5;
  
  puVar1 = (undefined4 *)FUN_82efc904();
  FUN_82efca20(puVar1,0,0xa88);
  puVar1[2] = 0;
  puVar1[3] = 0xffffffff;
  dVar5 = 0.0;
  *puVar1 = 0xffffffff;
  puVar1[4] = 0;
  puVar1[1] = 2;
  puVar1[7] = 0;
  puVar1[10] = 0;
  puVar1[0xd] = 0;
  puVar1[0xb] = 0xffffffff;
  puVar1[0xc] = 0;
  puVar1[0xe] = 0;
  puVar1[0xf] = 0xffffffff;
  puVar1[0x10] = 0xffffffff;
  puVar1[0x11] = 0xffffffff;
  entry(puVar1);
  puVar2 = puVar1 + 0x237;
  puVar3 = puVar1 + 0x217;
  lVar4 = 0x10;
  do {
    puVar3 = puVar3 + 1;
    *puVar3 = 0x3e99999a;
    puVar2 = puVar2 + 3;
    *puVar2 = 0xffffffff;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  puVar1[0x279] = 0;
  puVar1[0x27b] = 0xffffffff;
  puVar1[0x27c] = (float)dVar5;
  puVar1[0x27f] = (float)dVar5;
  puVar1[0x278] = 0xffffffff;
  puVar1[0x279] = 2;
  puVar1[0x27a] = 0;
  puVar1[0x27b] = 0xffffffff;
  puVar1[0x282] = 0;
  puVar1[0x285] = 0;
  puVar1[0x283] = 0xffffffff;
  puVar1[0x284] = 0;
  puVar1[0x286] = 0;
  puVar1[0x287] = 0xffffffff;
  puVar1[0x288] = 0xffffffff;
  puVar1[0x289] = 0xffffffff;
  puVar1[0x28d] = 0;
  puVar1[0x28f] = 0xffffffff;
  puVar1[0x290] = (float)dVar5;
  puVar1[0x293] = (float)dVar5;
  puVar1[0x28c] = 0xffffffff;
  puVar1[0x28d] = 2;
  puVar1[0x28e] = 0;
  puVar1[0x28f] = 0xffffffff;
  puVar1[0x296] = 0;
  puVar1[0x299] = 0;
  puVar1[0x297] = 0xffffffff;
  puVar1[0x298] = 0;
  puVar1[0x29a] = 0;
  puVar1[0x29b] = 0xffffffff;
  puVar1[0x29c] = 0xffffffff;
  puVar1[0x29d] = 0xffffffff;
  puVar1[0x2a0] = (float)dVar5;
  puVar1[0x2a1] = 0;
  puVar1[499] = 0x18;
  return;
}

