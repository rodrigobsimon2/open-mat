// rea decompile_all
// name: entry
// address: 0x82cb6010
// body: available
// range: 0x82cb6010-0x82cb61db inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 08d48c026bed7e9f6ba85b7781969f726cb50a8107b461d82467043fa1912d07
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_result_probe/seeds.tsv (sha256 e2c45094dd6d9c7b1d5f3a0934430af68b2a9569367e86f909b724a81c6a3139: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong entry(int param_1,int param_2,longlong param_3)

{
  byte bVar1;
  ulonglong uVar2;
  
  uVar2 = (ulonglong)*(uint *)(param_2 + 0x5638);
  bVar1 = 0;
  if (uVar2 < 0x4a303601) {
    if (uVar2 != 0x4a303600) {
      if (uVar2 < 0x47303701) {
        if (uVar2 != 0x47303700) {
          if (0x44303500 < uVar2) {
            uVar2 = uVar2 - 0x47303500;
            goto joined_r0x82cb6168;
          }
          if ((uVar2 != 0x44303500) &&
             (((uVar2 = uVar2 - 0x43303500, uVar2 != 0 && ((uVar2 & 0xffffffff) != 0x100)) &&
              ((uVar2 & 0xffffffff) != 0x200)))) goto LAB_82cb619c;
        }
      }
      else if (uVar2 < 0x49303601) {
        if ((uVar2 != 0x49303600) && ((uVar2 != 0x48303500 && (uVar2 != 0x49303500))))
        goto LAB_82cb619c;
      }
      else if ((uVar2 != 0x49303700) && (uVar2 != 0x4a303500)) goto LAB_82cb619c;
    }
  }
  else if (uVar2 < 0x4c323001) {
    if (uVar2 != 0x4c323000) {
      if (uVar2 < 0x4c303501) {
        if ((uVar2 != 0x4c303500) && ((uVar2 != 0x4a313000 && (uVar2 != 0x4b303500))))
        goto LAB_82cb619c;
      }
      else if ((uVar2 - 0x4c303600 != 0) && ((uVar2 - 0x4c303600 & 0xffffffff) != 0xff00))
      goto LAB_82cb619c;
    }
  }
  else if (uVar2 < 0x4d313001) {
    if (uVar2 != 0x4d313000) {
      uVar2 = uVar2 - 0x4d303500;
joined_r0x82cb6168:
      if ((uVar2 != 0) && ((uVar2 & 0xffffffff) != 0x100)) goto LAB_82cb619c;
    }
  }
  else if ((uVar2 != 0x4d313100) && (uVar2 != 0x4e313100)) goto LAB_82cb619c;
  bVar1 = 1;
LAB_82cb619c:
  if (param_1 == 4) {
    return (-(ulonglong)(param_3 != 0 & bVar1) & 7) + 8;
  }
  return ((-(ulonglong)bVar1 & 0xf) << 0x20 | -(ulonglong)bVar1 & 9) + 7;
}

