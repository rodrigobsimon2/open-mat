// rea decompile_all
// name: FUN_82ef1dd0
// address: 0x82ef1dd0
// body: available
// range: 0x82ef1dd0-0x82ef20c3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 527afab0618cf6e0d512fd610639f8d5d5c3e144f1ebe7d57a9b9dc94fe6a948
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ef2080 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ef20ac to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ef20c0 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_probe/seeds.tsv (sha256 e0467f320beb69e602d1f1b734cbbad9d75a168edeb7af3047093c8b151fd3f8: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ef1dd0(undefined8 param_1,ulonglong param_2,undefined8 param_3,int param_4)

{
  char cVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  int iVar5;
  ulonglong uVar4;
  int iVar6;
  int iVar7;
  undefined1 *puVar8;
  char *pcVar9;
  int iVar10;
  longlong lVar11;
  undefined1 local_180;
  char local_17f;
  char local_17e;
  char local_17d;
  char local_17c;
  char local_17b;
  undefined1 local_17a;
  undefined4 local_178 [2];
  int local_170 [8];
  char local_150;
  undefined1 auStack_14f [335];
  
  uVar3 = FUN_82efc8f8();
  iVar7 = DAT_8344a8ac;
  if ((param_2 & 0xffffffff) != 0) {
    if (DAT_8344a8ac != 0) {
      local_150 = '\0';
      FUN_82efca20(auStack_14f,0,0xff);
      puVar8 = &local_180;
      local_180 = 0;
      lVar11 = 6;
      do {
        puVar8 = puVar8 + 1;
        *puVar8 = 0;
        lVar11 = lVar11 + -1;
      } while (lVar11 != 0);
      FUN_82ef13d8(uVar3,*(undefined4 *)param_2,&local_180,0);
      if (('@' < local_17f) && (local_17f < '[')) {
        local_17f = local_17f + ' ';
      }
      if (('@' < local_17e) && (local_17e < '[')) {
        local_17e = local_17e + ' ';
      }
      if (('@' < local_17d) && (local_17d < '[')) {
        local_17d = local_17d + ' ';
      }
      if (('@' < local_17c) && (local_17c < '[')) {
        local_17c = local_17c + ' ';
      }
      if (('@' < local_17b) && (local_17b < '[')) {
        local_17b = local_17b + ' ';
      }
      local_17a = 0;
      func_0x827a0878(&local_150,0x100,0xffffffff820f9ff8,&local_180);
      local_170[1] = 4;
      local_170[2] = 5;
      iVar6 = 2;
      local_170[3] = 3;
      local_170[4] = 0x1d;
      local_170[0] = 2;
      uVar2 = *(undefined4 *)(iVar7 + 0x5dc);
      uVar3 = func_0x82b29c40(iVar7,local_178);
      iVar10 = 0;
      do {
        iVar5 = func_0x82b29b00(iVar7,iVar6);
        if (iVar5 != 0) {
          func_0x82b29b88(iVar7,iVar6);
          if (param_4 == 0) {
            func_0x82ed2f48(param_3);
          }
          else {
            func_0x82ed36d8();
          }
          func_0x82b29c10(iVar7,0x5e77116f);
          uVar4 = func_0x82b29fe8(iVar7,&local_150,0);
          iVar6 = func_0x82b29e00(iVar7,uVar4);
          if (iVar6 == 0) {
            if (((uVar4 & 0xffffffff) == 0) || (iVar7 = func_0x827a0560(uVar4), iVar7 == 0)) {
              FUN_82efc948(0xffffffff835777a8);
              return;
            }
            goto LAB_82ef2078;
          }
        }
        iVar10 = iVar10 + 1;
        iVar6 = local_170[iVar10];
        if (iVar6 == 0x1d) {
          func_0x82b29b88(iVar7,uVar2);
          func_0x82b29c28(iVar7,uVar3,local_178[0]);
          DAT_83355e00 = 0;
          pcVar9 = &local_150;
          do {
            cVar1 = *pcVar9;
            pcVar9 = pcVar9 + 1;
          } while (cVar1 != '\0');
          if (pcVar9 + (-1 - (int)&local_150) < (char *)0x200) {
            func_0x823c2930(0,0,&local_150,0xffffffffffffffff,0xffffffff83355e00,0x200);
            DAT_833561fe = 0;
          }
          uVar4 = 0xffffffff83577468;
          func_0x827a0a78(0xffffffff83577468,0xff,0xffffffff83355e00);
LAB_82ef2078:
          FUN_82efc948(uVar4);
          return;
        }
      } while( true );
    }
  }
  FUN_82efc948(0xffffffff83577784);
  return;
}

