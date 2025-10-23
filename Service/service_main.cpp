#include "service.h"
#include <windows.h>
#include <iostream>

// --- Installation and Uninstallation Functions ---

void ServiceInstall() {
    SC_HANDLE hSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (!hSCManager) {
        std::wcerr << L"Error: Could not open SCM. Code: " << GetLastError() << std::endl;
        return;
    }

    wchar_t szPath[MAX_PATH];
    if (GetModuleFileName(NULL, szPath, MAX_PATH) == 0) {
        std::wcerr << L"Error: Could not get executable path. Code: " << GetLastError() << std::endl;
        CloseServiceHandle(hSCManager);
        return;
    }

    SC_HANDLE hService = CreateServiceW(
        hSCManager,
        L"VirtualPrinterService",
        L"Virtual Printer Backend Service",
        SERVICE_ALL_ACCESS,
        SERVICE_WIN32_OWN_PROCESS,
        SERVICE_AUTO_START,
        SERVICE_ERROR_NORMAL,
        szPath,
        NULL, NULL, NULL, NULL, NULL);

    if (!hService) {
        std::wcerr << L"Error: Could not create service. Code: " << GetLastError() << std::endl;
    } else {
        std::wcout << L"Service installed successfully." << std::endl;
        CloseServiceHandle(hService);
    }

    CloseServiceHandle(hSCManager);
}

void ServiceUninstall() {
    SC_HANDLE hSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (!hSCManager) {
        std::wcerr << L"Error: Could not open SCM. Code: " << GetLastError() << std::endl;
        return;
    }

    SC_HANDLE hService = OpenServiceW(hSCManager, L"VirtualPrinterService", DELETE);
    if (!hService) {
        std::wcerr << L"Error: Could not open service. Code: " << GetLastError() << std::endl;
    } else {
        if (!DeleteService(hService)) {
            std::wcerr << L"Error: Could not delete service. Code: " << GetLastError() << std::endl;
        } else {
            std::wcout << L"Service uninstalled successfully." << std::endl;
        }
        CloseServiceHandle(hService);
    }

    CloseServiceHandle(hSCManager);
}

// --- Main EXE Entry Point ---

int wmain(int argc, wchar_t *argv[]) {
    if (argc > 1) {
        if (_wcsicmp(argv[1], L"install") == 0) {
            ServiceInstall();
            return 0;
        }
        if (_wcsicmp(argv[1], L"uninstall") == 0) {
            ServiceUninstall();
            return 0;
        }
    }

    // If no arguments, start the service dispatcher
    SERVICE_TABLE_ENTRYW ServiceTable[] = {
        { (LPWSTR)L"VirtualPrinterService", (LPSERVICE_MAIN_FUNCTIONW)ServiceMain },
        { NULL, NULL }
    };

    if (StartServiceCtrlDispatcherW(ServiceTable) == FALSE) {
        // This can fail if run from the console, which is normal.
        // A common error is 1063 (ERROR_FAILED_SERVICE_CONTROLLER_CONNECT)
        return GetLastError();
    }

    return 0;
}