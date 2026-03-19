cmake_minimum_required(VERSION 3.10)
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
        set(SDL2_ROOT "${CMAKE_SOURCE_DIR}/third_party/SDL2")

        find_path(SDL2_INCLUDE_DIR
            NAMES SDL.h
            PATHS
                "${SDL2_ROOT}/include"
                "${SDL2_ROOT}/include/SDL2"
            NO_DEFAULT_PATH
        )

        find_library(SDL2_LIBRARY
            NAMES SDL2
            PATHS
                "${SDL2_ROOT}/lib/x64"
                "${SDL2_ROOT}/lib"
            NO_DEFAULT_PATH
        )

        find_library(SDL2MAIN_LIBRARY
            NAMES SDL2main
            PATHS
                "${SDL2_ROOT}/lib/x64"
                "${SDL2_ROOT}/lib"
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

        message(STATUS "BankSystemGUI enabled (SDL2 + OpenGL + glad found).")
    else()
        message(WARNING
            "BankSystemGUI skipped. Missing dependency status: "
            "SDL2_OK=${SDL2_OK}, OPENGL_OK=${OPENGL_OK}, GLAD_OK=${GLAD_OK}."
        )
    endif()
endif()
