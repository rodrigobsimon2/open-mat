// rea decompile_all
// name: FUN_82907318
// address: 0x82907318
// body: available
// range: 0x82907318-0x829076f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82907318(undefined8 param_1,undefined8 param_2,int param_3,int param_4,int param_5)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  bool bVar5;
  int iVar6;
  ulonglong uVar7;
  int iVar8;
  undefined8 uVar9;
  byte bVar10;
  undefined8 uVar11;
  uint3 *puVar12;
  undefined4 local_50;
  int local_4c [19];
  
  uVar7 = FUN_82efc8f8();
  if ((uVar7 & 0xffffffff) == 0) {
    return 0;
  }
  bVar5 = false;
  if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) || (param_3 < 0)) ||
     (*(int *)(DAT_8357498c + 4) <= param_3)) {
    puVar12 = (uint3 *)0x0;
  }
  else {
    puVar12 = (uint3 *)(param_3 * 8 + *(int *)(DAT_8357498c + 8));
  }
  cVar1 = *(char *)puVar12;
  cVar2 = *(char *)((int)puVar12 + 1);
  cVar3 = (char)*puVar12;
  uVar11 = 0xffffffffe68c2279;
  cVar4 = *(char *)((int)puVar12 + 5);
  local_50 = (uint)*puVar12 << 8;
  if (param_5 != 0) {
    if (cVar1 == 'A') {
      if (((cVar2 != '0') || (cVar3 != '2')) && ((cVar2 != '0' || (cVar3 != '3')))) {
        if ((cVar2 != '0') || (cVar3 != '5')) goto LAB_8290741c;
        goto LAB_829074bc;
      }
      bVar10 = 0x30;
    }
    else {
LAB_8290741c:
      if (((((cVar1 != 'N') || ((cVar2 != '0' || (cVar3 != '0')))) &&
           ((cVar1 != 'A' || ((cVar2 != '0' || (cVar3 != '6')))))) &&
          ((cVar1 != 'N' || ((cVar2 != '0' || (cVar3 != '1')))))) &&
         (((cVar1 != 'A' || ((cVar2 != '0' || (cVar3 != '7')))) &&
          ((cVar1 != 'N' || ((cVar2 != '0' || (cVar3 != '2')))))))) goto LAB_829074dc;
LAB_829074bc:
      bVar10 = 0x31;
    }
    uVar11 = 0x60e28316;
    local_50 = CONCAT13(0x41,CONCAT12(0x2d,(ushort)bVar10 << 8));
  }
LAB_829074dc:
  local_4c[0] = 0;
  iVar8 = func_0x82ed41d8(uVar11,local_50,local_4c,0,0);
  iVar6 = DAT_8344a8ac;
  if ((iVar8 != 0) && (local_4c[0] != 0)) {
    if ((*(char *)puVar12 == 'M') &&
       ((*(char *)((int)puVar12 + 1) == '1' && ((char)*puVar12 == '5')))) {
      bVar5 = true;
    }
    if (DAT_8344a8ac != 0) {
      func_0x82b29b88(DAT_8344a8ac,0);
      func_0x82b29c10(iVar6,uVar11);
      func_0x82b29d10(iVar6,0x83,0xffffffff82004128);
      uVar11 = func_0x82b29cb0(iVar6,local_4c[0],0);
      if ((((param_4 == 0) || (cVar4 == '\0')) || (cVar4 == '\x03')) ||
         ((*(char *)puVar12 == 'B' &&
          (((*(char *)((int)puVar12 + 1) == '0' && ((char)*puVar12 == '6')) ||
           ((*(char *)((int)puVar12 + 1) == '1' && ((char)*puVar12 == '0')))))))) {
        func_0x827a0a78(uVar7,param_2,uVar11);
        return 1;
      }
      if (bVar5) {
        if (*(char *)((int)puVar12 + 3) == '0') goto LAB_82907630;
      }
      else if (*(char *)((int)puVar12 + 3) == '1') {
LAB_82907630:
        func_0x82b29b88(iVar6,1);
        func_0x82b29c10(iVar6,0x50c5d78);
        if (cVar4 == '\x01') {
          uVar9 = 0x16ea1dce;
        }
        else {
          uVar9 = 0x16ea1dcc;
        }
        uVar9 = func_0x82b29cb0(iVar6,uVar9,0);
        func_0x8230f170(uVar7,param_2,0xffffffff8200fbf8,uVar11,uVar9);
        return 1;
      }
      func_0x82b29b88(iVar6,1);
      func_0x82b29c10(iVar6,0x50c5d78);
      if (cVar4 == '\x01') {
        uVar9 = 0x16ea1dc9;
      }
      else {
        uVar9 = 0x16ea1dcf;
      }
      uVar9 = func_0x82b29cb0(iVar6,uVar9,0);
      func_0x8230f170(uVar7,param_2,0xffffffff8200fbf8,uVar11,uVar9);
      return 1;
    }
  }
  return 0;
}

