// rea decompile_all
// name: FUN_82a0f128
// address: 0x82a0f128
// body: available
// range: 0x82a0f128-0x82a0f65f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a96dd742fea14ec12719f593355c3e8ce0c53eb8f6604db7b57c2c046421a4ee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82a0f65c to 0x82efc944 FUN_82efc944 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_tec_probe/seeds.tsv (sha256 6349034c551bbdfa6bde9ee37bdb753d7fa07d6ffd2be5948f93ab41582b718a: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82a0f128(void)

{
  char cVar1;
  uint uVar2;
  int *piVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar3;
  int iVar8;
  int iVar10;
  uint uVar11;
  int iVar12;
  float *pfVar13;
  int *piVar14;
  longlong lVar15;
  undefined4 uVar16;
  longlong local_f0;
  undefined8 local_e8;
  float local_e0;
  float local_dc;
  float local_d8;
  float local_d4;
  float local_d0;
  int local_c0;
  int local_bc;
  int local_b8;
  int local_b4;
  int local_b0;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  int local_80 [4];
  int local_70;
  short sVar9;
  
  piVar4 = (int *)FUN_82efc8f4();
  iVar5 = func_0x828fa780();
  func_0x827a4850(&local_e0,0x14);
  func_0x827a4850(&local_c0,0x14);
  func_0x82ad5140(piVar4);
  uVar11 = piVar4[0xff];
  uVar2 = piVar4[0x101];
  func_0x827a4850(local_80,0x2c);
  if (*(int *)(DAT_83577bac + 4) == 0) {
    iVar10 = 0;
  }
  else {
    iVar10 = *(int *)(*(int *)(DAT_83577bac + 4) + 0xc);
  }
  iVar12 = 0;
  if (0 < iVar10) {
    do {
      cVar1 = *(char *)(iVar5 + 0xb0 + iVar12);
      if (((-1 < cVar1) && (iVar6 = func_0x82ef45b8(DAT_83577bac,iVar12), iVar6 != 0)) &&
         (*(char *)(iVar6 + 0x29) != '\0')) {
        iVar7 = func_0x82ad4e10(piVar4,*(undefined2 *)(iVar6 + 0x24));
        iVar8 = 0;
        if (cVar1 == '\x01') {
          sVar9 = *(short *)(iVar6 + 0x1a);
LAB_82a0f21c:
          iVar8 = (int)sVar9;
        }
        else {
          if (cVar1 == '\x02') {
            sVar9 = *(short *)(iVar6 + 0x1c);
            goto LAB_82a0f21c;
          }
          if (cVar1 == '\x03') {
            sVar9 = *(short *)(iVar6 + 0x1e);
            goto LAB_82a0f21c;
          }
        }
        local_80[iVar7] = local_80[iVar7] + iVar8;
      }
      iVar12 = iVar12 + 1;
    } while (iVar12 < iVar10);
  }
  func_0x8230f170(piVar4 + 0x243,0x80,0xffffffff82010b24,(ulonglong)uVar11 - (ulonglong)uVar2,
                  (ulonglong)uVar11);
  uVar3 = func_0x82921838(piVar4,0xffffffff82112a64);
  uVar3 = func_0x829218c0(piVar4,uVar3);
  func_0x827a4850(&local_f0,4);
  local_f0 = CONCAT44(piVar4 + 0x243,local_f0._4_4_);
  (**(code **)(*piVar4 + 0xd8))(piVar4,uVar3,1,1,&local_f0,0);
  if ((int)uVar11 < (int)uVar2) {
    uVar11 = uVar2;
  }
  if (0 < local_80[0]) {
    local_f0 = (longlong)local_80[0];
    local_e0 = ((float)local_f0 / (float)(longlong)(int)uVar11) * 100.0;
  }
  if (0 < local_80[1]) {
    local_f0 = (longlong)(int)uVar11;
    local_dc = ((float)(longlong)local_80[1] / (float)local_f0) * 100.0;
  }
  if (0 < local_80[2]) {
    local_f0 = (longlong)local_80[2];
    local_d8 = ((float)local_f0 / (float)(longlong)(int)uVar11) * 100.0;
  }
  if (0 < local_80[3]) {
    local_f0 = (longlong)(int)uVar11;
    local_d4 = ((float)(longlong)local_80[3] / (float)local_f0) * 100.0;
  }
  if (0 < local_70) {
    local_f0 = (longlong)(int)uVar11;
    local_d0 = ((float)(longlong)local_70 / (float)local_f0) * 100.0;
  }
  pfVar13 = (float *)((int)&local_e8 + 4);
  local_c0 = (int)local_e0;
  lVar15 = 5;
  local_bc = (int)(local_dc + local_e0);
  local_b8 = (int)(local_d8 + local_dc + local_e0);
  local_b4 = (int)(local_d4 + local_d8 + local_dc + local_e0);
  local_b0 = (int)(local_d0 + local_d4 + local_d8 + local_dc + local_e0);
  local_e8 = (longlong)local_b0;
  piVar14 = piVar4 + 0x103;
  do {
    pfVar13 = pfVar13 + 1;
    func_0x8230f170(piVar14,0x80,0xffffffff82117338,(double)*pfVar13);
    lVar15 = lVar15 + -1;
    piVar14 = piVar14 + 0x40;
  } while (lVar15 != 0);
  uVar3 = func_0x82921838(piVar4,0xffffffff82117324);
  uVar3 = func_0x829218c0(piVar4,uVar3);
  func_0x827a4850(&local_a0,0x14);
  local_9c = piVar4 + 0x143;
  local_98 = piVar4 + 0x183;
  local_94 = piVar4 + 0x1c3;
  local_90 = piVar4 + 0x203;
  local_a0 = piVar4 + 0x103;
  (**(code **)(*piVar4 + 0xd8))(piVar4,uVar3,5,5,&local_a0,0);
  iVar5 = local_c0;
  uVar3 = func_0x82a98278(piVar4,0xffffffff821033f8);
  uVar3 = func_0x82921030(uVar3,5);
  func_0x82926d10(uVar3,iVar5,1);
  iVar5 = local_bc;
  uVar3 = func_0x82a98278(piVar4,0xffffffff821033f8);
  uVar3 = func_0x82921030(uVar3,4);
  func_0x82926d10(uVar3,iVar5,1);
  iVar5 = local_b8;
  uVar3 = func_0x82a98278(piVar4,0xffffffff821033f8);
  uVar3 = func_0x82921030(uVar3,3);
  func_0x82926d10(uVar3,iVar5,1);
  iVar5 = local_b4;
  uVar3 = func_0x82a98278(piVar4,0xffffffff821033f8);
  uVar3 = func_0x82921030(uVar3,2);
  func_0x82926d10(uVar3,iVar5,1);
  iVar5 = local_b0;
  uVar3 = func_0x82a98278(piVar4,0xffffffff821033f8);
  uVar3 = func_0x82921030(uVar3,1);
  func_0x82926d10(uVar3,iVar5,1);
  iVar5 = func_0x828fa750();
  if (iVar5 == 0) {
    uVar16 = 0;
  }
  else {
    uVar16 = *(undefined4 *)(iVar5 + 0x4c);
  }
  uVar3 = func_0x82921780(piVar4,0);
  uVar3 = func_0x82921030(uVar3,0);
  func_0x82926d10(uVar3,uVar16,1);
  FUN_82efc944();
  return;
}

