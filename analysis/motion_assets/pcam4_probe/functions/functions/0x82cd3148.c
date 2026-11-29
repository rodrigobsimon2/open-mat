// rea decompile_all
// name: FUN_82cd3148
// address: 0x82cd3148
// body: available
// range: 0x82cd3148-0x82cd3327 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f17ed084479d905892c20e2ccf421ca34ca8184ad59b4ac513f7d3b7085740f0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam4_probe/seeds.tsv (sha256 e6d2337e54b889657ccf4f53c3cd48b4f1cc0a7614952a5ac33df61b30c3fbd3: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cd3148(void)

{
  int *piVar1;
  float *pfVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  float local_90;
  float local_88;
  undefined1 auStack_80 [128];
  
  FUN_82efc900();
  pfVar2 = (float *)FUN_82efd1b0();
  iVar7 = 0;
  iVar8 = 0;
  dVar10 = 0.0;
  iVar9 = 0x17c;
  *pfVar2 = 0.0;
  pfVar2[1] = 0.0;
  pfVar2[2] = 0.0;
  pfVar2[3] = 1.0;
  dVar14 = dVar10;
  dVar15 = dVar10;
  dVar16 = dVar10;
  dVar12 = dVar10;
  dVar17 = dVar10;
  do {
    if ((-1 < iVar8) && (iVar8 < 10)) {
      piVar1 = *(int **)(iVar9 + DAT_83574a08);
      if ((piVar1 != (int *)0x0) && (piVar1[0xbbe] != 0)) {
        iVar3 = (**(code **)(*piVar1 + 0xb8))(piVar1);
        if (((iVar3 == 0) && (piVar1[0xb74] != 0)) && (piVar1[0x154c] == 0)) {
          puVar4 = (undefined8 *)(**(code **)(*piVar1 + 0xc))(auStack_80,piVar1);
          uVar6 = *puVar4;
          uVar5 = puVar4[1];
          iVar3 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[0x168]);
          dVar11 = (double)*(float *)(iVar3 + 0x34);
          local_90 = (float)((ulonglong)uVar6 >> 0x20);
          dVar13 = (double)local_90;
          local_88 = (float)((ulonglong)uVar5 >> 0x20);
          if (iVar7 == 0) {
            dVar12 = (double)local_88;
            dVar10 = dVar13;
            dVar14 = dVar13;
            dVar15 = dVar11;
            dVar16 = dVar11;
            dVar17 = dVar12;
          }
          else {
            if (dVar13 < dVar10) {
              dVar10 = dVar13;
            }
            if (dVar14 < dVar13) {
              dVar14 = dVar13;
            }
            if (dVar11 < dVar15) {
              dVar15 = dVar11;
            }
            if (dVar16 < dVar11) {
              dVar16 = dVar11;
            }
            dVar11 = (double)local_88;
            if (dVar11 < dVar12) {
              dVar12 = dVar11;
            }
            if (dVar17 < dVar11) {
              dVar17 = dVar11;
            }
          }
          iVar7 = iVar7 + 1;
          if (1 < iVar7) break;
        }
      }
    }
    iVar9 = iVar9 + 4;
    iVar8 = iVar8 + 1;
  } while (iVar9 < 0x1a4);
  *pfVar2 = (float)(dVar14 + dVar10) * 0.5;
  pfVar2[1] = (float)(dVar16 + dVar15) * 0.5;
  pfVar2[2] = (float)(dVar17 + dVar12) * 0.5;
  FUN_82efd1fc(pfVar2);
  return;
}

