add_library(VirtualPrinterPortMonitor SHARED
    port_monitor.cpp
    port_monitor.h
    port_monitor.def
)

target_link_libraries(VirtualPrinterPortMonitor PRIVATE Winspool.lib)

# Incluir el directorio Shared
target_include_directories(VirtualPrinterPortMonitor PRIVATE ${CMAKE_SOURCE_DIR}/Shared)

# Definir el archivo .def
set_target_properties(VirtualPrinterPortMonitor PROPERTIES
    VS_DOTNET_DOCUMENTATION_FILE_NONE
    VS_WINRT_COMPONENT FALSE
    LINK_FLAGS "/DEF:\"${CMAKE_CURRENT_SOURCE_DIR}/port_monitor.def\""
)

