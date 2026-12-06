//! Read-only access to the running game process (Windows only).
//!
//! UFC3ReX (`ufc3.exe`) and Xenia map guest address `a` at host `a + 0x1_0000_0000`.
//! The handle is opened with PROCESS_VM_READ only: nothing is ever written.

use std::ffi::c_void;
use std::mem::size_of;

use windows_sys::Win32::Foundation::{CloseHandle, HANDLE, INVALID_HANDLE_VALUE};
use windows_sys::Win32::System::Diagnostics::Debug::ReadProcessMemory;
use windows_sys::Win32::System::Diagnostics::ToolHelp::{
    CreateToolhelp32Snapshot, Process32FirstW, Process32NextW, PROCESSENTRY32W, TH32CS_SNAPPROCESS,
};
use windows_sys::Win32::System::Threading::{OpenProcess, PROCESS_QUERY_LIMITED_INFORMATION, PROCESS_VM_READ};

use crate::layout::GuestMemory;

pub const GUEST_BASE: u64 = 0x1_0000_0000;

/// An open, read-only handle on the game process.
pub struct GameProcess {
    handle: HANDLE,
    pub pid: u32,
}

fn exe_name(entry: &PROCESSENTRY32W) -> String {
    let end = entry.szExeFile.iter().position(|c| *c == 0).unwrap_or(entry.szExeFile.len());
    String::from_utf16_lossy(&entry.szExeFile[..end])
}

/// Process id of the first process named `name` (case-insensitive), e.g. "ufc3.exe".
pub fn find_pid(name: &str) -> Option<u32> {
    // SAFETY: plain Toolhelp snapshot walk; the entry is sized as the API requires.
    unsafe {
        let snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if snapshot == INVALID_HANDLE_VALUE {
            return None;
        }
        let mut entry: PROCESSENTRY32W = std::mem::zeroed();
        entry.dwSize = size_of::<PROCESSENTRY32W>() as u32;
        let mut found = None;
        let mut ok = Process32FirstW(snapshot, &mut entry) != 0;
        while ok {
            if exe_name(&entry).eq_ignore_ascii_case(name) {
                found = Some(entry.th32ProcessID);
                break;
            }
            ok = Process32NextW(snapshot, &mut entry) != 0;
        }
        CloseHandle(snapshot);
        found
    }
}

impl GameProcess {
    /// Opens `name` for reading; the error names the process and the cause.
    pub fn open(name: &str) -> Result<GameProcess, String> {
        let pid = find_pid(name).ok_or_else(|| format!("process {name:?} not found: is the game running?"))?;
        // SAFETY: read-only access rights; the handle is closed in Drop.
        let handle = unsafe { OpenProcess(PROCESS_VM_READ | PROCESS_QUERY_LIMITED_INFORMATION, 0, pid) };
        if handle.is_null() {
            return Err(format!("could not open {name:?} (pid {pid}) for reading"));
        }
        Ok(GameProcess { handle, pid })
    }
}

impl Drop for GameProcess {
    fn drop(&mut self) {
        // SAFETY: the handle came from OpenProcess and is closed once.
        unsafe {
            CloseHandle(self.handle);
        }
    }
}

impl GuestMemory for GameProcess {
    fn read(&self, address: u32, len: usize) -> Option<Vec<u8>> {
        let mut buffer = vec![0u8; len];
        let mut read: usize = 0;
        let host = (GUEST_BASE + address as u64) as *const c_void;
        // SAFETY: the buffer is `len` bytes; ReadProcessMemory never writes past it.
        let ok = unsafe { ReadProcessMemory(self.handle, host, buffer.as_mut_ptr() as *mut c_void, len, &mut read) };
        (ok != 0 && read == len).then_some(buffer)
    }
}
