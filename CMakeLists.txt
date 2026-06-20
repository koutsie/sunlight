cmake_minimum_required(VERSION 3.11)
project(sunlight)

add_prx_module(${PROJECT_NAME}
    src/main.c
    src/sysconhk.c
    exports.exp
    import.S
)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3 -G0 -Wall -Werror -D__PSP__ -ffast-math -fno-strict-aliasing -funroll-loops -fomit-frame-pointer -fweb -frename-registers -fgcse-after-reload -fipa-pta -mtune=allegrex -march=allegrex")

target_link_libraries(${PROJECT_NAME} PRIVATE
    pspdisplay_driver
    pspsysmem_kernel_660
    psppower_driver
    pspkernel
)
