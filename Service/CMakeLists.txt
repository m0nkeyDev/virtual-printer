add_executable(VirtualPrinterService
    service_main.cpp
    service.cpp
    service.h
)

target_link_libraries(VirtualPrinterService PRIVATE Advapi32.lib)

# Incluir el directorio Shared
target_include_directories(VirtualPrinterService PRIVATE ${CMAKE_SOURCE_DIR}/Shared)
