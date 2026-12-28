add_library(resource_core STATIC
        src/file_handle.cpp
        src/resource_error.cpp
        src/resource_manager.cpp
)

# для Visual Studio: не ругаться на fopen
if(MSVC)
        target_compile_definitions(resource_core PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

target_link_libraries(resource_core PRIVATE project_warnings)
if(TARGET project_sanitizers)
        target_link_libraries(resource_core PRIVATE project_sanitizers)
endif()

target_include_directories(resource_core
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
