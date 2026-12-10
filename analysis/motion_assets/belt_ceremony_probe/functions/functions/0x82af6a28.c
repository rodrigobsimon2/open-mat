// rea decompile_all
// name: FUN_82af6a28
// address: 0x82af6a28
// body: available
// range: 0x82af6a28-0x82af6ad7 inclusive
// range: 0x82af6b18-0x82af6d93 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2ccd0fd19ba23515b96764295a833cdf4d06fa2b18313812175df08ee803f29e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony_probe/seeds.tsv (sha256 deba3ed3c2dbfb4da001c7df174b4fd8d4d31873044c3b997cb89273927cf519: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82af6a28(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  undefined4 in_r6;
  undefined4 in_r8;
  undefined4 in_r9;
  short sVar6;
  int iVar7;
  undefined2 *puVar8;
  undefined8 uVar9;
  int local_50;
  int local_4c [19];
  
  uVar9 = FUN_82efc8f8();
  iVar1 = (int)((ulonglong)uVar9 >> 0x20);
  iVar7 = iVar1 + 0xb0;
  uVar2 = func_0x82a77658(iVar7);
  local_50 = 0;
  local_4c[0] = 0;
  func_0x82af6518(uVar2,local_4c,&local_50);
  iVar4 = local_50;
  if (local_50 == 0) {
    func_0x827a0a78(in_r8,in_r9,&DAT_82010980);
    halt_baddata();
  }
  iVar3 = func_0x829741b0(*(undefined4 *)((int)uVar9 + 0x284));
  puVar8 = (undefined2 *)(((iVar4 - iVar3) + -1) * 0x10 + local_4c[0]);
  switch(in_r6) {
  case 0:
    uVar2 = func_0x828fedb8(iVar7,"MatchTypeSTR");
    uVar2 = func_0x828fedb0(iVar7,uVar2);
    iVar4 = func_0x82969588(uVar2,(int)*(char *)(puVar8 + 6));
    if (*(int *)(iVar4 + 0x20) < 1) {
LAB_82af6b54:
      uVar2 = 0;
    }
    else {
      uVar2 = *(undefined4 *)(iVar4 + 0x24);
    }
    goto LAB_82af6b58;
  case 1:
    sVar6 = puVar8[3];
    if (((sVar6 == 1) || (sVar6 == 2)) || (sVar6 == 3)) {
      pcVar5 = "WeightChampionSTR";
    }
    else {
      pcVar5 = "WeightBoutSTR";
    }
    uVar2 = func_0x828fedb8(iVar7,pcVar5);
    uVar2 = func_0x828fedb0(iVar7,uVar2);
    iVar4 = func_0x82969588(uVar2,*puVar8);
    if (*(int *)(iVar4 + 0x20) < 1) goto LAB_82af6b54;
    uVar2 = *(undefined4 *)(iVar4 + 0x24);
LAB_82af6b58:
    uVar2 = func_0x828ff010(iVar1,uVar2);
    func_0x827a0a78(in_r8,in_r9,uVar2);
    break;
  case 2:
    func_0x828ffbb8(iVar1,(int)(short)puVar8[1],in_r8,in_r9);
    break;
  case 3:
    func_0x828ff7c0(iVar1,(int)(short)puVar8[1],in_r8,in_r9);
    break;
  case 4:
    func_0x828ff8b0(iVar1,(int)(short)puVar8[1],in_r8,in_r9);
    break;
  case 5:
    func_0x828ff748(iVar1,(int)(short)puVar8[1],in_r8,in_r9);
    break;
  case 6:
    func_0x82900110(iVar1,(int)(short)puVar8[1],in_r8,in_r9,0);
    break;
  case 7:
    func_0x828ff330(iVar1,(int)(short)puVar8[1],2,in_r8,in_r9);
    break;
  case 8:
    func_0x828ffbb8(iVar1,(int)(short)puVar8[2],in_r8,in_r9);
    break;
  case 9:
    func_0x828ff7c0(iVar1,(int)(short)puVar8[2],in_r8,in_r9);
    break;
  case 10:
    func_0x828ff8b0(iVar1,(int)(short)puVar8[2],in_r8,in_r9);
    break;
  case 0xb:
    func_0x828ff748(iVar1,(int)(short)puVar8[2],in_r8,in_r9);
    break;
  case 0xc:
    func_0x82900110(iVar1,(int)(short)puVar8[2],in_r8,in_r9,0);
    break;
  case 0xd:
    func_0x828ff330(iVar1,(int)(short)puVar8[2],2,in_r8,in_r9);
    break;
  case 0xe:
    sVar6 = puVar8[1];
    goto LAB_82af6d78;
  case 0xf:
    sVar6 = puVar8[2];
LAB_82af6d78:
    func_0x828ff638(iVar1,(int)sVar6,in_r8,in_r9);
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

