# Process Scan & Logger (`scan_report`)

A lightweight command-line utility written in **C** for **Windows** that enumerates currently active system processes (`STATUS eq RUNNING`) and appends the results to a structured log file (`scan_report.txt`) without overwriting previous entries.

---

##  Overview & How It Works

The program executes the following steps sequentially:

1. **Target Path Definition:** Defines the relative output path `..\reports\scan_report.txt`.
2. **File Initialization (`Append Mode`):** Opens (or creates) the target log file using `"a"` mode so historical scan data is preserved.
3. **Error Handling:** Validates the `FILE*` pointer; if the parent directory (`..\reports`) does not exist or access is denied, it prints `Subsystem failure` and exits with status code `1`.
4. **Header Writing & Handle Release:** Writes a `--- New Scan Report ---` delimiter and immediately calls `fclose(report)` to release the file lock before spawning an external subprocess.
5. **Process Enumeration:** Uses `snprintf` (preventing buffer overflows) to safely construct a `tasklist` command filtered by `STATUS eq RUNNING`, redirecting both `stdout` and `stderr` (`2>&1`) into the report file via `system()`.
6. **Clean Exit:** Outputs `Scan completed successfully.` to the console and returns `0`.

---

##  Prerequisites

* **Operating System:** Windows (requires `cmd.exe` and `tasklist.exe`).
* **Compiler:** GCC (MinGW-w64), Clang, or MSVC (`cl.exe`).
* **Directory Structure:** The parent folder must contain a `reports` directory prior to execution:
  ```text
  Project_Root/
  ├── bin/
  │   └── scanner.exe         # Compiled executable
  └── reports/
      └── scan_report.txt     # Generated automatically on first run
  ```

---

##  Build & Usage

### 1. Create the Reports Directory
```cmd
mkdir ..\reports
```

### 2. Compile the Source Code
Using **GCC (MinGW)**:
```cmd
gcc main.c -o scanner.exe -Wall -Wextra -O2
```

Using **MSVC (Developer Command Prompt)**:
```cmd
cl /W4 /O2 main.c /Fe:scanner.exe
```

### 3. Run the Utility
```cmd
scanner.exe
```

---

##  Sample Output (`scan_report.txt`)

```text
--- New Scan Report ---

Image Name                     PID Session Name        Session#    Mem Usage
========================= ======== ================ =========== ============
System Idle Process              0 Services                   0          8 K
System                           4 Services                   0      1,420 K
explorer.exe                  5580 Console                    1     56,524 K
notepad++.exe                 4120 Console                    1     34,112 K
```

---

##  Technical & Security Notes

* **Buffer Safety:** `snprintf` enforces a strict `256`-byte boundary on the command buffer to prevent stack buffer overflows.
* **File Locking Prevention:** Closing the `FILE` stream (`fclose`) prior to calling `system()` is mandatory on Windows, as file handles opened by `fopen` block child processes (`cmd.exe`) from writing to the same file.
* **Future Improvement:** To eliminate the overhead of spawning `cmd.exe` and `tasklist.exe`, `system()` can be replaced with native **Win32 API** calls (`CreateToolhelp32Snapshot`, `Process32First`, and `Process32Next`).
