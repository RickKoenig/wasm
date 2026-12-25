cmake_minimum_required(VERSION 3.20)
project(engqtest LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT TARGET engq)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../engq ${CMAKE_CURRENT_BINARY_DIR}/engq)
endif()

if(NOT TARGET misclibq)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../misclibq ${CMAKE_CURRENT_BINARY_DIR}/misclibq)
endif()

if(NOT TARGET multi)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../multi ${CMAKE_CURRENT_BINARY_DIR}/multi)
endif()

add_executable(${PROJECT_NAME}
    # sdlTest.cpp
    rect.c
    deg2rad.cpp

    u_sysdebvars.cpp
    u_states.cpp

    u_s_mainmenu.cpp
    u_s_user0.cpp
    u_s_user1.cpp
    u_s_user2.cpp
    u_s_lightsout.cpp
    u_s_mattest.cpp
    u_s_scratch.cpp
    u_s_jigpuzz.cpp

    u_smallgroups.cpp
)

if(EMSCRIPTEN)
    # Generate an .html wrapper alongside .js and .wasm
    target_link_libraries(${PROJECT_NAME} PRIVATE engq)
    target_link_libraries(${PROJECT_NAME} PRIVATE misclibq)
    target_link_libraries(${PROJECT_NAME} PRIVATE multi)
    set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".html")
    # Pass Emscripten-specific flags
    target_compile_options(${PROJECT_NAME} PRIVATE -O2)
    target_link_options(${PROJECT_NAME} PRIVATE
        "-lidbfs.js" "-sFORCE_FILESYSTEM=1"
        "-sALLOW_MEMORY_GROWTH=1"
        "-sUSE_SDL=3"
        "-O2"
        # Optional: bundle assets into the virtual filesystem
        "SHELL:--preload-file ${CMAKE_CURRENT_SOURCE_DIR}/fileData@fileData"
        "SHELL:--shell-file ${CMAKE_CURRENT_SOURCE_DIR}/custom_shell.html"
    )
    # Gather all files in the assets folder
    file(GLOB_RECURSE ASSET_FILES "${CMAKE_CURRENT_SOURCE_DIR}/fileData/*")
    # Force CMake to re-run the linker if any asset file changes


    #set_target_properties(${PROJECT_NAME} PROPERTIES LINK_DEPENDS "${ASSET_FILES};${CMAKE_CURRENT_SOURCE_DIR}/custom_shell.html")
    
    set(ALL_LINK_DEPENDS ${ASSET_FILES})
    list(APPEND ALL_LINK_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/custom_shell.html"
        # Add more files here, one per line
    )
    set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_DEPENDS "${ALL_LINK_DEPENDS}"
    )
     
    target_include_directories(${PROJECT_NAME} PRIVATE ../engq)
    target_include_directories(${PROJECT_NAME} PRIVATE ../misclibq)
    target_include_directories(${PROJECT_NAME} PRIVATE ../multi)

elseif(WIN32)
    # Native Windows libraries and settings
    # Hide console window in Release mode only
    
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE "$<CONFIG:Release>"
    )
    
    target_compile_definitions(${PROJECT_NAME} PRIVATE _CRT_SECURE_NO_WARNINGS)
    target_compile_definitions(${PROJECT_NAME} PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
    target_include_directories(${PROJECT_NAME} PRIVATE C:/SDL3/include)
    target_include_directories(${PROJECT_NAME} PRIVATE ../engq)
    target_include_directories(${PROJECT_NAME} PRIVATE ../misclibq)
    target_include_directories(${PROJECT_NAME} PRIVATE ../multi)
    target_link_libraries(${PROJECT_NAME} PRIVATE C:/sdl3/lib/x86/sdl3.lib)
    target_link_libraries(${PROJECT_NAME} PRIVATE engq)
    target_link_libraries(${PROJECT_NAME} PRIVATE misclibq)
    target_link_libraries(${PROJECT_NAME} PRIVATE multi)
endif()
