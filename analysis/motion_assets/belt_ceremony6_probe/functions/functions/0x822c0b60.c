// rea decompile_all
// name: FUN_822c0b60
// address: 0x822c0b60
// body: available
// range: 0x822c0b60-0x822c0d43 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6d72d855cd4293c21836daa270cbe807907e5e873e81f890e5cc9e8156048c83
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony6_probe/seeds.tsv (sha256 7e7896bb7aeb9a98731b49ec2149e5ea2b3f4dbd9ebab2e1fe0bef52c58baaa3: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_822c0b60(undefined4 param_1,undefined4 param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  int iVar10;
  int *piVar11;
  int iVar12;
  undefined8 uVar13;
  
  uVar13 = FUN_82efc8e4();
  iVar1 = (int)((ulonglong)uVar13 >> 0x20);
  iVar5 = (int)uVar13;
  if ((iVar5 != 0) && (param_3 != (int *)0x0)) {
    iVar9 = 0;
    iVar2 = func_0x822bcb18();
    param_3[0x617] = 1;
    iVar10 = 0;
    param_3[0x618] = 0x7fffffff;
    param_3[0x618] = *(int *)(iVar2 + 4);
    param_3[0x40] = (uint)*(ushort *)**(undefined4 **)(iVar2 + 0x444);
    if (0 < *(int *)(iVar2 + 0xc)) {
      iVar2 = 0;
      iVar7 = 0;
      piVar8 = param_3 + 0x61a;
      do {
        func_0x822bccd0(iVar1,iVar5,iVar10,iVar9);
        piVar11 = (int *)(iVar2 + *(int *)(iVar1 + 0x18));
        if (piVar11[0x12] == 0) {
          uVar4 = func_0x822bb478(iVar7 + *(int *)(iVar1 + 0x444));
          iVar6 = piVar11[1];
          iVar3 = *piVar11;
          uVar4 = uVar4 & 0xffff;
          iVar12 = 0;
          piVar8[1] = uVar4;
          *piVar8 = iVar6;
          piVar8[-1] = iVar3;
          if (uVar4 != 0) {
            do {
              iVar3 = (**(code **)(*param_3 + 0x10))(param_3);
              if (iVar3 == 0) break;
              func_0x822bff88(iVar1,iVar5,iVar3,iVar10,iVar12);
              func_0x822bef40(iVar1,iVar5,iVar3,iVar10,iVar12);
              func_0x822bf268(iVar1,iVar5,iVar3,param_3,iVar10,iVar12);
              func_0x822bfa08(iVar1,iVar5,iVar3);
              func_0x822bee30(iVar1,iVar5,iVar3,iVar10,iVar12);
              iVar12 = iVar12 + 1;
              iVar9 = iVar9 + 1;
            } while (iVar12 < (int)uVar4);
          }
        }
        else {
          iVar3 = (**(code **)(*param_3 + 0x10))(param_3);
          if (iVar3 != 0) {
            func_0x822bed88(iVar1,iVar3,iVar10);
            iVar9 = iVar9 + 1;
            *(int *)(iVar1 + 0x4d8) = *(int *)(iVar1 + 0x4d8) + 1;
          }
          piVar8[-1] = 0x7fffffff;
          *piVar8 = 0x7fffffff;
          piVar8[1] = 1;
        }
        iVar10 = iVar10 + 1;
        iVar7 = iVar7 + 8;
        iVar2 = iVar2 + 0x88;
        piVar8 = piVar8 + 4;
      } while (iVar10 < *(int *)(iVar1 + 0xc));
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

