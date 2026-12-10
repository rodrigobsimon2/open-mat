// rea decompile_all
// name: FUN_822c5c90
// address: 0x822c5c90
// body: available
// range: 0x822c5c90-0x822c5ea3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6d72d855cd4293c21836daa270cbe807907e5e873e81f890e5cc9e8156048c83
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony6_probe/seeds.tsv (sha256 7e7896bb7aeb9a98731b49ec2149e5ea2b3f4dbd9ebab2e1fe0bef52c58baaa3: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_822c5c90(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar8;
  short *local_70;
  int local_6c;
  
  uVar8 = FUN_82efc8e8();
  iVar2 = (int)((ulonglong)uVar8 >> 0x20);
  puVar5 = (undefined4 *)uVar8;
  puVar5[2] = 0;
  puVar5[3] = 0;
  *puVar5 = 0x7fffffff;
  puVar5[1] = 0x35;
  puVar5[4] = 1;
  puVar5[5] = 0;
  puVar5[6] = 0;
  puVar5[7] = 2;
  puVar5[8] = 0;
  puVar5[9] = 0;
  puVar5[10] = 0;
  puVar5[0xb] = 0;
  puVar5[0xc] = 0;
  puVar5[0xd] = 0;
  puVar5[0xe] = 0xffffffff;
  iVar3 = func_0x822c4348(iVar2,&local_70);
  if ((((iVar3 != 0) && (local_70 != (short *)0x0)) && (local_6c != 0)) && (0 < local_70[1])) {
    uVar4 = func_0x8279c6c8();
    func_0x8279d358(0x1b);
    iVar3 = local_70[1] * 0x88;
    if (0x1e1e1e1 < (uint)(int)local_70[1]) {
      iVar3 = -1;
    }
    iVar3 = func_0x827a9df0(iVar3);
    puVar5[5] = iVar3;
    if (iVar3 != 0) {
      *(undefined4 *)(iVar2 + 0x1b0) = 0;
      iVar3 = 0;
      *(undefined4 *)(iVar2 + 0x1b4) = 1;
      *(undefined4 *)(iVar2 + 0x1b8) = 0xffffffff;
      *(undefined4 *)(iVar2 + 0x1bc) = 0xffffffff;
      *(undefined4 *)(iVar2 + 0x1c0) = 0xffffffff;
      sVar1 = local_70[1];
      puVar5[2] = (int)sVar1;
      if (0 < sVar1) {
        iVar6 = 0;
        iVar7 = local_6c;
        do {
          func_0x822c5a20(iVar2,iVar6 + puVar5[5],iVar7);
          iVar3 = iVar3 + 1;
          iVar7 = iVar7 + 0x40;
          iVar6 = iVar6 + 0x88;
        } while (iVar3 < (int)puVar5[2]);
      }
      iVar3 = FUN_822c2620(iVar2,puVar5[5],puVar5[2]);
      puVar5[2] = iVar3;
      if (0 < iVar3) {
        sVar1 = *local_70;
        puVar5[3] = 1;
        puVar5[1] = (int)sVar1;
        puVar5[6] = 0;
        puVar5[7] = 2;
        puVar5[8] = 0;
        puVar5[9] = 0;
        puVar5[10] = 0;
        puVar5[0xb] = 0;
        puVar5[0xc] = 0;
        puVar5[0xd] = 0;
        puVar5[0xe] = 0xffffffff;
        puVar5[6] = *(undefined4 *)(iVar2 + 0x1ac);
        puVar5[7] = *(undefined4 *)(iVar2 + 0x15c);
        puVar5[8] = *(undefined4 *)(iVar2 + 0xa8);
        puVar5[10] = *(undefined4 *)(iVar2 + 0x164);
        puVar5[0xb] = *(undefined4 *)(iVar2 + 0x160);
        puVar5[0xc] = *(undefined4 *)(iVar2 + 0xe4);
        puVar5[0xd] = *(undefined4 *)(iVar2 + 0xcc);
        puVar5[0xe] = *(undefined4 *)(iVar2 + 0xf0);
        func_0x8279d358(uVar4);
        halt_baddata();
      }
      if (puVar5[5] != 0) {
        func_0x8279dfd0(puVar5[5],2);
      }
      puVar5[5] = 0;
    }
    func_0x8279d358(uVar4);
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

