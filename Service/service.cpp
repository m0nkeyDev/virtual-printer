#include "service.h"
#include "../Shared/common.h"
#include <string>
#include <vector>
#include <chrono>
#include <iomanip>
#include <sstream>

// --- Global Service Variables ---
SERVICE_STATUS        g_ServiceStatus = {0};
SERVICE_STATUS_HANDLE g_StatusHandle = NULL;
HANDLE                g_hServiceStopEvent = INVALID_HANDLE_VALUE;

// --- Logging Functions ---
void LogEvent(WORD type, const std::wstring& message) {
    HANDLE hEventSource = RegisterEventSource(NULL, EVENT_SOURCE_NAME);
    if (hEventSource) {
        const wchar_t* msg_ptr = message.c_str();
        ReportEvent(hEventSource, type, 0, 0, NULL, 1, 0, &msg_ptr, NULL);
        DeregisterEventSource(hEventSource);
    }
}

// --- Main Service Worker Logic ---

// This function runs in a separate thread and does the actual work.
DWORD WINAPI ServiceWorkerThread(LPVOID lpParam) {
    LogEvent(EVENTLOG_INFORMATION_TYPE, L"Service started. Creating job directory.");

    // Create the directory for print jobs if it doesn't exist
    CreateDirectoryW(PRINT_JOB_DIR, NULL);

    while (WaitForSingleObject(g_hServiceStopEvent, 0) != WAIT_OBJECT_0) {
        HANDLE hPipe = CreateNamedPipe(
            VIRTUAL_PRINTER_PIPE_NAME,
            PIPE_ACCESS_INBOUND,
            PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT,
            1, // Only one instance
            4096, 4096, // Buffer sizes
            NMPWAIT_USE_DEFAULT_WAIT,
            NULL);

        if (hPipe == INVALID_HANDLE_VALUE) {
            LogEvent(EVENTLOG_ERROR_TYPE, L"Failed to create Named Pipe.");
            return ERROR_CAN_NOT_COMPLETE;
        }

        // Wait for a client (the port monitor) to connect
        if (ConnectNamedPipe(hPipe, NULL) ? TRUE : (GetLastError() == ERROR_PIPE_CONNECTED)) {
            LogEvent(EVENTLOG_INFORMATION_TYPE, L"Client connected. Receiving print data.");

            // Generate a unique filename based on the current timestamp
            auto now = std::chrono::system_clock::now();
            auto in_time_t = std::chrono::system_clock::to_time_t(now);
            std::wstringstream ss;
            ss << PRINT_JOB_DIR << L"\\job-" << std::put_time(std::localtime(&in_time_t), L"%Y%m%d-%H%M%S") << L".prn";
            std::wstring filePath = ss.str();

            HANDLE hFile = CreateFileW(filePath.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
            if (hFile != INVALID_HANDLE_VALUE) {
                DWORD cbRead, cbWritten;
                BYTE buffer[4096];
                while (ReadFile(hPipe, buffer, sizeof(buffer), &cbRead, NULL) && cbRead > 0) {
                    WriteFile(hFile, buffer, cbRead, &cbWritten, NULL);
                }
                CloseHandle(hFile);
                LogEvent(EVENTLOG_INFORMATION_TYPE, L"Print job saved to: " + filePath);
            } else {
                LogEvent(EVENTLOG_ERROR_TYPE, L"Could not create output file.");
            }
        }

        DisconnectNamedPipe(hPipe);
        CloseHandle(hPipe);
    }

    LogEvent(EVENTLOG_INFORMATION_TYPE, L"Service worker thread is stopping.");
    return ERROR_SUCCESS;
}

// --- Service Lifecycle Management ---

void WINAPI ServiceMain(DWORD argc, LPWSTR *argv) {
    g_StatusHandle = RegisterServiceCtrlHandlerW(L"VirtualPrinterService", ServiceCtrlHandler);
    if (!g_StatusHandle) return;

    ZeroMemory(&g_ServiceStatus, sizeof(g_ServiceStatus));
    g_ServiceStatus.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    g_ServiceStatus.dwServiceSpecificExitCode = 0;

    g_ServiceStatus.dwCurrentState = SERVICE_START_PENDING;
    SetServiceStatus(g_StatusHandle, &g_ServiceStatus);

    g_hServiceStopEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
    if (g_hServiceStopEvent == NULL) {
        g_ServiceStatus.dwCurrentState = SERVICE_STOPPED;
        SetServiceStatus(g_StatusHandle, &g_ServiceStatus);
        return;
    }

    HANDLE hThread = CreateThread(NULL, 0, ServiceWorkerThread, NULL, 0, NULL);

    g_ServiceStatus.dwCurrentState = SERVICE_RUNNING;
    g_ServiceStatus.dwControlsAccepted = SERVICE_ACCEPT_STOP | SERVICE_ACCEPT_SHUTDOWN;
    SetServiceStatus(g_StatusHandle, &g_ServiceStatus);

    WaitForSingleObject(hThread, INFINITE);

    CloseHandle(g_hServiceStopEvent);
    g_ServiceStatus.dwCurrentState = SERVICE_STOPPED;
    SetServiceStatus(g_StatusHandle, &g_ServiceStatus);
}

void WINAPI ServiceCtrlHandler(DWORD CtrlCode) {
    switch (CtrlCode) {
    case SERVICE_CONTROL_STOP:
    case SERVICE_CONTROL_SHUTDOWN:
        if (g_ServiceStatus.dwCurrentState == SERVICE_RUNNING) {
            g_ServiceStatus.dwCurrentState = SERVICE_STOP_PENDING;
            SetServiceStatus(g_StatusHandle, &g_ServiceStatus);
            SetEvent(g_hServiceStopEvent); // Signal the worker thread to terminate
        }
        break;
    default:
        break;
    }
}