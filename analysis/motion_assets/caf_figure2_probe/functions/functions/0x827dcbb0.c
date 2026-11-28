// rea decompile_all
// name: FUN_827dcbb0
// address: 0x827dcbb0
// body: available
// range: 0x827dcbb0-0x827dcd27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db54660a8314e2310d2b053f9677c92b4decc148b98c8cc9ebec204ae8f8f6b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure2_probe/seeds.tsv (sha256 403ae4075b606576f6a50cfed8066ec7901a894b0d4d4e7359f39cbb0342ea54: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827dcbb0(void)

{
  int iVar1;
  int *piVar3;
  undefined8 uVar2;
  longlong lVar4;
  int iVar5;
  int aiStack_90 [36];
  
  piVar3 = (int *)FUN_82efc908();
  if ((*piVar3 != 0) && (piVar3[1] != 0)) {
    func_0x827e6150();
    lVar4 = 0;
    iVar5 = 0x978;
    do {
      iVar1 = *(int *)(piVar3[1] + iVar5);
      if (iVar1 != 0) {
        uVar2 = func_0x827e2f30(*piVar3,lVar4);
        func_0x8278a028(iVar1,uVar2);
      }
      iVar5 = iVar5 + 4;
      lVar4 = lVar4 + 1;
    } while (iVar5 < 0x990);
    func_0x827e6618(*piVar3);
    aiStack_90[0xb] = 8;
    aiStack_90[0x11] = 8;
    aiStack_90[7] = 0xe;
    aiStack_90[6] = 0x12;
    aiStack_90[9] = 0x10;
    aiStack_90[10] = 0x11;
    aiStack_90[8] = 0xf;
    aiStack_90[0xc] = 2;
    aiStack_90[0xe] = 5;
    aiStack_90[0xf] = 6;
    aiStack_90[0] = 7;
    aiStack_90[1] = 9;
    aiStack_90[2] = 10;
    aiStack_90[3] = 0xb;
    aiStack_90[4] = 0xc;
    aiStack_90[5] = 0xd;
    iVar5 = 0;
    aiStack_90[0xd] = 4;
    aiStack_90[0x10] = 7;
    aiStack_90[0x12] = 0xd;
    aiStack_90[0x13] = 9;
    aiStack_90[0x14] = 10;
    aiStack_90[0x15] = 0xb;
    aiStack_90[0x16] = 0xc;
    aiStack_90[0x17] = 3;
    do {
      iVar1 = *(int *)((*(int *)((int)aiStack_90 + iVar5) + 0x25e) * 4 + piVar3[1]);
      if (iVar1 != 0) {
        uVar2 = func_0x827e32f8(*piVar3,*(undefined4 *)((int)aiStack_90 + iVar5 + 0x30));
        func_0x8278a028(iVar1,uVar2);
      }
      iVar5 = iVar5 + 4;
    } while (iVar5 < 0x30);
  }
  piVar3[2] = 1;
  return;
}

