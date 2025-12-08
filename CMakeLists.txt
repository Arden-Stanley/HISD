cmake_minimum_required(VERSION 3.13)


set(PICO_BOARD pico_w)

include(lib/pico-sdk/pico_sdk_init.cmake)

project(hisd C CXX ASM)

pico_sdk_init()

add_subdirectory(lib/Pico_code/c)

add_subdirectory(lib/cglm)

add_executable(hisd src/main.c)

target_link_libraries(hisd 	
    pico_stdlib 
	pico_cyw43_arch_none
    main
    cglm
)

pico_add_extra_outputs(hisd)


