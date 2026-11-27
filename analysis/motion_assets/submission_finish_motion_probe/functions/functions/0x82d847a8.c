// rea decompile_all
// name: FUN_82d847a8
// address: 0x82d847a8
// body: available
// range: 0x82d847a8-0x82d8494f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7fa5978f264c8877b98de232f812fc1a9b3a971ec0f7c81c35087bb97f07b987
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_motion_probe/seeds.tsv (sha256 e83328d9cee993d8a308ef8e74c93d9e10e1fe177e7eec21b314d27f5472a248: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d847a8(undefined8 param_1,longlong param_2)

{
  char cVar1;
  char *pcVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined2 uVar6;
  int iVar5;
  short sVar7;
  char *pcVar8;
  
  piVar4 = (int *)FUN_82efc90c();
  uVar3 = uRam83576fe8;
  uVar6 = func_0x82c5d490();
  iVar5 = func_0x82edb008(uVar3,param_2,uVar6,piVar4,0);
  pcVar2 = (char *)param_2;
  if (iVar5 == 0) {
    iVar5 = 7;
    do {
      pcVar8 = (char *)param_2;
      iVar5 = iVar5 + -1;
      if (pcVar8[(int)&UNK_820123d8 - (int)pcVar2] == '\0') break;
      *pcVar8 = pcVar8[(int)&UNK_820123d8 - (int)pcVar2];
      param_2 = param_2 + 1;
      pcVar8 = (char *)param_2;
    } while (0 < iVar5);
    *pcVar8 = '\0';
  }
  sVar7 = func_0x82c5d490(piVar4);
  if ((((*pcVar2 == 'N') && (pcVar2[1] == '0')) &&
      ((cVar1 = pcVar2[2], cVar1 == '0' || ((cVar1 == '1' || (cVar1 == '2')))))) &&
     ((sVar7 == 4 || ((((sVar7 == 0xb || (sVar7 == 0xc)) || (sVar7 == 0xd)) || (sVar7 == 0xe)))))) {
    pcVar2[3] = '1';
  }
  else {
    iVar5 = func_0x82b9a478(piVar4,1);
    pcVar2[3] = (iVar5 != 0) + '0';
    iVar5 = (**(code **)(*piVar4 + 0x180))(piVar4);
    if ((iVar5 != 0) &&
       (((iVar5 = func_0x822c2840(piVar4), iVar5 == 0 ||
         (((sVar7 = *(short *)(iVar5 + 2), sVar7 != 8 && (sVar7 != 9)) &&
          (((sVar7 != 6 && ((sVar7 != 7 && (sVar7 != 0xe)))) && (sVar7 != 5)))))) &&
        ((*pcVar2 == 'A' || (*pcVar2 == 'O')))))) {
      pcVar2[3] = pcVar2[3] + '\x02';
    }
  }
  return;
}

