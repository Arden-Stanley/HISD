cmake_minimum_required(VERSION 3.12)
include(pico_sdk_import.cmake)
project(Pico_ePaper_Code)
pico_sdk_init()

# add compiled files subdirectory
add_subdirectory(lib/Config)
add_subdirectory(lib/Infrared)
add_subdirectory(lib/OLED)
add_subdirectory(lib/Icm20948)
add_subdirectory(lib/LCD)
add_subdirectory(lib/Fonts)
add_subdirectory(lib/GUI)
add_subdirectory(examples)

add_library(main 
main.c
)


# add header file directory
target_include_directories(main PUBLIC examples)
target_include_directories(main PUBLIC ./lib/Config)
target_include_directories(main PUBLIC ./lib/GUI)
target_include_directories(main PUBLIC ./lib/Icm20948)
target_include_directories(main PUBLIC ./lib/LCD)
target_include_directories(main PUBLIC ./lib/Infrared)
target_include_directories(main PUBLIC ./lib/OLED)



# enable usb output, disable uart output
#pico_enable_stdio_usb(main 1)
#pico_enable_stdio_uart(main 1)

# create map/bin/hex/uf2 file etc.
#pico_add_extra_outputs(main)

target_link_libraries(main examples LCD OLED Infrared Icm20948 GUI Fonts Config pico_stdlib hardware_spi)
