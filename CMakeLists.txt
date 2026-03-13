cmake_minimum_required(VERSION 3.10)
project(BankSystem C)

set(CMAKE_C_STANDARD 17)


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
