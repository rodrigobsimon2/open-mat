// rea decompile_all
// name: FUN_827a57c8
// address: 0x827a57c8
// body: available
// range: 0x827a57c8-0x827a5a57 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7bb623cc2a825b2d05612cc9008058a2653ce900825780e17d109e4106715a94
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/chunk_probe/seeds.tsv (sha256 e2822244b32ac1f746e023128cf0eadbf962ef5db0f29cbc347cf45efab895e2: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_827a57c8(undefined8 param_1,longlong param_2,ulonglong param_3)

{
  char cVar1;
  undefined4 *puVar2;
  char *pcVar3;
  int iVar4;
  longlong lVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  
  puVar2 = (undefined4 *)FUN_82efc900();
  *(undefined1 *)(puVar2 + 1) = 0;
  *puVar2 = &DAT_82003d9c;
  pcVar3 = (char *)func_0x82822f48();
  *pcVar3 = '\0';
  if ((int)param_3 == 8) {
    param_3 = (ulonglong)DAT_833deeb0;
  }
  iVar4 = func_0x82f02d70(param_2,0x3a);
  if ((iVar4 == 0) && (iVar4 = (int)param_3, iVar4 != 9)) {
    FUN_82efe108(pcVar3,*(undefined4 *)
                         ((int)&PTR_s_game__83322470 + (int)((param_3 & 0xffffffff) << 2)),0xff);
    pcVar3[0xff] = '\0';
    pcVar6 = pcVar3;
    do {
      cVar1 = *pcVar6;
      pcVar6 = pcVar6 + 1;
    } while (cVar1 != '\0');
    pcVar7 = pcVar3;
    if ((int)pcVar6 - (int)pcVar3 != 1) {
      do {
        pcVar6 = pcVar7;
        pcVar7 = pcVar6 + 1;
      } while (*pcVar6 != '\0');
      if ((*(char *)param_2 == '/') || (*(char *)param_2 == '\\')) {
        if ((pcVar6[-1] == '/') || (pcVar6[-1] == '\\')) {
          param_2 = param_2 + 1;
        }
      }
      else if ((pcVar6[-1] != '/') && (pcVar6[-1] != '\\')) {
        lVar5 = 0xff;
        cVar1 = *pcVar3;
        pcVar6 = pcVar3;
        while (pcVar7 = pcVar6, cVar1 != '\0') {
          lVar5 = lVar5 + -1;
          if (lVar5 < 1) goto LAB_827a5918;
          pcVar6 = pcVar6 + 1;
          cVar1 = *pcVar6;
        }
        do {
          lVar5 = lVar5 + -1;
          if ((&DAT_8206b29c)[(int)pcVar7 - (int)pcVar6] == '\0') break;
          *pcVar7 = (&DAT_8206b29c)[(int)pcVar7 - (int)pcVar6];
          pcVar7 = pcVar7 + 1;
        } while (0 < (int)lVar5);
LAB_827a5918:
        *pcVar7 = '\0';
      }
    }
    pcVar6 = pcVar3;
    if ((iVar4 != 1) && ((iVar4 < 5 || (6 < iVar4)))) {
      lVar5 = 0xff;
      cVar1 = *pcVar3;
      pcVar7 = pcVar3;
      while (pcVar8 = pcVar7, cVar1 != '\0') {
        lVar5 = lVar5 + -1;
        if (lVar5 < 1) goto LAB_827a59a0;
        pcVar7 = pcVar7 + 1;
        cVar1 = *pcVar7;
      }
      do {
        lVar5 = lVar5 + -1;
        if ((&DAT_833defb8)[(int)pcVar8 - (int)pcVar7] == '\0') break;
        *pcVar8 = (&DAT_833defb8)[(int)pcVar8 - (int)pcVar7];
        pcVar8 = pcVar8 + 1;
      } while (0 < (int)lVar5);
LAB_827a59a0:
      *pcVar8 = '\0';
    }
    do {
      cVar1 = *pcVar6;
      pcVar6 = pcVar6 + 1;
    } while (cVar1 != '\0');
    func_0x82f038d0(pcVar3,param_2,0xff - (int)(pcVar6 + (-1 - (int)pcVar3)));
  }
  else {
    FUN_82efe108(pcVar3,param_2,0xff);
  }
  pcVar3[0xff] = '\0';
  iVar4 = func_0x82f02d70(pcVar3,0x3a);
  if (iVar4 != 0) {
    pcVar3 = (char *)(iVar4 + 1);
  }
  cVar1 = *pcVar3;
  while ((cVar1 != '\0' && (*pcVar3 != ';'))) {
    if (*pcVar3 == '/') {
      *pcVar3 = '\\';
    }
    pcVar3 = pcVar3 + 1;
    cVar1 = *pcVar3;
  }
  if (*pcVar3 == ';') {
    *pcVar3 = '\0';
  }
  return puVar2;
}

