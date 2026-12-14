cmake_minimum_required(VERSION 3.10)

# Default to GCC when no compiler is explicitly provided.
# This must be set before project().
if(NOT DEFINED CMAKE_C_COMPILER OR CMAKE_C_COMPILER MATCHES "clang")
    find_program(BANKSYSTEM_GCC gcc)
    if(BANKSYSTEM_GCC)
        set(CMAKE_C_COMPILER "${BANKSYSTEM_GCC}" CACHE FILEPATH "C compiler" FORCE)
    endif()
endif()

if(NOT DEFINED CMAKE_CXX_COMPILER OR CMAKE_CXX_COMPILER MATCHES "clang\\+\\+")
    find_program(BANKSYSTEM_GXX g++)
    if(BANKSYSTEM_GXX)
        set(CMAKE_CXX_COMPILER "${BANKSYSTEM_GXX}" CACHE FILEPATH "C++ compiler" FORCE)
    endif()
endif()

project(BankSystem C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(SQLite3 REQUIRED)

include_directories(${CMAKE_SOURCE_DIR}/inc)

# 源文件
set(SRC
    src/AidKit.c
    src/DataProcess.c
    src/enter_face.c
    src/function.c
    src/login.c
    src/main.c
)

add_executable(BankSystem ${SRC})
target_link_libraries(BankSystem PRIVATE SQLite::SQLite3)

option(BANKSYSTEM_BUILD_GUI "Build SDL2 + OpenGL GUI target" ON)

if(BANKSYSTEM_BUILD_GUI)
    set(GLAD_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/third_party/glad/include")
    set(GLAD_SOURCE_FILE "${CMAKE_SOURCE_DIR}/third_party/glad/src/gl.c")

    set(NUKLEAR_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/third_party/nuklear")
    set(NUKLEAR_BACKEND_DIR "${CMAKE_SOURCE_DIR}/third_party/nuklear_backend")
    set(NUKLEAR_BACKEND_SOURCE "${NUKLEAR_BACKEND_DIR}/nuklear_sdl_gl3_impl.c")

    set(SDL2_OK FALSE)
    set(OPENGL_OK FALSE)
    set(GLAD_OK FALSE)

    if(WIN32)
        # Windows: prefer an SDL2 installed for the active toolchain
        # (MSYS2/mingw-w64 provides a working sdl2.pc).
        find_package(PkgConfig QUIET)
        if(PkgConfig_FOUND)
            pkg_check_modules(SDL2 QUIET IMPORTED_TARGET sdl2)
        endif()

        if(SDL2_FOUND AND TARGET PkgConfig::SDL2)
            set(SDL2_OK TRUE)
            set(SDL2_TARGET PkgConfig::SDL2)
            set(SDL2_INCLUDE_DIRS "${SDL2_INCLUDE_DIRS}")
        else()
            # Fallback: a vendored Windows SDL2 development package.
            # Only look in lib/x64 so the Linux .so/.a files in lib/ are never
            # picked up by mistake.
            set(SDL2_ROOT "${CMAKE_SOURCE_DIR}/third_party/SDL2")

            find_path(SDL2_INCLUDE_DIR
                NAMES SDL.h
                PATHS
                    "${SDL2_ROOT}/include/SDL2"
                    "${SDL2_ROOT}/include"
                NO_DEFAULT_PATH
            )

            find_library(SDL2_LIBRARY
                NAMES SDL2 SDL2.dll.a
                PATHS "${SDL2_ROOT}/lib/x64"
                NO_DEFAULT_PATH
            )

            find_library(SDL2MAIN_LIBRARY
                NAMES SDL2main SDL2main.dll.a
                PATHS "${SDL2_ROOT}/lib/x64"
                NO_DEFAULT_PATH
            )

            if(SDL2_INCLUDE_DIR AND SDL2_LIBRARY)
                set(SDL2_OK TRUE)
                set(SDL2_INCLUDE_DIRS "${SDL2_INCLUDE_DIR}")
                if(SDL2MAIN_LIBRARY)
                    set(SDL2_LIBRARIES "${SDL2MAIN_LIBRARY};${SDL2_LIBRARY}")
                else()
                    set(SDL2_LIBRARIES "${SDL2_LIBRARY}")
                endif()
                # The nuklear backend includes <SDL2/SDL.h>, so also expose the
                # parent include directory.
                get_filename_component(SDL2_INCLUDE_PARENT "${SDL2_INCLUDE_DIR}" DIRECTORY)
                list(APPEND SDL2_INCLUDE_DIRS "${SDL2_INCLUDE_PARENT}")
            endif()
        endif()

        if(NOT SDL2_OK)
            message(WARNING
                "SDL2 not found for Windows. Install it with MSYS2: "
                "pacman -S mingw-w64-ucrt-x86_64-SDL2 "
                "or put a Windows SDL2 dev package under third_party/SDL2/."
            )
        endif()
    else()
        find_package(SDL2 QUIET)
        if(SDL2_FOUND)
            set(SDL2_OK TRUE)
            if(TARGET SDL2::SDL2)
                set(SDL2_TARGET SDL2::SDL2)
            else()
                set(SDL2_INCLUDE_DIRS "${SDL2_INCLUDE_DIRS}")
                set(SDL2_LIBRARIES "${SDL2_LIBRARIES}")
            endif()
        else()
            find_package(PkgConfig QUIET)
            if(PkgConfig_FOUND)
                pkg_check_modules(SDL2 QUIET sdl2)
                if(SDL2_FOUND)
                    set(SDL2_OK TRUE)
                    set(SDL2_INCLUDE_DIRS "${SDL2_INCLUDE_DIRS}")
                    set(SDL2_LIBRARIES "${SDL2_LIBRARIES}")
                endif()
            endif()
        endif()
    endif()

    find_package(OpenGL QUIET)
    if(OpenGL_FOUND)
        set(OPENGL_OK TRUE)
    endif()

    if(EXISTS "${GLAD_SOURCE_FILE}" AND EXISTS "${GLAD_INCLUDE_DIR}/glad/gl.h")
        set(GLAD_OK TRUE)
        add_library(glad STATIC "${GLAD_SOURCE_FILE}")
        target_include_directories(glad PUBLIC "${GLAD_INCLUDE_DIR}")
    endif()

    if(SDL2_OK AND OPENGL_OK AND GLAD_OK)
        set(GUI_SOURCES
            src/gui_main.c
            src/DataProcess.c
        )

        if(EXISTS "${NUKLEAR_BACKEND_SOURCE}")
            list(APPEND GUI_SOURCES "${NUKLEAR_BACKEND_SOURCE}")
        endif()

        add_executable(BankSystemGUI ${GUI_SOURCES})

        target_include_directories(BankSystemGUI PRIVATE
            ${CMAKE_SOURCE_DIR}/inc
            "${GLAD_INCLUDE_DIR}"
            "${NUKLEAR_INCLUDE_DIR}"
            "${NUKLEAR_BACKEND_DIR}"
            ${SDL2_INCLUDE_DIRS}
        )

        target_compile_definitions(BankSystemGUI PRIVATE
            BANKSYSTEM_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
        )

        target_link_libraries(BankSystemGUI PRIVATE glad OpenGL::GL SQLite::SQLite3)

        if(UNIX AND NOT APPLE)
            target_link_libraries(BankSystemGUI PRIVATE m)
        endif()

        if(DEFINED SDL2_TARGET)
            target_link_libraries(BankSystemGUI PRIVATE ${SDL2_TARGET})
        else()
            target_link_libraries(BankSystemGUI PRIVATE ${SDL2_LIBRARIES})
        endif()

        if(WIN32)
            # Copy the SDL runtime DLLs next to the executable.
            # This matters for MSYS2: SDL3 converts paths with iconv, and a
            # different CRT's libiconv-2.dll earlier on PATH breaks that
            # conversion (SDL_LoadObject then fails to load opengl32.dll).
            find_file(BANKSYSTEM_SDL2_DLL NAMES SDL2.dll PATHS ENV PATH)
            if(BANKSYSTEM_SDL2_DLL)
                get_filename_component(_sdl_runtime_dir "${BANKSYSTEM_SDL2_DLL}" DIRECTORY)
                foreach(_sdl_dll SDL2.dll SDL3.dll libiconv-2.dll)
                    if(EXISTS "${_sdl_runtime_dir}/${_sdl_dll}")
                        add_custom_command(TARGET BankSystemGUI POST_BUILD
                            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                                "${_sdl_runtime_dir}/${_sdl_dll}"
                                "$<TARGET_FILE_DIR:BankSystemGUI>"
                            VERBATIM
                        )
                    endif()
                endforeach()
            endif()
        endif()

        message(STATUS "BankSystemGUI enabled (SDL2 + OpenGL + glad found).")
    else()
        message(WARNING
            "BankSystemGUI skipped. Missing dependency status: "
            "SDL2_OK=${SDL2_OK}, OPENGL_OK=${OPENGL_OK}, GLAD_OK=${GLAD_OK}."
        )
    endif()
endif()
