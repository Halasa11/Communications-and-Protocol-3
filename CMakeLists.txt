cmake_minimum_required(VERSION 3.13)
set(PICO_SDK_PATH "/Users/omarhalasa/Pico/pico-sdk")
message("current path: ${PICO_SDK_PATH}")
include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(cap_worksheet2 C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(cap_worksheet2
    protocol.c
    main.c
)

pico_enable_stdio_usb(cap_worksheet2 1)
pico_enable_stdio_uart(cap_worksheet2 0)

pico_add_extra_outputs(cap_worksheet2)

target_link_libraries(cap_worksheet2 pico_stdlib)