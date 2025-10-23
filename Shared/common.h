#pragma once

#include <windows.h>
#include <string>

// Name for the Named Pipe used for IPC between the monitor and the service
#define VIRTUAL_PRINTER_PIPE_NAME L"\\\\.\\pipe\\VirtualPrinterPipe"

// Name for the event source in the Windows Event Viewer
#define EVENT_SOURCE_NAME L"VirtualPrinterService"

// Directory to save the print jobs
#define PRINT_JOB_DIR L"C:\\Temp\\PrintJobs"

// Logging function prototypes for use by both modules
void LogEvent(WORD type, const std::wstring& message);