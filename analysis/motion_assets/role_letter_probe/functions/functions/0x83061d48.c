// rea decompile_all
// name: FUN_83061d48
// address: 0x83061d48
// body: available
// range: 0x83061d48-0x830620f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 31e4f134d5ced75994154c948cbb61502a61fca9cc0f6afae18f8abb5c631356
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x83062098 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x830620ac to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x830620f4 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/role_letter_probe/seeds.tsv (sha256 5dfc351517a466ae5f0d3a11af7048837c8e01316789eb657ecaa5bb17eae78e: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_83061d48(undefined8 param_1,longlong param_2,longlong param_3)

{
  int *piVar1;
  char *pcVar2;
  longlong lVar3;
  longlong lVar4;
  int iVar5;
  undefined1 local_b0 [2];
  byte local_ae [2];
  byte local_ac;
  undefined1 local_a8;
  undefined1 local_a7;
  undefined1 local_a6;
  undefined1 local_a5;
  undefined1 auStack_a0 [16];
  undefined1 local_90 [144];
  
  piVar1 = (int *)FUN_82efc8f8();
  local_90[0] = 0x41;
  local_90[1] = 0x42;
  local_90[2] = 0x43;
  local_90[3] = 0x44;
  local_90[4] = 0x45;
  local_90[5] = 0x46;
  local_90[6] = 0x47;
  local_90[7] = 0x48;
  local_90[8] = 0x49;
  local_90[9] = 0x4a;
  local_90[10] = 0x4b;
  local_90[0xb] = 0x4c;
  local_90[0xc] = 0x4d;
  local_90[0xd] = 0x4e;
  local_90[0xe] = 0x4f;
  local_90[0xf] = 0x50;
  local_90[0x10] = 0x51;
  local_90[0x11] = 0x52;
  local_90[0x12] = 0x53;
  local_90[0x13] = 0x54;
  local_90[0x14] = 0x55;
  local_90[0x15] = 0x56;
  local_90[0x16] = 0x57;
  local_90[0x17] = 0x58;
  local_90[0x18] = 0x59;
  local_90[0x19] = 0x5a;
  local_90[0x1a] = 0x61;
  local_90[0x1b] = 0x62;
  local_90[0x1c] = 99;
  local_90[0x1d] = 100;
  local_90[0x1e] = 0x65;
  local_90[0x1f] = 0x66;
  local_90[0x20] = 0x67;
  local_90[0x21] = 0x68;
  local_90[0x22] = 0x69;
  local_90[0x23] = 0x6a;
  local_90[0x24] = 0x6b;
  local_90[0x25] = 0x6c;
  local_90[0x26] = 0x6d;
  local_90[0x27] = 0x6e;
  local_90[0x28] = 0x6f;
  local_90[0x29] = 0x70;
  local_90[0x2a] = 0x71;
  local_90[0x2b] = 0x72;
  local_90[0x2c] = 0x73;
  local_90[0x2d] = 0x74;
  local_90[0x2e] = 0x75;
  local_90[0x2f] = 0x76;
  local_90[0x30] = 0x77;
  local_90[0x31] = 0x78;
  local_90[0x32] = 0x79;
  local_90[0x33] = 0x7a;
  local_90[0x34] = 0x30;
  local_90[0x35] = 0x31;
  local_90[0x36] = 0x32;
  local_90[0x37] = 0x33;
  local_90[0x38] = 0x34;
  local_90[0x39] = 0x35;
  local_90[0x3a] = 0x36;
  local_90[0x3b] = 0x37;
  local_90[0x3c] = 0x38;
  local_90[0x3d] = 0x39;
  local_90[0x3e] = 0x2b;
  local_90[0x3f] = 0x2f;
  func_0x824c19a8(auStack_a0,piVar1,local_b0[0]);
  lVar3 = 0x13;
  if (0 < (int)param_3) {
    while( true ) {
      local_ae[0] = 0;
      local_ac = 0;
      lVar4 = 3;
      if ((int)param_3 < 3) {
        lVar4 = param_3;
      }
      func_0x824c0a80(local_ae,param_2,lVar4);
      local_a8 = local_90[local_ae[0] >> 2];
      param_2 = lVar4 + param_2;
      local_a7 = local_90[(local_ae[0] & 3) * 0x10];
      param_3 = param_3 - lVar4;
      local_a6 = local_90[local_ac >> 6];
      iVar5 = (int)lVar4;
      local_a5 = local_90[local_ac & 0x3f];
      if (iVar5 < 3) break;
      func_0x824c1c78(auStack_a0,&local_a8,4);
      lVar3 = lVar3 + -1;
      if (lVar3 == 0) {
        func_0x824c1c78(auStack_a0,0xffffffff820130b8,1);
        lVar3 = 0x13;
      }
      pcVar2 = (char *)(**(code **)(*piVar1 + 0xc))(local_b0,piVar1);
      if (*pcVar2 == '\0') {
        func_0x824c19f8(auStack_a0);
        FUN_82efc948(1);
        return;
      }
      if ((int)param_3 < 1) {
        func_0x824c19f8(auStack_a0);
        FUN_82efc948(0);
        return;
      }
    }
    if (iVar5 == 1) {
      local_a6 = 0x3d;
    }
    else if (iVar5 != 2) goto LAB_830620e4;
    local_a5 = 0x3d;
    func_0x824c1c78(auStack_a0,&local_a8,4);
  }
LAB_830620e4:
  func_0x824c19f8(auStack_a0);
  FUN_82efc948(0);
  return;
}

