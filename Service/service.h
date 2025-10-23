#pragma once

#include <windows.h>

// Funciones para instalar, desinstalar y ejecutar el servicio
void ServiceInstall();
void ServiceUninstall();
void ServiceRun();

// Punto de entrada principal del servicio y manejador de control
void WINAPI ServiceMain(DWORD argc, LPWSTR *argv);
void WINAPI ServiceCtrlHandler(DWORD CtrlCode);
