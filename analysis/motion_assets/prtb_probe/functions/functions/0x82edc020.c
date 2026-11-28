// rea decompile_all
// name: FUN_82edc020
// address: 0x82edc020
// body: available
// range: 0x82edc020-0x82edcfd7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c26c54909a6112caa5e5c9099bc58e24e2224b6e8c7b2df59a1f30607902085f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/prtb_probe/seeds.tsv (sha256 5ce453dfec3dfaab96cea990208b2a5ef8f604679cc28b7fc9ede57f951cd7fd: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82edc020(int *param_1)

{
  int iVar1;
  
  if (DAT_83574907 == '\x01') {
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b79c = *(undefined4 *)(iVar1 + 0x1138);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7a0 = *(undefined4 *)(iVar1 + 0x113c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7a4 = *(undefined4 *)(iVar1 + 0x1140);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7a8 = *(undefined4 *)(iVar1 + 0x1148);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7ac = *(undefined4 *)(iVar1 + 0x114c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7b0 = *(undefined4 *)(iVar1 + 0x1150);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7b4 = *(undefined4 *)(iVar1 + 0x1154);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7b8 = *(undefined4 *)(iVar1 + 0x1158);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7bc = (float)(longlong)*(int *)(iVar1 + 0x115c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7c0 = *(undefined4 *)(iVar1 + 0x10fc);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7c4 = *(undefined4 *)(iVar1 + 0x1114);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7c8 = *(undefined4 *)(iVar1 + 0x1118);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7cc = *(undefined4 *)(iVar1 + 0x1100);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7d4 = *(undefined4 *)(iVar1 + 0x111c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7ec = *(undefined4 *)(iVar1 + 0x1160);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7f0 = *(undefined4 *)(iVar1 + 0x1164);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7f4 = *(undefined4 *)(iVar1 + 0x1168);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7f8 = *(undefined4 *)(iVar1 + 0x116c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7fc = *(undefined4 *)(iVar1 + 0x1170);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b800 = *(undefined4 *)(iVar1 + 0x1174);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b804 = *(undefined4 *)(iVar1 + 0x1178);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b808 = *(undefined4 *)(iVar1 + 0x117c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b80c = *(undefined4 *)(iVar1 + 0x1180);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b810 = *(undefined4 *)(iVar1 + 0x1184);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b814 = *(undefined4 *)(iVar1 + 0x1188);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b818 = *(undefined4 *)(iVar1 + 0x118c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b968 = *(undefined4 *)(iVar1 + 0x1120);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b96c = *(undefined4 *)(iVar1 + 0x1124);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b970 = *(undefined4 *)(iVar1 + 0x1128);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b974 = *(undefined4 *)(iVar1 + 0x112c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b978 = *(undefined4 *)(iVar1 + 0x1130);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b97c = *(undefined4 *)(iVar1 + 0x1134);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b980 = *(undefined4 *)(iVar1 + 0x1190);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b984 = *(undefined4 *)(iVar1 + 0x1194);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b988 = *(undefined4 *)(iVar1 + 0x1198);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b98c = *(undefined4 *)(iVar1 + 0x119c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b990 = *(undefined4 *)(iVar1 + 0x11a0);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b994 = (float)(longlong)*(int *)(iVar1 + 0x11a4);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b998 = *(undefined4 *)(iVar1 + 0x11a8);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b99c = (float)(longlong)*(int *)(iVar1 + 0x11ac);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9a4 = *(undefined4 *)(iVar1 + 0x11bc);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9a8 = *(undefined4 *)(iVar1 + 0x11c0);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9ac = *(undefined4 *)(iVar1 + 0x11c4);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9b0 = *(undefined4 *)(iVar1 + 0x11c8);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9b4 = *(undefined4 *)(iVar1 + 0x11cc);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9b8 = (float)(longlong)*(int *)(iVar1 + 0x11d0);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9bc = (float)(longlong)*(int *)(iVar1 + 0x11d4);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9c0 = *(undefined4 *)(iVar1 + 0x11d8);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9c4 = *(undefined4 *)(iVar1 + 0x11b0);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9c8 = *(undefined4 *)(iVar1 + 0x11b4);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      DAT_8333b9cc = *(undefined4 *)(param_1[1] + 0x11b8);
    }
    else {
      DAT_8333b9cc = *(undefined4 *)(*param_1 + 0x11b8);
    }
  }
  else {
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b79c = *(undefined4 *)(iVar1 + 0xafc);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7a0 = *(undefined4 *)(iVar1 + 0xb00);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7a4 = *(undefined4 *)(iVar1 + 0xb04);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7a8 = *(undefined4 *)(iVar1 + 0xb0c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7ac = *(undefined4 *)(iVar1 + 0xb10);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7b0 = *(undefined4 *)(iVar1 + 0xb14);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7b4 = *(undefined4 *)(iVar1 + 0xb18);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7b8 = *(undefined4 *)(iVar1 + 0xb1c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7bc = (float)(longlong)*(int *)(iVar1 + 0xb20);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7c0 = *(undefined4 *)(iVar1 + 0x9b8);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7c4 = *(undefined4 *)(iVar1 + 0x9d0);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7c8 = *(undefined4 *)(iVar1 + 0x9d4);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7cc = *(undefined4 *)(iVar1 + 0x9bc);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7d4 = *(undefined4 *)(iVar1 + 0x9d8);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7ec = *(undefined4 *)(iVar1 + 0xb38);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7f0 = *(undefined4 *)(iVar1 + 0xb3c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7f4 = *(undefined4 *)(iVar1 + 0xb40);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7f8 = *(undefined4 *)(iVar1 + 0xb44);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b7fc = *(undefined4 *)(iVar1 + 0xb48);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b800 = *(undefined4 *)(iVar1 + 0xb4c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b804 = *(undefined4 *)(iVar1 + 0xb50);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b808 = *(undefined4 *)(iVar1 + 0xb54);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b80c = *(undefined4 *)(iVar1 + 0xb58);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b810 = *(undefined4 *)(iVar1 + 0xb5c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b814 = *(undefined4 *)(iVar1 + 0xb60);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b818 = *(undefined4 *)(iVar1 + 0xb64);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b968 = *(undefined4 *)(iVar1 + 0xca8);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b96c = *(undefined4 *)(iVar1 + 0xcac);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b970 = *(undefined4 *)(iVar1 + 0xcb0);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b974 = *(undefined4 *)(iVar1 + 0xcb4);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b978 = *(undefined4 *)(iVar1 + 0xcb8);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b97c = *(undefined4 *)(iVar1 + 0xcbc);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b980 = *(undefined4 *)(iVar1 + 0xcc0);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b984 = *(undefined4 *)(iVar1 + 0xcc4);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b988 = *(undefined4 *)(iVar1 + 0xcc8);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b98c = *(undefined4 *)(iVar1 + 0xccc);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b990 = *(undefined4 *)(iVar1 + 0xcd0);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b994 = (float)(longlong)*(int *)(iVar1 + 0xd04);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b998 = *(undefined4 *)(iVar1 + 0xd08);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b99c = (float)(longlong)*(int *)(iVar1 + 0xd0c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9a4 = *(undefined4 *)(iVar1 + 0xd1c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9a8 = *(undefined4 *)(iVar1 + 0xd20);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9ac = *(undefined4 *)(iVar1 + 0xd24);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9b0 = *(undefined4 *)(iVar1 + 0xd28);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9b4 = *(undefined4 *)(iVar1 + 0xd2c);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9b8 = (float)(longlong)*(int *)(iVar1 + 0xd30);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9bc = (float)(longlong)*(int *)(iVar1 + 0xd34);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9c0 = *(undefined4 *)(iVar1 + 0xd38);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9c4 = *(undefined4 *)(iVar1 + 0xd10);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9c8 = *(undefined4 *)(iVar1 + 0xd14);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = param_1[1];
    }
    else {
      iVar1 = *param_1;
    }
    DAT_8333b9cc = *(undefined4 *)(iVar1 + 0xd18);
  }
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    iVar1 = param_1[1];
  }
  else {
    iVar1 = *param_1;
  }
  DAT_8333b7d8 = *(undefined4 *)(iVar1 + 0xb24);
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    iVar1 = param_1[1];
  }
  else {
    iVar1 = *param_1;
  }
  DAT_8333b7dc = *(undefined4 *)(iVar1 + 0xb30);
  if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

