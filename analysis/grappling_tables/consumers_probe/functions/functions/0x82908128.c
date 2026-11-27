// rea decompile_all
// name: FUN_82908128
// address: 0x82908128
// body: available
// range: 0x82908128-0x829083d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82908128(undefined8 param_1,ulonglong param_2,undefined8 param_3,undefined8 param_4,
            undefined8 param_5,int param_6)

{
  int iVar1;
  undefined8 uVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  int iVar6;
  longlong lVar7;
  undefined1 local_280;
  char local_27f;
  char local_27e;
  char local_27d;
  char local_27c;
  char local_27b;
  undefined1 local_27a;
  undefined1 local_278;
  char local_277;
  char local_276;
  char local_275;
  char local_274;
  char local_273;
  int local_270 [8];
  undefined1 local_250;
  undefined1 auStack_24f [255];
  undefined1 local_150;
  undefined1 auStack_14f [335];
  
  uVar2 = FUN_82efc8f8();
  iVar1 = DAT_8344a8ac;
  if (((param_2 & 0xffffffff) == 0) || (DAT_8344a8ac == 0)) {
    uVar2 = 0;
  }
  else {
    local_270[1] = 4;
    local_270[2] = 5;
    local_270[0] = 2;
    local_270[3] = 3;
    local_270[4] = 0x1d;
    local_250 = 0;
    FUN_82efca20(auStack_24f,0,0xff);
    local_150 = 0;
    FUN_82efca20(auStack_14f,0,0xff);
    puVar5 = &local_278;
    local_278 = 0;
    lVar7 = 6;
    do {
      puVar5 = puVar5 + 1;
      *puVar5 = 0;
      lVar7 = lVar7 + -1;
    } while (lVar7 != 0);
    func_0x82ef13d8(DAT_8357776c,*(undefined4 *)param_2,&local_278,0);
    local_280 = local_278;
    local_27f = local_277;
    local_27e = local_276;
    local_27d = local_275;
    local_27c = local_274;
    local_27b = local_273;
    FUN_82906e40(uVar2,param_4,&local_280);
    if (('@' < local_27f) && (local_27f < '[')) {
      local_27f = local_27f + ' ';
    }
    if (('@' < local_27e) && (local_27e < '[')) {
      local_27e = local_27e + ' ';
    }
    if (('@' < local_27d) && (local_27d < '[')) {
      local_27d = local_27d + ' ';
    }
    if (('@' < local_27c) && (local_27c < '[')) {
      local_27c = local_27c + ' ';
    }
    if (('@' < local_27b) && (local_27b < '[')) {
      local_27b = local_27b + ' ';
    }
    local_27a = 0;
    func_0x827a0878(&local_150,0x100,0xffffffff820fa000,&local_280);
    func_0x827a0878(&local_250,0x100,0xffffffff820f9ff8,&local_280);
    iVar6 = 0;
    iVar4 = 2;
    do {
      iVar3 = func_0x82b29b00(iVar1,iVar4);
      if (iVar3 != 0) {
        func_0x82b29b88(iVar1,iVar4);
        if (param_6 == 0) {
          func_0x82ed2f48(param_3);
        }
        else {
          func_0x82ed36d8();
        }
        func_0x82b29c10(iVar1,0x5e77116f);
        uVar2 = func_0x82b29fe8(iVar1,&local_250,0);
        iVar4 = func_0x82b29e00(iVar1,uVar2);
        if (iVar4 == 0) {
          return uVar2;
        }
      }
      iVar6 = iVar6 + 1;
      iVar4 = local_270[iVar6];
    } while (iVar4 != 0x1d);
    uVar2 = func_0x82ef1dd0(DAT_8357776c,param_2,param_3,0);
  }
  return uVar2;
}

