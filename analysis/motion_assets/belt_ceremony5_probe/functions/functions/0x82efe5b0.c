// rea decompile_all
// name: FUN_82efe5b0
// address: 0x82efe5b0
// body: available
// range: 0x82efe5b0-0x82efe71b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 20ef01729c8cbbc0a14e64cb0ec53f800fffafbb88150e01c0ce2f9ce5313c9c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony5_probe/seeds.tsv (sha256 83ebfa96be2c29bc104f32ff3b844468f7cb08dee8703c37d99532b03614f58a: 17 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 16 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82efe5b0(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,undefined4 param_5,
                 undefined4 param_6)

{
  undefined4 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined8 uVar4;
  undefined1 *local_60;
  int local_5c;
  undefined1 *local_58;
  undefined4 local_54;
  
  uVar4 = FUN_82efc8fc();
  puVar3 = (undefined1 *)uVar4;
  local_60 = (undefined1 *)0x0;
  FUN_82efca20(&local_5c,0,0x1c);
  if ((param_4 == 0) || ((param_3 != 0 && (puVar3 == (undefined1 *)0x0)))) {
    puVar1 = (undefined4 *)func_0x82f03c60();
    *puVar1 = 0x16;
    FUN_82efe360();
    halt_baddata();
  }
  local_54 = 0x42;
  if (param_3 < 0x40000000) {
    local_5c = param_3 << 1;
  }
  else {
    local_5c = 0x7fffffff;
  }
  local_60 = puVar3;
  local_58 = puVar3;
  iVar2 = (*(code *)((ulonglong)uVar4 >> 0x20))(&local_60,param_4,param_5,param_6);
  if (puVar3 == (undefined1 *)0x0) {
    halt_baddata();
  }
  if (-1 < iVar2) {
    local_5c = local_5c + -1;
    if (local_5c < 0) {
      iVar2 = func_0x82f08228(0,&local_60);
      if (iVar2 == -1) goto LAB_82efe6f0;
    }
    else {
      *local_60 = 0;
      local_60 = local_60 + 1;
    }
    local_5c = local_5c + -1;
    if (-1 < local_5c) {
      *local_60 = 0;
      halt_baddata();
    }
    iVar2 = func_0x82f08228(0,&local_60);
    if (iVar2 != -1) {
      halt_baddata();
    }
  }
LAB_82efe6f0:
  *(undefined2 *)(puVar3 + param_3 * 2 + -2) = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

