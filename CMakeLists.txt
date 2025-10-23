cmake_minimum_required(VERSION 3.15)

project(VirtualPrinter LANGUAGES CXX)

# Opciones globales
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Agregar subdirectorios para el monitor y el servicio
add_subdirectory(Shared)
add_subdirectory(PortMonitor)
add_subdirectory(Service)
