// rea decompile_all
// name: entry
// address: 0x82bb7838
// body: available
// range: 0x82bb7838-0x82bb7b2b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecaaa4e8694ea57a98206ed048a41dbccde00aaf02aadf105f92f0b2b1e4e7ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/announce_link_probe/seeds.tsv (sha256 ae3487d53ddb3222ecabfe65a6f3580085ae03a7d981c3a1663399067f810ab2: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
entry(undefined8 param_1,undefined8 param_2,undefined8 param_3,int *param_4,undefined4 *param_5)

{
  char cVar1;
  char cVar2;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined8 uVar3;
  short sVar8;
  uint uVar7;
  undefined2 uVar9;
  undefined4 *puVar10;
  ulonglong uVar11;
  int *piStack_60;
  int iStack_5c;
  undefined4 uStack_58;
  int aiStack_50 [20];
  
  iVar4 = FUN_82efc8fc();
  if ((int)param_2 != (int)param_3) {
    piStack_60 = (int *)0x0;
    iStack_5c = 0;
    uStack_58 = 0;
    iVar6 = *(int *)(iRam83574a68 + 0x7c);
    if (iVar6 != 0) {
      iVar5 = func_0x82d9ad40(iVar6,param_3);
      if (iVar5 == 0) {
        uVar9 = 0xffff;
      }
      else {
        iVar6 = func_0x82d9ad40(iVar6,param_3);
        uVar9 = *(undefined2 *)(iVar6 + 2);
      }
      uVar3 = func_0x82d9e1f0(aiStack_50,iVar4 + 0x6a4,param_2,uVar9,0);
      func_0x82bb3cc8(&piStack_60,uVar3);
      if (aiStack_50[0] != 0) {
        func_0x8279dfd0(aiStack_50[0],1);
      }
      aiStack_50[0] = 0;
      aiStack_50[1] = 0;
      aiStack_50[2] = 0;
      if (iStack_5c - (int)piStack_60 >> 2 != 0) {
        sVar8 = *(short *)(*piStack_60 + 2);
        if ((sVar8 < 0) || (*(int *)(iVar4 + 0x6d4) - *(int *)(iVar4 + 0x6d0) >> 5 <= (int)sVar8)) {
          puVar10 = (undefined4 *)0x0;
        }
        else {
          puVar10 = (undefined4 *)(sVar8 * 0x20 + *(int *)(iVar4 + 0x6d0));
        }
        *param_5 = *puVar10;
        cVar1 = *(char *)(*piStack_60 + 10);
        cVar2 = cVar1;
        if (cVar1 == '\n') {
          cVar2 = *(char *)(*piStack_60 + 0xb);
        }
        uVar11 = (ulonglong)cVar2;
        if (cVar2 < '9') {
          if (cVar2 == '8') {
            uVar11 = 2;
          }
          else if (cVar2 == '\x0e') {
            uVar11 = 0;
          }
          else if (cVar2 == '7') {
            uVar11 = 1;
          }
        }
        else if (cVar2 == 'D') {
          uVar11 = 3;
        }
        else if (cVar2 == 'E') {
          uVar11 = 4;
        }
        if (cVar1 == '\n') {
          uVar11 = uVar11 + 4;
        }
        iVar6 = (int)uVar11;
        if (iVar6 != 0) {
          sVar8 = func_0x82c5d3e8(*(undefined4 *)(iVar4 + 0x7c0));
          iVar5 = func_0x82c911b0(*(undefined4 *)(*(int *)(iVar4 + 0x7c0) + 0x426c));
          uVar7 = (**(code **)(**(int **)(iVar4 + 0x7c0) + 0x180))(*(int **)(iVar4 + 0x7c0));
          if (((uVar7 != 0 || iVar5 == 0) && ((uVar7 & iVar5 == 0) == 0)) &&
             (((((sVar8 == 0xd0 ||
                 ((((sVar8 == 0xd1 || (sVar8 == 0xd2)) || (sVar8 == 0xd3)) ||
                  ((sVar8 == 0xd4 || (sVar8 == 0xd5)))))) ||
                ((sVar8 == 0xd6 ||
                 ((((sVar8 == 0xd7 || (sVar8 == 0xd8)) ||
                   ((sVar8 == 0xd9 || (((sVar8 == 0xda || (sVar8 == 0xdb)) || (sVar8 == 0xf0))))))
                  || ((sVar8 == 0xf1 || (sVar8 == 0xf2)))))))) || (sVar8 == 0xf3)) ||
              (((sVar8 == 0xf6 || (sVar8 == 0xf7)) || ((sVar8 == 0xf8 || (sVar8 == 0xf9)))))))) {
            if (uVar11 != ((longlong)(iVar6 >> 1) + (ulonglong)(iVar6 < 0 && (uVar11 & 1) != 0) &
                          0x7fffffff) * 2) {
              *param_4 = iVar6 + 1;
              func_0x82bb38a0(&piStack_60);
              return 1;
            }
            uVar11 = uVar11 - 1;
          }
        }
        *param_4 = (int)uVar11;
        func_0x82bb38a0(&piStack_60);
        return 1;
      }
      func_0x82bb38a0(&piStack_60);
    }
  }
  return 0;
}

