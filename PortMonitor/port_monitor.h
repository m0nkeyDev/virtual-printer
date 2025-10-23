#pragma once

#include <windows.h>
#include <winspool.h>

// La función principal que el Spooler de Windows buscará
extern "C" __declspec(dllexport) LPMONITOR2 WINAPI InitializePrintMonitor2(LPMONITORINIT pMonitorInit, PHANDLE phMonitor);
