cmake_minimum_required(VERSION 3.28)

project(AdaptiveCourierSystem
        VERSION 0.1.0
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable ASan and UBSan" OFF)

add_executable(adaptive_courier_system
        app/main.cpp
)

target_compile_options(adaptive_courier_system PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

if(ENABLE_SANITIZERS)
    target_compile_options(adaptive_courier_system PRIVATE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
            -fno-sanitize-recover=all
    )

    target_link_options(adaptive_courier_system PRIVATE
            -fsanitize=address,undefined
    )
endif()