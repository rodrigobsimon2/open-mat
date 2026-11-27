// rea decompile_all
// name: FUN_82c32a50
// address: 0x82c32a50
// body: available
// range: 0x82c32a50-0x82c32c5f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1101c03accdbea279499e8c938af76fe620799d631fd288bf2eb1beef717f63f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_commit_probe/seeds.tsv (sha256 eb9e12837f08baa51f333471d76252894714e3832a7f2e64be84881f17d36a8d: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c32a50(void)

{
  bool bVar1;
  int iVar4;
  int iVar5;
  undefined8 uVar2;
  longlong lVar3;
  int *piVar6;
  code *pcVar7;
  uint uVar8;
  uint uVar9;
  undefined4 *puVar10;
  int *piVar11;
  int iVar12;
  undefined1 uStack_80;
  undefined1 auStack_70 [4];
  int iStack_6c;
  
  iVar4 = FUN_82efc8f0();
  func_0x8324bda4(iVar4 + 0x58);
  *(undefined4 *)(iVar4 + 0x74) = 1;
  iVar5 = func_0x8275d860(0xffffffffffffffff);
  if (iVar5 != 0) {
    func_0x827609d0(uRam833c8ae4,0xffffffffffffffff);
  }
  puVar10 = *(undefined4 **)(iVar4 + 0x18);
  if (puVar10 != *(undefined4 **)(iVar4 + 0x1c)) {
    do {
      func_0x82e25230(*puVar10);
      puVar10 = puVar10 + 2;
    } while (puVar10 != *(undefined4 **)(iVar4 + 0x1c));
  }
  iVar5 = *(int *)(iVar4 + 0x1c);
  if (*(int *)(iVar4 + 0x18) != iVar5) {
    uVar2 = func_0x82e1beb0(iVar5,iVar5,*(int *)(iVar4 + 0x18),uStack_80);
    func_0x82c44690(uVar2,*(undefined4 *)(iVar4 + 0x1c),iVar4 + 0x24,uStack_80);
    *(int *)(iVar4 + 0x1c) = (int)uVar2;
  }
  iVar5 = 0;
  bVar1 = false;
  uVar8 = 0;
  do {
    uVar9 = 0;
    if (*(int *)(iVar4 + 0x54) != 0) {
      piVar11 = (int *)(iVar4 + 0x2c);
      do {
        iVar12 = *piVar11;
        if (iVar12 != 0) {
          if (uVar8 == 0) {
            iVar12 = *(int *)(iVar12 + 0xd04);
          }
          else if (uVar8 == 1) {
            iVar12 = *(int *)(iVar12 + 0xd08);
          }
          else {
            if (2 < uVar8) goto LAB_82c32bdc;
            iVar12 = *(int *)(iVar12 + 0xd0c);
          }
          if (iVar12 != 0) {
            if (!bVar1) {
              lVar3 = func_0x8275d860(0xffffffffffffffff);
              func_0x8273d210(uRam833c7ce0,iVar12,lVar3 + 0x20);
              bVar1 = true;
            }
            if (uVar8 == 0) {
              piVar6 = (int *)*piVar11;
              pcVar7 = *(code **)(*piVar6 + 0x74);
LAB_82c32bc0:
              (*pcVar7)(piVar6,iVar12);
            }
            else {
              if (uVar8 == 1) {
                piVar6 = (int *)*piVar11;
                pcVar7 = *(code **)(*piVar6 + 0x15c);
                goto LAB_82c32bc0;
              }
              if (uVar8 < 3) {
                piVar6 = (int *)*piVar11;
                pcVar7 = *(code **)(*piVar6 + 0x160);
                goto LAB_82c32bc0;
              }
            }
            iStack_6c = iVar12;
            func_0x82761248(auStack_70);
            iVar5 = iVar12;
          }
        }
LAB_82c32bdc:
        uVar9 = uVar9 + 1;
        piVar11 = piVar11 + 1;
      } while (uVar9 < *(uint *)(iVar4 + 0x54));
    }
    uVar8 = uVar8 + 1;
    if (2 < (int)uVar8) {
      if (iVar5 != 0) {
        func_0x8273d0e0(0x3ff0000000000000,uRam833c7ce0,iVar5);
      }
      *(undefined4 *)(iVar4 + 0x54) = 0;
      puVar10 = (undefined4 *)(iVar4 + 0x28);
      lVar3 = 10;
      do {
        puVar10 = puVar10 + 1;
        *puVar10 = 0;
        lVar3 = lVar3 + -1;
      } while (lVar3 != 0);
      *(undefined4 *)(iVar4 + 0x74) = 0;
      func_0x8324bdb4(iVar4 + 0x58);
      func_0x827a6528(uRam833df0c0,*(undefined4 *)(iVar4 + 0x28));
      return;
    }
  } while( true );
}

