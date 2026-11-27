// rea decompile_all
// name: FUN_82ed62c8
// address: 0x82ed62c8
// body: available
// range: 0x82ed62c8-0x82ed690b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ed62c8(void)

{
  int *piVar1;
  int iVar2;
  
  FUN_82efc908();
  iVar2 = DAT_83532814;
  if (DAT_83532814 != 0) {
    func_0x828d5820(DAT_83532814);
    func_0x8279dfd0(iVar2,1);
    DAT_83532814 = 0;
  }
  if (DAT_83576ffc != 0) {
    func_0x8279dfd0(DAT_83576ffc,1);
    DAT_83576ffc = 0;
  }
  if (DAT_83576ff8 != 0) {
    func_0x8279dfd0(DAT_83576ff8,1);
    DAT_83576ff8 = 0;
  }
  iVar2 = DAT_835327f4;
  if (DAT_835327f4 != 0) {
    func_0x828d5820(DAT_835327f4);
    func_0x8279dfd0(iVar2,1);
    DAT_835327f4 = 0;
  }
  iVar2 = DAT_83576fe4;
  if (DAT_83576fe4 != 0) {
    func_0x828d5820(DAT_83576fe4);
    func_0x8279dfd0(iVar2,1);
    DAT_83576fe4 = 0;
  }
  iVar2 = DAT_83574a78;
  if (DAT_83574a78 != 0) {
    func_0x828d5820(DAT_83574a78);
    func_0x8279dfd0(iVar2,1);
  }
  iVar2 = DAT_8344add0;
  DAT_83574a78 = 0;
  if (DAT_8344add0 != 0) {
    func_0x82bdf338(DAT_8344add0);
    func_0x8279dfd0(iVar2,1);
    DAT_8344add0 = 0;
  }
  if (DAT_83576ff4 != 0) {
    func_0x8279dfd0(DAT_83576ff4,1);
    DAT_83576ff4 = 0;
  }
  if (DAT_83577bfc != (undefined4 *)0x0) {
    (**(code **)*DAT_83577bfc)(DAT_83577bfc,1);
  }
  DAT_83577bfc = (undefined4 *)0x0;
  if (DAT_83577bf8 != (undefined4 *)0x0) {
    (**(code **)*DAT_83577bf8)(DAT_83577bf8,1);
  }
  iVar2 = DAT_83532980;
  DAT_83577bf8 = (undefined4 *)0x0;
  if (DAT_83532980 != 0) {
    func_0x828d5820(DAT_83532980);
    func_0x8279dfd0(iVar2,1);
    DAT_83532980 = 0;
  }
  iVar2 = DAT_83577c10;
  if (DAT_83577c10 != 0) {
    func_0x828d5820(DAT_83577c10);
    func_0x8279dfd0(iVar2,1);
    DAT_83577c10 = 0;
  }
  iVar2 = DAT_83577c0c;
  if (DAT_83577c0c != 0) {
    func_0x828d5820(DAT_83577c0c);
    func_0x8279dfd0(iVar2,1);
    DAT_83577c0c = 0;
  }
  iVar2 = DAT_8344fb94;
  if (DAT_8344fb94 != 0) {
    func_0x828d5820(DAT_8344fb94);
    func_0x8279dfd0(iVar2,1);
    DAT_8344fb94 = 0;
  }
  iVar2 = DAT_8344fb90;
  if (DAT_8344fb90 != 0) {
    func_0x828d5820(DAT_8344fb90);
    func_0x8279dfd0(iVar2,1);
    DAT_8344fb90 = 0;
  }
  iVar2 = DAT_83577bc0;
  if (DAT_83577bc0 != 0) {
    func_0x82efa5d0(DAT_83577bc0);
    func_0x8279dfd0(iVar2,1);
    DAT_83577bc0 = 0;
  }
  iVar2 = DAT_8344fb98;
  if (DAT_8344fb98 != 0) {
    func_0x828d5820(DAT_8344fb98);
    func_0x8279dfd0(iVar2,1);
    DAT_8344fb98 = 0;
  }
  if (DAT_83577c14 != (undefined4 *)0x0) {
    (**(code **)*DAT_83577c14)(DAT_83577c14,1);
    DAT_83577c14 = (undefined4 *)0x0;
  }
  if (DAT_83577770 != 0) {
    func_0x8279dfd0(DAT_83577770,1);
  }
  DAT_83577770 = 0;
  if (DAT_8357776c != 0) {
    func_0x8279dfd0(DAT_8357776c,1);
  }
  DAT_8357776c = 0;
  if (DAT_83577be0 != (int *)0x0) {
    piVar1 = (int *)*DAT_83577be0;
    if ((piVar1 != (int *)0x0) && (piVar1 != (int *)0x0)) {
      (**(code **)(*piVar1 + 4))(piVar1,1);
    }
    *DAT_83577be0 = 0;
    piVar1 = DAT_83577be0;
    if (DAT_83577be0 != (int *)0x0) {
      func_0x828d5820(DAT_83577be0);
      func_0x8279dfd0(piVar1,1);
    }
  }
  DAT_83577be0 = (int *)0x0;
  if (DAT_83577768 != (int *)0x0) {
    piVar1 = (int *)*DAT_83577768;
    if ((piVar1 != (int *)0x0) && (piVar1 != (int *)0x0)) {
      (**(code **)(*piVar1 + 4))(piVar1,1);
    }
    *DAT_83577768 = 0;
    if (DAT_83577768 != (int *)0x0) {
      func_0x8279dfd0(DAT_83577768,1);
    }
  }
  DAT_83577768 = (int *)0x0;
  if (DAT_835327f8 != 0) {
    func_0x8279dfd0(DAT_835327f8,1);
  }
  DAT_835327f8 = 0;
  if (DAT_8357498c != (undefined4 *)0x0) {
    (**(code **)*DAT_8357498c)(DAT_8357498c,1);
  }
  DAT_8357498c = (undefined4 *)0x0;
  if (DAT_83574988 != (undefined4 *)0x0) {
    (**(code **)*DAT_83574988)(DAT_83574988,1);
  }
  iVar2 = DAT_8344ac8c;
  DAT_83574988 = (undefined4 *)0x0;
  if (DAT_8344ac8c != 0) {
    func_0x828d5820(DAT_8344ac8c);
    func_0x8279dfd0(iVar2,1);
    DAT_8344ac8c = 0;
  }
  iVar2 = DAT_8344adb4;
  if (DAT_8344adb4 != 0) {
    func_0x828d5820(DAT_8344adb4);
    func_0x8279dfd0(iVar2,1);
    DAT_8344adb4 = 0;
  }
  if (DAT_83577004 != 0) {
    func_0x8279dfd0(DAT_83577004,1);
    DAT_83577004 = 0;
  }
  iVar2 = DAT_83576fc4;
  if (DAT_83576fc4 != 0) {
    func_0x828d5820(DAT_83576fc4);
    func_0x8279dfd0(iVar2,1);
  }
  iVar2 = DAT_83576fc0;
  DAT_83576fc4 = 0;
  if (DAT_83576fc0 != 0) {
    func_0x828d5820(DAT_83576fc0);
    func_0x8279dfd0(iVar2,1);
  }
  DAT_83576fc0 = 0;
  if (DAT_83576fd8 != 0) {
    func_0x8279dfd0(DAT_83576fd8,1);
    DAT_83576fd8 = 0;
  }
  iVar2 = DAT_83541e0c;
  if (DAT_83541e0c != 0) {
    func_0x82e96ea8(DAT_83541e0c);
    func_0x8279dfd0(iVar2,1);
    DAT_83541e0c = 0;
  }
  iVar2 = DAT_8344adb0;
  if (DAT_8344adb0 != 0) {
    func_0x82bd5588(DAT_8344adb0);
    func_0x8279dfd0(iVar2,1);
    DAT_8344adb0 = 0;
  }
  DAT_83577bd8 = 0;
  if (DAT_83577bdc != 0) {
    func_0x8279dfd0(DAT_83577bdc,1);
  }
  DAT_83577bdc = 0;
  if (DAT_835749f0 != (undefined4 *)0x0) {
    (**(code **)*DAT_835749f0)(DAT_835749f0,1);
  }
  DAT_835749f0 = (undefined4 *)0x0;
  if (DAT_83574a0c != 0) {
    func_0x82bccc90();
  }
  return;
}

