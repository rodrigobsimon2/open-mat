// rea decompile_all
// name: FUN_82d5ee38
// address: 0x82d5ee38
// body: available
// range: 0x82d5ee38-0x82d5efe3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_82d5ee38(undefined8 param_1,undefined8 param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *local_40;
  int *local_3c;
  
  puVar1 = (undefined4 *)FUN_82efc900();
  piVar3 = (int *)*puVar1;
  while( true ) {
    if (piVar3 == (int *)puVar1[1]) {
      iVar2 = func_0x8279d3b0();
      if (iVar2 == 0) {
        piVar3 = (int *)func_0x8279dd90(2,1);
      }
      else {
        piVar3 = (int *)func_0x8279cf88(0x18);
      }
      if (piVar3 == (int *)0x0) {
        piVar3 = (int *)0x0;
      }
      else {
        piVar3[1] = -1;
        piVar3[2] = 0;
        piVar3[3] = 0;
        piVar3[4] = 0;
        *piVar3 = (int)&PTR_FUN_8215001c;
      }
      local_40 = piVar3;
      iVar2 = func_0x8279d3b0();
      if (iVar2 == 0) {
        piVar4 = (int *)func_0x8279dd90(3,1);
      }
      else {
        piVar4 = (int *)func_0x8279cf88(0x30);
      }
      if (piVar4 == (int *)0x0) {
        piVar4 = (int *)0x0;
      }
      else {
        *piVar4 = (int)&DAT_82133290;
        piVar4[8] = 0;
        piVar4[9] = 0;
        func_0x8324bdc4(piVar4 + 1,0x400);
        piVar4[8] = 0;
        piVar4[9] = 1;
        piVar4[10] = 1;
        *piVar4 = (int)&DAT_8214f578;
        piVar4[0xb] = (int)piVar3;
      }
      local_3c = piVar4;
      FUN_82d5ea28(puVar1,&local_40);
      piVar3 = local_40;
      (**(code **)(*local_40 + 4))(local_40,param_2,0xe);
      piVar4 = local_3c;
      if (local_3c != (int *)0x0) {
        piVar5 = local_3c + 1;
        func_0x8324bda4(piVar5);
        piVar4[8] = 1;
        piVar4[10] = piVar4[10] + -1;
        iVar2 = piVar4[10];
        piVar4[8] = 0;
        func_0x8324bdb4(piVar5);
        if (iVar2 == 0) {
          (**(code **)(*piVar4 + 4))(piVar4);
        }
      }
      return piVar3;
    }
    if (((int *)*piVar3)[1] == (int)param_2) break;
    piVar3 = piVar3 + 2;
  }
  return (int *)*piVar3;
}

